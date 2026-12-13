import { requireOptionalNativeModule } from 'expo';

// Kotlin module: android/src/main/java/expo/modules/mwserial/MwSerialModule.kt
// Functions: listBluetooth(), connectBluetooth(address), connectTcp(host, port),
//            listUsb(), connectUsb(deviceId, baud), write(base64) [sync], close()
// Events:    onData { b64 }, onClose { reason }
//
// Expo Go mein ye native module nahi hota (sirf EAS/APK build mein hota hai).
// Tab ye null deta hai, aur App.js Demo mode chalne deta hai.
export default requireOptionalNativeModule('MwSerial');
