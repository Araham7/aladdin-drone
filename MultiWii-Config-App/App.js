import { useCallback, useEffect, useRef } from 'react';
import { PermissionsAndroid, Platform, StatusBar, StyleSheet } from 'react-native';
import { SafeAreaProvider, SafeAreaView } from 'react-native-safe-area-context';
import { WebView } from 'react-native-webview';
import MwSerial from './modules/mw-serial';
import html from './web/ui';

const NO_NATIVE_MSG =
  'Bluetooth / USB / WiFi sirf EAS se bani APK mein chalte hain. Expo Go mein ye native module nahi hota. Abhi Demo use karo.';

// Android 12+ (API 31) par paired Bluetooth devices dekhne ke liye runtime permission chahiye.
async function ensureBluetoothPermission() {
  if (Platform.OS !== 'android' || Platform.Version < 31) return;
  const res = await PermissionsAndroid.request(PermissionsAndroid.PERMISSIONS.BLUETOOTH_CONNECT);
  if (res !== PermissionsAndroid.RESULTS.GRANTED) {
    throw new Error('Bluetooth permission nahi mili. App settings mein "Nearby devices" allow karo.');
  }
}

export default function App() {
  const webRef = useRef(null);
  const rxQueue = useRef([]);

  // Native -> WebView: JSON message ko page ke window.__fromNative() tak pahunchao
  const toWeb = useCallback((msg) => {
    webRef.current?.injectJavaScript(
      `window.__fromNative && window.__fromNative(${JSON.stringify(msg)}); true;`
    );
  }, []);

  useEffect(() => {
    if (!MwSerial) return undefined; // Expo Go: native module nahi hai
    // Serial se aaye bytes ko 20 ms ke batch mein WebView ko bhejo (har chhote chunk par inject karna mehenga hai)
    const dataSub = MwSerial.addListener('onData', (e) => rxQueue.current.push(e.b64));
    const closeSub = MwSerial.addListener('onClose', (e) => toWeb({ t: 'closed', reason: e.reason }));
    const flush = setInterval(() => {
      if (!rxQueue.current.length) return;
      const batch = rxQueue.current;
      rxQueue.current = [];
      toWeb({ t: 'data', b64: batch });
    }, 20);
    return () => {
      clearInterval(flush);
      dataSub.remove();
      closeSub.remove();
      MwSerial.close().catch(() => {});
    };
  }, [toWeb]);

  // WebView -> Native: UI ke button yahan message bhejte hain
  const onMessage = useCallback(async (event) => {
    let m;
    try {
      m = JSON.parse(event.nativeEvent.data);
    } catch {
      return;
    }
    if (!MwSerial) {
      if (m.t === 'list' || m.t === 'connect') toWeb({ t: 'error', msg: NO_NATIVE_MSG });
      return;
    }
    try {
      switch (m.t) {
        case 'list': {
          if (m.kind === 'bt') {
            await ensureBluetoothPermission();
            const list = await MwSerial.listBluetooth();
            toWeb({ t: 'list', kind: 'bt', devices: list.map((d) => ({ id: d.address, name: d.name, detail: d.address })) });
          } else {
            const list = await MwSerial.listUsb();
            toWeb({ t: 'list', kind: 'usb', devices: list.map((d) => ({ id: String(d.deviceId), name: d.name, detail: d.detail })) });
          }
          break;
        }
        case 'connect': {
          if (m.kind === 'bt') await MwSerial.connectBluetooth(m.id);
          else if (m.kind === 'wifi') await MwSerial.connectTcp(String(m.host), Number(m.port) || 23);
          else await MwSerial.connectUsb(Number(m.id), Number(m.baud) || 115200);
          rxQueue.current = [];
          toWeb({ t: 'connected', kind: m.kind, name: m.name });
          break;
        }
        case 'write':
          MwSerial.write(m.b64);
          break;
        case 'close':
          await MwSerial.close();
          break;
      }
    } catch (e) {
      toWeb({ t: 'error', msg: String((e && e.message) || e) });
    }
  }, [toWeb]);

  return (
    <SafeAreaProvider>
      <StatusBar barStyle="light-content" backgroundColor="#0b0c0e" />
      <SafeAreaView style={styles.root} edges={['top', 'bottom', 'left', 'right']}>
        <WebView
          ref={webRef}
          style={styles.web}
          originWhitelist={['*']}
          source={{ html }}
          onMessage={onMessage}
          javaScriptEnabled
          domStorageEnabled
          setSupportMultipleWindows={false}
          overScrollMode="never"
        />
      </SafeAreaView>
    </SafeAreaProvider>
  );
}

const styles = StyleSheet.create({
  root: { flex: 1, backgroundColor: '#0b0c0e' },
  web: { flex: 1, backgroundColor: '#101214' },
});
