<!-- langbar -->
🌐 [🇬🇧 English](languages/README.en.md) · **🇮🇳 Hinglish** · [🇮🇳 বাংলা](languages/README.bn.md) · [🇮🇳 हिन्दी](languages/README.hi.md) · [🇮🇳 தமிழ்](languages/README.ta.md) · [🇮🇳 മലയാളം](languages/README.ml.md) · [🇨🇳 中文](languages/README.zh.md) · [🇯🇵 日本語](languages/README.ja.md) · [🇷🇺 Русский](languages/README.ru.md) · [🇸🇦 العربية](languages/README.ar.md)

# MultiWiiConf: Android app (React Native + Expo)

MultiWii/MSP flight controller ko phone se configure karne wali app.

### 🚁 Browser me seedha try karo: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf web UI screenshot"></a>

*App kholne ke liye screenshot par click karo. Naye tab ke liye: desktop par Ctrl/Cmd + click, phone par long-press → "Open in new tab".*

Demo button se bina hardware ke chalao. Desktop Chrome / Edge par USB cable se asli FC bhi jud jata hai (Web Serial).

Android app teen tarah se connect hoti hai:

| Connection | Kis ke liye | Kaise |
|---|---|---|
| **Bluetooth** | ESP32 (`BluetoothSerial`), HC-05, HC-06 | Classic Bluetooth SPP, sirf paired devices |
| **USB** | ESP32 dev board (CP2102/CH340), ESP32-S3 native USB, Arduino Uno/Nano/Mega | OTG cable, [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) 3.12.0 |
| **WiFi** | ESP32 | TCP socket, default `192.168.4.1:23` |

Ek **Demo** mode bhi hai jo app ke andar nakli flight controller chalata hai.

---

## Project structure

```
mwconf-app/
├── App.js                     React Native screen: WebView + native bridge
├── index.js                   Entry point
├── app.json                   Expo config: naam, package, permissions, JitPack repo
├── eas.json                   EAS build profiles ("preview" = installable APK)
├── package.json
├── web/
│   ├── MultiWiiConf-Web.html  Poora UI (yahi file browser mein bhi chalti hai)
│   └── ui.js                  Upar wali HTML ka JS string (auto-generated)
├── scripts/build-ui.js        HTML se ui.js banata hai
├── modules/mw-serial/         Apna native module (Kotlin)
│   ├── expo-module.config.json
│   ├── index.js
│   └── android/
│       ├── build.gradle       usb-serial-for-android dependency
│       └── src/main/java/expo/modules/mwserial/MwSerialModule.kt
└── esp32/ESP32_MSP_Test/      ESP32 test firmware (teeno connection ek saath)
```

### Data kaise bahta hai

```
HTML UI (WebView)  ── postMessage {t:'write', b64} ──►  App.js  ──►  MwSerial.write()  ──►  BT / USB / TCP
       ▲                                                                                      │
       └── window.__fromNative({t:'data', b64:[...]}) ◄── App.js (20 ms batch) ◄── onData event ┘
```

MSP ka encode/decode HTML ke andar JavaScript mein hota hai. Kotlin module sirf bytes aage-peeche karta hai.

---

## APK banana (Expo EAS cloud)

PC par ek baar ye install karo: **Node.js 20 ya naya** (nodejs.org se LTS).

```bash
# 1. project folder mein jao aur packages install karo
cd mwconf-app
npm install

# 2. EAS CLI install karo aur Expo account se login karo (account free hai: expo.dev)
npm install -g eas-cli
eas login

# 3. APK build karo
eas build -p android --profile preview
```

Pehli baar ye do sawaal puchega, dono par **Yes** bolo:
- *"Would you like to automatically create an EAS project?"*
- *"Generate a new Android Keystore?"*

Build Expo ke cloud par chalega (10-20 minute). Khatam hone par ek **link aur QR code** milega. Phone se QR scan karo, APK download karo aur install karo. Phone "unknown sources" ki permission maangega, allow kar dena.

> Free plan mein build queue mein thoda intezaar karna pad sakta hai.

### Bina cloud ke (optional)

Android Studio + JDK 17 install ho to phone USB debugging se jodke chalao: `npx expo run:android`

### UI badalna ho to

`web/MultiWiiConf-Web.html` edit karo, phir `npm run build-ui` chalao aur dobara build karo.

---

## Connect kaise karna hai

### Bluetooth
1. ESP32 par `BluetoothSerial` chalu karo (ya HC-05 lagao).
2. Phone ki **Bluetooth settings** mein device ko pehle **pair** karo (HC-05 ka PIN aksar `1234` ya `0000`).
3. App mein **Bluetooth** dabao. Pehli baar "Nearby devices" permission maangega, allow karo.
4. List se device chuno.

**Dhyan do:**
- Sirf **original ESP32 (WROOM/WROVER)** mein Classic Bluetooth hota hai. **ESP32-S2, S3, C3, C6 mein nahi**, unke liye WiFi ya USB use karo.
- HC-05 ka default baud **9600** hota hai, jabki MultiWii 115200 use karta hai. HC-05 ko AT command (`AT+UART=115200,0,0`) se 115200 par set karna padega.

### USB (OTG)
1. OTG adapter se board ko phone mein lagao.
2. Upar baud rate chuno (MultiWii: 115200).
3. **USB** dabao, device chuno, aur Android ka "Allow access" popup accept karo.

Supported chips: CP210x, CH340/CH341, FTDI, PL2303, aur CDC-ACM (Arduino Uno/Mega, ESP32-S3 native USB).

### WiFi
1. ESP32 ko hotspot (AP) mode mein chalao aur TCP server shuru karo (test sketch port 23 use karta hai).
2. Phone ko ESP32 ke WiFi se jodo. Android "is network par internet nahi hai" bolega: **"Stay connected"** chuno.
3. App mein **WiFi** dabao, IP `192.168.4.1` aur port `23` daalo, Connect dabao.

App socket ko seedha WiFi network se bind karti hai, taaki internet na hone par bhi traffic mobile data par na chala jaye.

---

## ESP32 test firmware

`esp32/ESP32_MSP_Test/ESP32_MSP_Test.ino` ko Arduino IDE se ESP32 par upload karo (board: *ESP32 Dev Module*). Ye ek saath ye sab karta hai:
- USB Serial par MSP (115200)
- Bluetooth naam `ESP32_FC`
- WiFi hotspot `ESP32_FC` (password `12345678`), TCP port 23

Ye nakli data bhejta hai aur PID/RC/AUX settings RAM mein rakhta hai, taaki app ka har button test ho sake. Apne asli flight controller mein isi tarah har port ke bytes `mspFeed()` ko do aur `evaluateCommand()` mein apne asli variables bhejo.

---

## Native module API (`modules/mw-serial`)

| Function | Kaam |
|---|---|
| `listBluetooth()` | Paired devices: `[{name, address}]` |
| `connectBluetooth(address)` | SPP socket kholna (secure fail ho to insecure se dobara try) |
| `connectTcp(host, port)` | WiFi TCP socket, 5 s timeout |
| `listUsb()` | USB serial devices: `[{deviceId, name, detail}]` |
| `connectUsb(deviceId, baud)` | Permission maangna + port kholna (8N1) |
| `write(base64)` | Bytes bhejna (sync, isliye frames ka order nahi bigadta) |
| `close()` | Jo bhi connection khula hai use band karna |

Events: `onData {b64}`, `onClose {reason}`.

---

## Versions

Expo SDK 58, React Native 0.88.1, React 19.3, react-native-webview 14.0.1, usb-serial-for-android 3.12.0.
