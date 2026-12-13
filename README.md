🌐 **🇬🇧 English** · [🇮🇳 Hinglish](languages/README.hinglish.md) · [🇮🇳 বাংলা](languages/README.bn.md) · [🇮🇳 हिन्दी](languages/README.hi.md) · [🇮🇳 தமிழ்](languages/README.ta.md) · [🇮🇳 മലയാളം](languages/README.ml.md) · [🇨🇳 中文](languages/README.zh.md) · [🇯🇵 日本語](languages/README.ja.md) · [🇷🇺 Русский](languages/README.ru.md) · [🇸🇦 العربية](languages/README.ar.md)

---

# Aladdin Drone

**A complete DIY quadcopter ecosystem on ESP32: flight controller firmware, your own 2.4 GHz remote, and an app to configure the drone from your phone or browser.**

Inspired by MultiWii, but the code is newly written. Made for learning and to help DIY makers.

> **License:** [MIT](LICENSE) · **Use at your own risk:** read the [DISCLAIMER](ESP32-Flight-Controller/DISCLAIMER.md) first · **Status:** not yet flown on real hardware
>
> 📚 **Guides:** [docs/](docs/README.md): getting started, testing (T01–T12), calibration, PID tuning, pre-flight checklist, troubleshooting, FAQ

---

## 🚁 Try the config app in your browser

The drone configuration GUI runs right in your browser, nothing to install:

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf web UI screenshot"></a>

*Click the screenshot to open the app.*

- **Demo** button: run the whole app against a simulated flight controller, no hardware needed.
- Desktop Chrome / Edge: connect a real FC over a USB cable (Web Serial).
- Offline: open `MultiWii-Config-App/web/MultiWiiConf-Web.html` directly in a browser.

> 💡 GitHub opens links in the same tab. For a new tab: Ctrl/Cmd + click on desktop, or long-press → "Open in new tab" on a phone.

---

## 1. What's in this repo

| Folder | What it is | Tech | Docs |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](ESP32-Flight-Controller/) | The drone's brain: IMU, PID, QUAD-X mixer, arming, failsafe, MSP, GPS (position hold / RTH) | C++ · Arduino / PlatformIO · FreeRTOS | [Guide](ESP32-Flight-Controller/README.md) |
| [`ESP32-DIY-Transmitter/`](ESP32-DIY-Transmitter/) | Your own 8-channel remote: 2 gimbals, switches, OLED, drone battery telemetry | C++ · Arduino · nRF24 | [Guide](ESP32-DIY-Transmitter/README.md) |
| [`MultiWii-Config-App/`](MultiWii-Config-App/) | MultiWiiConf-style app: calibration, PID, modes, live attitude (Android + browser) | React Native + Expo · Kotlin · HTML/JS | [Guide](MultiWii-Config-App/README.md) |

---

## 2. How it all connects

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **Remote → Drone:** 19-byte packet (8 channels + sequence + CRC) defined in `protocol.h`. This file must be **exactly the same** in the transmitter and the FC.
- **Drone ↔ App:** MultiWii MSP v1 protocol (`$M<` / `$M>`), plus custom commands (50–99): ESC calibration, link stats, failsafe config, arm-block reason.
- **WiFi:** the FC creates its own access point `ESP32_FC`; in the app use `192.168.4.1:23`.

---

## 3. Hardware (summary)

| Part | Drone (FC) | Remote |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

Full BOM, pin map and wiring: [Flight Controller](ESP32-Flight-Controller/README.md) · [Transmitter](ESP32-DIY-Transmitter/README.md)

![FC wiring](ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. Quick start

### Flight Controller

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · Library: **RF24** (TMRh20)
2. Open `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` → Upload (or open the folder in PlatformIO → Build → Upload)
3. All settings are in `src/config.h` (pins, IMU, ESC protocol, Bluetooth/WiFi on/off)

Using an **MPU6050** instead of the ICM-20948? Wiring + code change: [MPU6050 guide](ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (one line in `config.h`).

### Transmitter

1. Upload `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` (libraries: RF24, U8g2)
2. First run `tests/T01…T05` one by one (gimbals, switches, nRF24, OLED, battery)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

Browser version: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### Host unit tests (on a PC, no ESP32)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. Folder structure

```mermaid
flowchart LR
    ROOT["aladdin-drone/"]

    ROOT --> FCD["ESP32-Flight-Controller/"]
    ROOT --> TXD["ESP32-DIY-Transmitter/"]
    ROOT --> APD["MultiWii-Config-App/"]
    ROOT --> DOC["docs/<br/>guides"]
    ROOT --> RF["CHANGELOG.md<br/>LICENSE<br/>README.md + languages/"]

    FCD --> FW["firmware/ESP32_FlightController/"]
    FCD --> FCO["images/<br/>languages/<br/>DISCLAIMER.md<br/>LICENSE"]
    FW --> SRC["src/"]
    FW --> FT["tests/<br/>T01–T12"]
    FW --> HT["host_tests/<br/>110 unit tests"]
    SRC --> S1["core/<br/>scheduler, state, timing, types"]
    SRC --> S2["hal/<br/>i2c, spi, uart, pwm, rmt, adc, storage"]
    SRC --> S3["drivers/<br/>ICM-20948, MPU6050, BMP280, compass,<br/>GPS, nRF24, ESC, LED, buzzer"]
    SRC --> S4["sensors/<br/>gyro, acc, mag, baro, battery, alignment"]
    SRC --> S5["flight/<br/>IMU filter, PID, mixer, modes, arming,<br/>failsafe, alt hold, tuning"]
    SRC --> S6["nav/<br/>GPS, geo maths, pos hold, RTH"]
    SRC --> S7["rx/<br/>nRF24 receiver, RC commands"]
    SRC --> S8["comms/<br/>MSP, USB / BT / WiFi, telemetry"]
    SRC --> S9["settings/<br/>defaults + NVS"]
    SRC --> S10["shared/<br/>protocol.h"]

    TXD --> T1["firmware/ESP32_Transmitter/"]
    TXD --> T2["receiver/ESP32_Receiver_Test/"]
    TXD --> T3["tests/<br/>T01–T05"]
    TXD --> T4["images/"]

    APD --> A1["App.js, index.js,<br/>app.json, eas.json"]
    APD --> A2["web/<br/>UI (HTML) + ui.js"]
    APD --> A3["modules/mw-serial/<br/>USB serial (Kotlin)"]
    APD --> A4["scripts/build-ui.js"]
    APD --> A5["esp32/ESP32_MSP_Test/"]
    APD --> A6["images/"]
```

---

## 6. Versions

Each part has its own version ([Semantic Versioning](https://semver.org/)):

| Part | Version | Where |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

Change history: [CHANGELOG.md](CHANGELOG.md)

---

## 7. Testing & status

| Check | Result |
|---|---|
| Host unit tests (mixer, PID, IMU, arming, failsafe, MSP, GPS, RTH, alt hold…) | ✅ 110 / 110 |
| Closed-loop physics sim (ANGLE mode from 20° roll / −15° pitch) | ✅ |
| ESP32 compiler (core 2.0.17 + 3.3.0), MPU6050 build | ✅ 0 warnings |
| ICM-20948 SPI driver on the real ESP32 compiler: not done yet | ⚠️ |
| **Flight on real hardware: not done yet** | ❌ |

Hardware test order: FC `tests/T01b → T12`, **with propellers removed**, one part at a time.

---

## 8. Safety

- **Always remove the propellers** for bench work, motor tests and ESC calibration.
- Check failsafe before every flight: arm on the ground → switch the remote off → motors must stop.
- Charge and store LiPo batteries carefully.
- Follow your country's drone laws (India: Drone Rules 2021, Digital Sky).

Full notice: [DISCLAIMER.md](ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. License & credits

- **License:** [MIT](LICENSE) © 2026 Araham Abeddin
- **Credits:** inspired by [MultiWii](http://www.multiwii.com/) (Alexandre Dubus and contributors): flight modes, the MSP protocol format and the configurator idea. The code is newly written; MultiWii and its authors are not affiliated with this project.
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
