🌐 **🇬🇧 English** · [🇮🇳 Hinglish](languages/README.hinglish.md) · [🇮🇳 বাংলা](languages/README.bn.md) · [🇮🇳 हिन्दी](languages/README.hi.md) · [🇮🇳 தமிழ்](languages/README.ta.md) · [🇮🇳 മലയാളം](languages/README.ml.md) · [🇨🇳 中文](languages/README.zh.md) · [🇯🇵 日本語](languages/README.ja.md) · [🇷🇺 Русский](languages/README.ru.md) · [🇸🇦 العربية](languages/README.ar.md)

---

# MultiWii Config App

**Configure and calibrate a MultiWii/MSP flight controller (like the Aladdin FC) from an Android phone or a browser.**

> 📘 Full technical guide (Hinglish, ~140 lines): [README.hinglish.md](languages/README.hinglish.md). This page is a short overview.

---

## 🚁 Try the config app in your browser

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf web UI screenshot"></a>

*Click the screenshot to open the app.*

- **Demo** button: run the whole app against a simulated flight controller, no hardware needed.
- Desktop Chrome / Edge: connect a real FC over a USB cable (Web Serial).
- Offline: open `MultiWii-Config-App/web/MultiWiiConf-Web.html` directly in a browser.

> 💡 GitHub opens links in the same tab. For a new tab: Ctrl/Cmd + click on desktop, or long-press → "Open in new tab" on a phone.

---

## Connections

| Connection | Details |
|---|---|
| **Bluetooth** | Classic Bluetooth SPP: ESP32 (`BluetoothSerial`), HC-05, HC-06; paired devices only |
| **USB (OTG)** | OTG cable: ESP32 dev boards (CP2102 / CH340), ESP32-S3 native USB, Arduino Uno / Nano / Mega |
| **WiFi** | TCP socket, default `192.168.4.1:23` |
| **Demo** | Built-in simulated flight controller, no hardware needed |

---

## Features

- Live status, attitude horizon, compass, motors and RC channels
- Sensor graph (acc, gyro, mag, altitude, heading)
- Read / write PID, RC rates and expo, AUX switch modes
- Accelerometer and magnetometer calibration
- Motor test (props off!), failsafe and battery warning settings
- GPS panel: fix, satellites, position, distance and direction to home
- Save / load settings to a file, MSP traffic log

---

## Build & upload

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

Edit the UI in `web/MultiWiiConf-Web.html`, then run `npm run build-ui` and build again.

---

## How it works

- The whole UI is one HTML file (`web/MultiWiiConf-Web.html`), shown inside a WebView in the Android app and also usable as a normal web page.
- `App.js` passes bytes between the UI and the native side; `modules/mw-serial` is a small Kotlin module for USB serial (usb-serial-for-android).
- `esp32/ESP32_MSP_Test` is a test firmware that answers MSP over USB, Bluetooth and WiFi at the same time.

---

**License:** [MIT](../LICENSE) · **Disclaimer:** [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../README.md)
