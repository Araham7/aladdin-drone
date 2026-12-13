# Changelog

Is repo ke saare important badlav yahan likhe jaate hain.
Format [Keep a Changelog](https://keepachangelog.com/) jaisa hai, aur har part [Semantic Versioning](https://semver.org/) follow karta hai.

Har part ka version alag chalta hai:

- **FC** = ESP32 Flight Controller firmware (`src/version.h`)
- **TX** = ESP32 DIY Transmitter firmware (`ESP32_Transmitter.ino` header)
- **APP** = MultiWii Config App (`app.json`)

## [Unreleased]

### Added
- `docs/` folder: English guides (getting started, testing T01–T12, calibration, PID tuning, pre-flight checklist, troubleshooting, FAQ). Root README se link.

### Changed
- Translated READMEs ab har folder ke `languages/` sub-folder me hain (root, FC, TX, APP). Bahar sirf ek `README.md`; saare language links update kiye.
- Har folder me default `README.md` ab **English** hai. FC / TX / APP ka poora Hinglish technical guide ab `languages/README.hinglish.md` me (language bar se badal sakte ho).
- **FC:** Wiring diagram ab default IMU ICM-20948 (SPI: CS D27, SCLK D14, MISO D34, MOSI D15) dikhata hai; GPS box Holybro M8N + IST8310, D35 ab spare. "Image me abhi MPU6050 hai" wale note saari READMEs se hataaye.

## 2026-12-13 — Pehla public upload

### Added
- **FC 1.0.0:** ESP32 flight controller: FreeRTOS scheduler, ICM-20948 (SPI) / MPU6050 IMU, complementary filter, cascaded PID, QUAD-X mixer, PWM + DShot600 ESC, arming checks, failsafe (disarm / land / RTH), MSP v1 over USB / Bluetooth / WiFi, BMP280 alt hold, GPS pos hold + RTH (experimental), remote se PID tuning, NVS settings.
- **FC:** Hardware test sketches T01–T12, aur 110 host unit tests (`host_tests/`).
- **TX 1.1:** nRF24 8-channel transmitter: stick calibration, startup safety, failsafe, link quality, OLED screens, drone battery telemetry. Test sketches T01–T05 aur receiver test.
- **APP 1.0.1:** MultiWiiConf-style Android app (Expo): Bluetooth, USB (`mw-serial` Kotlin module) aur WiFi connection, Demo mode.
- Root README, CHANGELOG, MIT LICENSE.
- Root README ke diagrams (system overview, folder structure) Mermaid me.
- Config App ka web UI GitHub Pages par (`.github/workflows/pages.yml`): https://araham7.github.io/aladdin-drone/
- README 10 bhashaon me (English, Hinglish, বাংলা, हिन्दी, தமிழ், മലയാളം, 中文, 日本語, Русский, العربية), har page par language bar. Root `README.md` ab English hai, Hinglish `README.hinglish.md` me. Teeno folders me `README.<lang>.md` overview; poora technical guide `README.md` (Hinglish) me.
- Root aur App README me live web app link + screenshot (`MultiWii-Config-App/images/web-ui-screenshot.jpg`).
- FC firmware README me "MPU6050 use karna ho to" guide: wiring, `config.h` badlav, orientation check, test sketches.

### Fixed
- Sub-folder READMEs me `images/*.png` (jo repo me nahi the) ki jagah `.svg`.
- Transmitter README: "next step" me IMU ab ICM-20948 (backup MPU6050).
- `MultiWii-Config-App/.gitignore`: `android/` ki jagah `/android/`, taaki `modules/mw-serial/android/` (USB module) ignore na ho.

### Known issues
- Asli hardware par abhi koi flight test nahi hua.
- ICM-20948 SPI driver asli ESP32 compiler par abhi compile nahi hua.
- FC README `v1.1` (ICM-20948) bolta hai, lekin `version.h` me `FC_VERSION_STR` abhi `1.0.0` hai.
- APP: `package.json` me `1.0.0`, `app.json` me `1.0.1`.
