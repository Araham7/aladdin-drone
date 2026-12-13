# Aladdin Drone

**ESP32 par bana poora DIY quadcopter ecosystem: flight controller firmware, apna 2.4 GHz remote, aur phone se configure karne wali app.**

MultiWii se inspired, lekin code naya likha gaya hai. Ye project study aur DIY makers ki madad ke liye hai.

> **License:** [MIT](LICENSE) · **Use apne risk par:** pehle [DISCLAIMER](ESP32-Flight-Controller/DISCLAIMER.md) padho · **Status:** abhi asli hardware par test nahi hua (neeche dekho)

![QUAD-X motor layout](ESP32-Flight-Controller/images/quadx-motor-layout.svg)

---

## Table of Contents

1. [Repo me kya hai](#1-repo-me-kya-hai)
2. [System kaise juda hai](#2-system-kaise-juda-hai)
3. [Hardware (short)](#3-hardware-short)
4. [Quick start](#4-quick-start)
5. [Folder structure](#5-folder-structure)
6. [Versions](#6-versions)
7. [Testing aur status](#7-testing-aur-status)
8. [Safety](#8-safety)
9. [License aur credits](#9-license-aur-credits)

---

## 1. Repo me kya hai

| Folder | Kya hai | Tech | Detail |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](ESP32-Flight-Controller/) | Drone ka dimaag: IMU, PID, QUAD-X mixer, arming, failsafe, MSP, GPS (pos hold / RTH) | C++ · Arduino / PlatformIO · FreeRTOS | [README (design doc)](ESP32-Flight-Controller/README.md) |
| [`ESP32-DIY-Transmitter/`](ESP32-DIY-Transmitter/) | Apna 8-channel remote: 2 gimbals, switches, OLED, drone battery telemetry | C++ · Arduino · nRF24 | [README](ESP32-DIY-Transmitter/README.md) |
| [`MultiWii-Config-App/`](MultiWii-Config-App/) | MultiWiiConf jaisi Android app: calibration, PID, modes, live attitude | React Native + Expo · Kotlin (USB module) | [README](MultiWii-Config-App/README.md) |

---

## 2. System kaise juda hai

```
 ┌──────────────────┐   nRF24 2.4 GHz (RC, 8 ch)   ┌──────────────────────┐
 │  DIY Transmitter │ ───────────────────────────► │  ESP32 Flight        │
 │  (ESP32 + nRF24) │ ◄─────────────────────────── │  Controller          │
 └──────────────────┘   ACK telemetry (battery,    │  (ESP32 + nRF24 +    │
                         armed / failsafe)         │   ICM-20948 + GPS)   │
                                                   └──────────┬───────────┘
                                                              │ MSP v1
                                                  USB / Bluetooth / WiFi
                                                              │
                                                   ┌──────────▼───────────┐
                                                   │  MultiWii Config App │
                                                   │  (Android phone)     │
                                                   └──────────────────────┘
```

- **Remote → Drone:** `protocol.h` me define 19-byte packet (8 channel + seq + CRC). Ye file transmitter aur FC dono me **exact same** honi chahiye.
- **Drone → App:** MultiWii ka MSP v1 protocol (`$M<` / `$M>`), plus kuch custom commands (50–99): ESC calibration, link stats, failsafe config, arm-block reason.
- **WiFi:** FC ka apna AP `ESP32_FC`, app me `192.168.4.1:23`.

---

## 3. Hardware (short)

| Part | Drone (FC) | Remote |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, sirf acc + gyro) · backup MPU6050 | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2 potentiometer gimbals (Mode 2) |

Poori BOM, pin map aur wiring: [FC README §2–§5](ESP32-Flight-Controller/README.md#2-hardware-bom) · [Transmitter README](ESP32-DIY-Transmitter/README.md#3-components-required)

![FC wiring](ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. Quick start

### Flight Controller

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · Library: **RF24** (TMRh20)
2. `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` kholo → Upload
   (ya PlatformIO me folder kholo → Build → Upload)
3. Settings `src/config.h` me (pins, IMU, ESC protocol, BT/WiFi on/off)

### Transmitter

1. `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` upload karo
2. Pehle `tests/T01…T05` ek-ek karke chalao (gimbal, switches, nRF24, OLED, battery)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html → web/ui.js
npm run android      # phone USB debugging se (Android Studio + JDK 17)
npm run apk          # ya EAS se installable APK
```

App sirf browser me bhi chalti hai: `web/MultiWiiConf-Web.html` kholo (Demo mode).

### Host unit tests (PC par, bina ESP32)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ chahiye → 110 tests
```

---

## 5. Folder structure

```
aladdin-drone/
├── ESP32-Flight-Controller/
│   ├── firmware/ESP32_FlightController/
│   │   ├── src/
│   │   │   ├── core/       scheduler, state, timing, types
│   │   │   ├── hal/        i2c, spi, uart, pwm, rmt, adc, storage
│   │   │   ├── drivers/    ICM-20948, MPU6050, BMP280, compass, GPS, nRF24, ESC, LED, buzzer
│   │   │   ├── sensors/    gyro, acc, mag, baro, battery, alignment
│   │   │   ├── flight/     IMU filter, PID, mixer, modes, arming, failsafe, alt hold, tuning
│   │   │   ├── nav/        GPS, geo maths, pos hold, RTH
│   │   │   ├── rx/         nRF24 receiver, RC commands
│   │   │   ├── comms/      MSP, USB / BT / WiFi links, telemetry
│   │   │   ├── settings/   defaults + NVS
│   │   │   └── shared/     protocol.h (remote ke saath same)
│   │   ├── tests/          T01–T12 hardware test sketches
│   │   └── host_tests/     PC unit tests (110)
│   ├── images/
│   ├── DISCLAIMER.md
│   └── LICENSE
├── ESP32-DIY-Transmitter/
│   ├── firmware/ESP32_Transmitter/
│   ├── receiver/ESP32_Receiver_Test/
│   ├── tests/              T01–T05
│   └── images/
├── MultiWii-Config-App/
│   ├── App.js · index.js · app.json · eas.json
│   ├── web/                UI (HTML) + generated ui.js
│   ├── modules/mw-serial/  USB serial native module (Kotlin)
│   ├── scripts/build-ui.js
│   └── esp32/ESP32_MSP_Test/
├── CHANGELOG.md
├── LICENSE
└── README.md
```

---

## 6. Versions

Har part ka apna version hai ([Semantic Versioning](https://semver.org/)):

| Part | Version | Kahan likha hai |
|---|---|---|
| Flight Controller firmware | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter firmware | 1.1 | `ESP32_Transmitter.ino` header |
| Config App | 1.0.1 | `app.json` → `version` |

Badlav ki history: [CHANGELOG.md](CHANGELOG.md)

---

## 7. Testing aur status

| Check | Result |
|---|---|
| Host unit tests (mixer, PID, IMU, arming, failsafe, MSP, GPS, RTH, alt hold…) | ✅ 110 / 110 |
| Closed-loop physics sim (20° roll / −15° pitch se ANGLE mode) | ✅ 3 s me seedha, bina oscillation |
| ESP32 compiler (core 2.0.17 + 3.3.0), MPU6050 version | ✅ 0 warnings |
| ICM-20948 SPI driver, asli ESP32 compiler par | ⚠️ abhi nahi hua |
| **Asli hardware par flight** | ❌ **abhi nahi hua** |

Hardware test order: FC ke `tests/T01b → T12`, **propeller utaar ke**, ek-ek part. Detail: [FC README §23](ESP32-Flight-Controller/README.md#23-testing-plan-t01t12)

---

## 8. Safety

- Bench par, motor test aur ESC calibration ke time **hamesha propeller utaar do**.
- Har flight se pehle failsafe check: zameen par ARM → remote band → motors band hone chahiye.
- Lipo battery ko dhyan se charge / store karo.
- Drone udane ke apne desh ke kanoon follow karo (India: DGCA Drone Rules 2021, Digital Sky).

Poora notice: [DISCLAIMER.md](ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. License aur credits

- **License:** [MIT](LICENSE) © 2026 Araham Abeddin
- **Credits:** Inspired by [MultiWii](http://www.multiwii.com/) (Alexandre Dubus and contributors): flight modes, MSP protocol format aur configurator ka idea. Code naya likha gaya hai. MultiWii aur uske authors ka is project se koi sambandh nahi hai.
- USB serial: [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · Radio: [RF24](https://github.com/nRF24/RF24) (TMRh20)
