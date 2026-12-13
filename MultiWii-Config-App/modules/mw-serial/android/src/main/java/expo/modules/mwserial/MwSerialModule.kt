package expo.modules.mwserial

import android.annotation.SuppressLint
import android.app.PendingIntent
import android.bluetooth.BluetoothAdapter
import android.bluetooth.BluetoothManager
import android.bluetooth.BluetoothSocket
import android.content.BroadcastReceiver
import android.content.Context
import android.content.Intent
import android.content.IntentFilter
import android.hardware.usb.UsbManager
import android.net.ConnectivityManager
import android.net.NetworkCapabilities
import android.os.Build
import android.util.Base64
import com.hoho.android.usbserial.driver.UsbSerialDriver
import com.hoho.android.usbserial.driver.UsbSerialPort
import com.hoho.android.usbserial.driver.UsbSerialProber
import com.hoho.android.usbserial.util.SerialInputOutputManager
import expo.modules.kotlin.Promise
import expo.modules.kotlin.exception.CodedException
import expo.modules.kotlin.modules.Module
import expo.modules.kotlin.modules.ModuleDefinition
import java.io.IOException
import java.io.InputStream
import java.io.OutputStream
import java.net.InetSocketAddress
import java.net.Socket
import java.util.UUID

/**
 * MwSerial: flight controller se byte-level serial link.
 *  - Bluetooth Classic SPP (HC-05 / HC-06), sirf already-paired devices
 *  - USB OTG serial (CDC-ACM, CH340, CP210x, FTDI, PL2303) via mik3y/usb-serial-for-android
 *  - WiFi TCP (ESP32 ka TCP server, jaise 192.168.4.1:23)
 *
 * JS ko events milte hain:
 *  - onData  { b64: String }      aaye hue bytes, base64 mein
 *  - onClose { reason: String }   connection toot gaya
 */
class MwSerialModule : Module() {
  private val sppUuid: UUID = UUID.fromString("00001101-0000-1000-8000-00805F9B34FB")
  private val actionUsbPermission = "expo.modules.mwserial.USB_PERMISSION"

  private val lock = Any()
  private val writeLock = Any()
  private var btSocket: BluetoothSocket? = null
  private var tcpSocket: Socket? = null
  private var streamOut: OutputStream? = null
  private var usbPort: UsbSerialPort? = null
  private var usbIo: SerialInputOutputManager? = null

  // Har naye connection par badhta hai, taaki purane read thread ka error naye connection ko band na kare
  @Volatile private var generation = 0

  private val context: Context
    get() = appContext.reactContext
      ?: throw CodedException("NO_CONTEXT", "Android context available nahi hai", null)

  override fun definition() = ModuleDefinition {
    Name("MwSerial")

    Events("onData", "onClose")

    AsyncFunction("listBluetooth") {
      listBluetooth()
    }

    AsyncFunction("connectBluetooth") { address: String ->
      connectBluetooth(address)
    }

    AsyncFunction("connectTcp") { host: String, port: Int ->
      connectTcp(host, port)
    }

    AsyncFunction("listUsb") {
      listUsb()
    }

    AsyncFunction("connectUsb") { deviceId: Int, baud: Int, promise: Promise ->
      connectUsb(deviceId, baud, promise)
    }

    // Sync function: JS thread par hi chalta hai, isliye frames ka order kabhi nahi bigadta
    Function("write") { b64: String ->
      write(b64)
    }

    AsyncFunction("close") {
      closeAll(null)
    }

    OnDestroy {
      closeAll(null)
    }
  }

  // ------------------------------------------------------------------ Bluetooth

  private fun bluetoothAdapter(): BluetoothAdapter {
    val manager = context.getSystemService(Context.BLUETOOTH_SERVICE) as? BluetoothManager
    val adapter = manager?.adapter
      ?: throw CodedException("NO_BLUETOOTH", "Is phone mein Bluetooth nahi hai", null)
    if (!adapter.isEnabled) {
      throw CodedException("BLUETOOTH_OFF", "Bluetooth band hai, pehle on karo", null)
    }
    return adapter
  }

  @SuppressLint("MissingPermission")
  private fun listBluetooth(): List<Map<String, Any?>> {
    return bluetoothAdapter().bondedDevices.map { device ->
      mapOf(
        "name" to (device.name ?: "Unknown"),
        "address" to device.address
      )
    }
  }

  @SuppressLint("MissingPermission")
  private fun connectBluetooth(address: String) {
    closeAll(null)
    val adapter = bluetoothAdapter()
    adapter.cancelDiscovery()
    val device = adapter.getRemoteDevice(address)

    var socket: BluetoothSocket = device.createRfcommSocketToServiceRecord(sppUuid)
    try {
      socket.connect()
    } catch (first: IOException) {
      safeClose(socket)
      // Kuch HC-05 modules secure socket par fail hote hain, insecure se dobara try karo
      socket = device.createInsecureRfcommSocketToServiceRecord(sppUuid)
      try {
        socket.connect()
      } catch (second: IOException) {
        safeClose(socket)
        throw CodedException(
          "BT_CONNECT_FAILED",
          "Bluetooth connect nahi hua: ${second.message}. Module on hai aur kisi aur device se juda to nahi?",
          second
        )
      }
    }

    val input = socket.inputStream
    val gen = synchronized(lock) {
      btSocket = socket
      streamOut = socket.outputStream
      generation += 1
      generation
    }
    startReadThread(input, gen, "Bluetooth connection toot gaya")
  }

  // ------------------------------------------------------------------ WiFi (TCP)

  private fun connectTcp(host: String, port: Int) {
    closeAll(null)
    val socket = Socket()
    // ESP32 ke hotspot par internet nahi hota, to Android traffic mobile data par bhej deta hai.
    // Isliye socket ko seedha WiFi network se bind karte hain.
    bindToWifi(socket)
    try {
      socket.connect(InetSocketAddress(host, port), 5000)
      socket.tcpNoDelay = true
    } catch (e: IOException) {
      try {
        socket.close()
      } catch (ignored: IOException) {
      }
      throw CodedException(
        "TCP_CONNECT_FAILED",
        "WiFi connect nahi hua ($host:$port): ${e.message}. Phone ESP32 ke WiFi se juda hai?",
        e
      )
    }
    val input = socket.getInputStream()
    val gen = synchronized(lock) {
      tcpSocket = socket
      streamOut = socket.getOutputStream()
      generation += 1
      generation
    }
    startReadThread(input, gen, "WiFi connection toot gaya")
  }

  @Suppress("DEPRECATION")
  private fun bindToWifi(socket: Socket) {
    try {
      val cm = context.getSystemService(Context.CONNECTIVITY_SERVICE) as? ConnectivityManager ?: return
      val wifi = cm.allNetworks.firstOrNull { network ->
        cm.getNetworkCapabilities(network)?.hasTransport(NetworkCapabilities.TRANSPORT_WIFI) == true
      } ?: return
      wifi.bindSocket(socket)
    } catch (e: Exception) {
      // bind na ho to default network se try karenge
    }
  }

  // ------------------------------------------------------------------ stream read thread (Bluetooth + WiFi)

  private fun startReadThread(input: InputStream, gen: Int, lostMessage: String) {
    val thread = Thread({ streamReadLoop(input, gen, lostMessage) }, "mw-read")
    thread.isDaemon = true
    thread.start()
  }

  private fun streamReadLoop(input: InputStream, gen: Int, lostMessage: String) {
    val buffer = ByteArray(1024)
    try {
      while (true) {
        val n = input.read(buffer)
        if (n < 0) break
        if (n > 0) emitData(buffer, n)
      }
    } catch (e: IOException) {
      // socket band hua ya link toot gaya
    }
    if (gen == generation) {
      closeAll(lostMessage)
    }
  }

  // ------------------------------------------------------------------ USB

  private fun usbManager(): UsbManager =
    context.getSystemService(Context.USB_SERVICE) as UsbManager

  private fun listUsb(): List<Map<String, Any?>> {
    return UsbSerialProber.getDefaultProber().findAllDrivers(usbManager()).map { driver ->
      val device = driver.device
      mapOf(
        "deviceId" to device.deviceId,
        "name" to driver.javaClass.simpleName.removeSuffix("SerialDriver"),
        "detail" to String.format("VID %04X  PID %04X", device.vendorId, device.productId)
      )
    }
  }

  private fun connectUsb(deviceId: Int, baud: Int, promise: Promise) {
    closeAll(null)
    val manager = usbManager()
    val driver = UsbSerialProber.getDefaultProber().findAllDrivers(manager)
      .firstOrNull { it.device.deviceId == deviceId }
    if (driver == null) {
      promise.reject("USB_NOT_FOUND", "USB device nahi mila. Cable nikaal ke dobara lagao.", null)
      return
    }
    if (manager.hasPermission(driver.device)) {
      openUsb(manager, driver, baud, promise)
      return
    }

    // Permission ka popup dikhao aur jawab ka intezaar karo
    val ctx = context
    val receiver = object : BroadcastReceiver() {
      override fun onReceive(c: Context, intent: Intent) {
        if (intent.action != actionUsbPermission) return
        try {
          ctx.unregisterReceiver(this)
        } catch (e: Exception) {
          // pehle se unregistered
        }
        if (manager.hasPermission(driver.device)) {
          openUsb(manager, driver, baud, promise)
        } else {
          promise.reject("USB_PERMISSION_DENIED", "USB permission nahi mili", null)
        }
      }
    }
    val filter = IntentFilter(actionUsbPermission)
    if (Build.VERSION.SDK_INT >= 33) {
      ctx.registerReceiver(receiver, filter, Context.RECEIVER_NOT_EXPORTED)
    } else {
      @Suppress("UnspecifiedRegisterReceiverFlag")
      ctx.registerReceiver(receiver, filter)
    }
    val flags = if (Build.VERSION.SDK_INT >= 31) PendingIntent.FLAG_MUTABLE else 0
    val intent = Intent(actionUsbPermission).setPackage(ctx.packageName)
    manager.requestPermission(driver.device, PendingIntent.getBroadcast(ctx, 0, intent, flags))
  }

  private fun openUsb(manager: UsbManager, driver: UsbSerialDriver, baud: Int, promise: Promise) {
    try {
      val connection = manager.openDevice(driver.device)
        ?: throw IOException("openDevice() ne null diya")
      val port = driver.ports[0]
      port.open(connection)
      port.setParameters(baud, 8, UsbSerialPort.STOPBITS_1, UsbSerialPort.PARITY_NONE)
      try {
        port.setDTR(true)
        port.setRTS(true)
      } catch (e: Exception) {
        // kuch chips DTR/RTS support nahi karte
      }

      val gen = synchronized(lock) {
        usbPort = port
        generation += 1
        generation
      }
      val io = SerialInputOutputManager(port, object : SerialInputOutputManager.Listener {
        override fun onNewData(data: ByteArray) {
          emitData(data, data.size)
        }

        override fun onRunError(e: Exception) {
          if (gen == generation) closeAll("USB connection toot gaya: ${e.message}")
        }
      })
      synchronized(lock) { usbIo = io }
      io.start()
      promise.resolve(null)
    } catch (e: Exception) {
      closeAll(null)
      promise.reject("USB_OPEN_FAILED", "USB port nahi khula: ${e.message}", e)
    }
  }

  // ------------------------------------------------------------------ common

  private fun emitData(buffer: ByteArray, length: Int) {
    sendEvent("onData", mapOf("b64" to Base64.encodeToString(buffer, 0, length, Base64.NO_WRAP)))
  }

  private fun write(b64: String) {
    val bytes = Base64.decode(b64, Base64.NO_WRAP)
    var out: OutputStream? = null
    var port: UsbSerialPort? = null
    synchronized(lock) {
      out = streamOut
      port = usbPort
    }
    try {
      synchronized(writeLock) {
        val o = out
        val p = port
        when {
          o != null -> {
            o.write(bytes)
            o.flush()
          }
          p != null -> p.write(bytes, 500)
          else -> throw CodedException("NOT_CONNECTED", "Abhi koi connection nahi hai", null)
        }
      }
    } catch (e: IOException) {
      closeAll("Write fail: ${e.message}")
      throw CodedException("WRITE_FAILED", "Write fail: ${e.message}", e)
    }
  }

  private fun closeAll(reason: String?) {
    var hadConnection = false
    synchronized(lock) {
      generation += 1
      hadConnection = btSocket != null || tcpSocket != null || usbPort != null
      try {
        usbIo?.stop()
      } catch (e: Exception) {
      }
      try {
        usbPort?.close()
      } catch (e: Exception) {
      }
      safeClose(btSocket)
      try {
        tcpSocket?.close()
      } catch (e: IOException) {
      }
      usbIo = null
      usbPort = null
      btSocket = null
      tcpSocket = null
      streamOut = null
    }
    if (hadConnection && reason != null) {
      sendEvent("onClose", mapOf("reason" to reason))
    }
  }

  private fun safeClose(socket: BluetoothSocket?) {
    try {
      socket?.close()
    } catch (e: IOException) {
    }
  }
}
