🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · **🇮🇳 മലയാളം** · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# Aladdin Drone

**ESP32-ൽ നിർമ്മിച്ച പൂർണ്ണമായ DIY ക്വാഡ്‌കോപ്റ്റർ സംവിധാനം: ഫ്ലൈറ്റ് കൺട്രോളർ ഫേംവെയർ, സ്വന്തം 2.4 GHz റിമോട്ട്, ഫോണിൽ നിന്നോ ബ്രൗസറിൽ നിന്നോ ഡ്രോൺ കോൺഫിഗർ ചെയ്യാനുള്ള ആപ്പ്.**

MultiWii-യിൽ നിന്ന് പ്രചോദനം ഉൾക്കൊണ്ടത്, പക്ഷേ കോഡ് പുതുതായി എഴുതിയതാണ്. പഠനത്തിനും DIY മേക്കർമാരെ സഹായിക്കാനും വേണ്ടി.

> **ലൈസൻസ്:** [MIT](../LICENSE) · **സ്വന്തം ഉത്തരവാദിത്തത്തിൽ ഉപയോഗിക്കുക:** ആദ്യം [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) വായിക്കുക · **നില:** യഥാർത്ഥ ഹാർഡ്‌വെയറിൽ ഇതുവരെ പറത്തിയിട്ടില്ല

---

## 🚁 കോൺഫിഗ് ആപ്പ് ബ്രൗസറിൽ പരീക്ഷിക്കൂ

ഡ്രോൺ കോൺഫിഗർ ചെയ്യുന്ന GUI നേരിട്ട് ബ്രൗസറിൽ പ്രവർത്തിക്കും, ഒന്നും ഇൻസ്റ്റാൾ ചെയ്യേണ്ട:

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf വെബ് UI സ്ക്രീൻഷോട്ട്"></a>

*ആപ്പ് തുറക്കാൻ സ്ക്രീൻഷോട്ടിൽ ക്ലിക്ക് ചെയ്യുക.*

- **Demo** ബട്ടൺ: ഹാർഡ്‌വെയർ ഇല്ലാതെ, വ്യാജ ഫ്ലൈറ്റ് കൺട്രോളറുമായി മുഴുവൻ ആപ്പും പ്രവർത്തിപ്പിക്കാം.
- ഡെസ്ക്ടോപ്പ് Chrome / Edge-ൽ USB കേബിൾ വഴി യഥാർത്ഥ FC ബന്ധിപ്പിക്കാം (Web Serial).
- ഓഫ്‌ലൈൻ: `MultiWii-Config-App/web/MultiWiiConf-Web.html` ഫയൽ നേരിട്ട് ബ്രൗസറിൽ തുറക്കുക.

> 💡 GitHub ലിങ്കുകൾ അതേ ടാബിൽ തുറക്കും. പുതിയ ടാബിനായി: ഡെസ്ക്ടോപ്പിൽ Ctrl/Cmd + ക്ലിക്ക്, ഫോണിൽ നീണ്ട അമർത്തൽ → "Open in new tab".

---

## 1. ഈ റിപ്പോയിൽ എന്തൊക്കെ

| ഫോൾഡർ | എന്ത് | സാങ്കേതികവിദ്യ | ഡോക്സ് |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | ഡ്രോണിന്റെ തലച്ചോറ്: IMU, PID, QUAD-X മിക്സർ, ആർമിംഗ്, ഫെയിൽസേഫ്, MSP, GPS (പൊസിഷൻ ഹോൾഡ് / RTH) | C++ · Arduino / PlatformIO · FreeRTOS | [ഗൈഡ്](../ESP32-Flight-Controller/languages/README.ml.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | സ്വന്തം 8-ചാനൽ റിമോട്ട്: 2 ഗിംബലുകൾ, സ്വിച്ചുകൾ, OLED, ഡ്രോൺ ബാറ്ററി ടെലിമെട്രി | C++ · Arduino · nRF24 | [ഗൈഡ്](../ESP32-DIY-Transmitter/languages/README.ml.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | MultiWiiConf പോലുള്ള ആപ്പ്: കാലിബ്രേഷൻ, PID, മോഡുകൾ, ലൈവ് ആറ്റിറ്റ്യൂഡ് (Android + ബ്രൗസർ) | React Native + Expo · Kotlin · HTML/JS | [ഗൈഡ്](../MultiWii-Config-App/languages/README.ml.md) |

---

## 2. എല്ലാം എങ്ങനെ ബന്ധിപ്പിച്ചിരിക്കുന്നു

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **റിമോട്ട് → ഡ്രോൺ:** `protocol.h`-ൽ നിർവചിച്ച 19-ബൈറ്റ് പാക്കറ്റ് (8 ചാനൽ + ക്രമസംഖ്യ + CRC). ഈ ഫയൽ ട്രാൻസ്മിറ്ററിലും FC-യിലും **കൃത്യമായി ഒന്നായിരിക്കണം**.
- **ഡ്രോൺ ↔ ആപ്പ്:** MultiWii-യുടെ MSP v1 പ്രോട്ടോക്കോൾ (`$M<` / `$M>`), ഒപ്പം കസ്റ്റം കമാൻഡുകൾ (50–99): ESC കാലിബ്രേഷൻ, ലിങ്ക് സ്റ്റാറ്റ്സ്, ഫെയിൽസേഫ് സജ്ജീകരണം, ആർം ആകാത്തതിന്റെ കാരണം.
- **WiFi:** FC സ്വന്തം ആക്സസ് പോയിന്റ് `ESP32_FC` ഉണ്ടാക്കുന്നു; ആപ്പിൽ `192.168.4.1:23` നൽകുക.

---

## 3. ഹാർഡ്‌വെയർ (ചുരുക്കം)

| ഭാഗം | ഡ്രോൺ (FC) | റിമോട്ട് |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

പൂർണ്ണ BOM, പിൻ മാപ്പ്, വയറിംഗ്: [Flight Controller](../ESP32-Flight-Controller/languages/README.ml.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.ml.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. വേഗത്തിൽ തുടങ്ങാം

### Flight Controller

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · ലൈബ്രറി: **RF24** (TMRh20)
2. `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` തുറക്കുക → Upload (അല്ലെങ്കിൽ PlatformIO-ൽ ഫോൾഡർ തുറക്കുക → Build → Upload)
3. എല്ലാ സജ്ജീകരണങ്ങളും `src/config.h`-ൽ (പിനുകൾ, IMU, ESC പ്രോട്ടോക്കോൾ, Bluetooth/WiFi ഓൺ/ഓഫ്)

ICM-20948-ന് പകരം **MPU6050** ഉപയോഗിക്കണോ? വയറിംഗ് + കോഡ് മാറ്റം: [MPU6050 ഗൈഡ്](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h`-ൽ ഒരു വരി മാത്രം).

### Transmitter

1. `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` അപ്‌ലോഡ് ചെയ്യുക (ലൈബ്രറികൾ: RF24, U8g2)
2. ആദ്യം `tests/T01…T05` ഓരോന്നായി പ്രവർത്തിപ്പിക്കുക (ഗിംബൽ, സ്വിച്ചുകൾ, nRF24, OLED, ബാറ്ററി)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

ബ്രൗസർ പതിപ്പ്: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### ഹോസ്റ്റ് യൂണിറ്റ് ടെസ്റ്റുകൾ (PC-യിൽ, ESP32 ഇല്ലാതെ)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. ഫോൾഡർ ഘടന

```mermaid
flowchart LR
    ROOT["aladdin-drone/"]

    ROOT --> FCD["ESP32-Flight-Controller/"]
    ROOT --> TXD["ESP32-DIY-Transmitter/"]
    ROOT --> APD["MultiWii-Config-App/"]
    ROOT --> RF["CHANGELOG.md<br/>LICENSE<br/>README.*.md"]

    FCD --> FW["firmware/ESP32_FlightController/"]
    FCD --> FCO["images/<br/>DISCLAIMER.md<br/>LICENSE"]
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

## 6. പതിപ്പുകൾ

ഓരോ ഭാഗത്തിനും സ്വന്തം പതിപ്പുണ്ട് ([Semantic Versioning](https://semver.org/)):

| ഭാഗം | പതിപ്പ് | എവിടെ |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

മാറ്റങ്ങളുടെ ചരിത്രം: [CHANGELOG.md](../CHANGELOG.md)

---

## 7. പരിശോധനയും നിലയും

| പരിശോധന | ഫലം |
|---|---|
| ഹോസ്റ്റ് യൂണിറ്റ് ടെസ്റ്റുകൾ (മിക്സർ, PID, IMU, ആർമിംഗ്, ഫെയിൽസേഫ്, MSP, GPS, RTH, ആൾട്ട് ഹോൾഡ്…) | ✅ 110 / 110 |
| ക്ലോസ്ഡ്-ലൂപ്പ് ഫിസിക്സ് സിമുലേഷൻ (20° റോൾ / −15° പിച്ചിൽ നിന്ന് ANGLE മോഡ്) | ✅ |
| ESP32 കംപൈലർ (core 2.0.17 + 3.3.0), MPU6050 ബിൽഡ് | ✅ 0 warnings |
| യഥാർത്ഥ ESP32 കംപൈലറിൽ ICM-20948 SPI ഡ്രൈവർ: ഇതുവരെ ചെയ്തിട്ടില്ല | ⚠️ |
| **യഥാർത്ഥ ഹാർഡ്‌വെയറിൽ പറക്കൽ: ഇതുവരെ ചെയ്തിട്ടില്ല** | ❌ |

ഹാർഡ്‌വെയർ ടെസ്റ്റ് ക്രമം: FC-യുടെ `tests/T01b → T12`, **പ്രൊപ്പല്ലറുകൾ അഴിച്ചുമാറ്റി**, ഓരോ ഭാഗമായി.

---

## 8. സുരക്ഷ

- ബെഞ്ച് ജോലി, മോട്ടോർ ടെസ്റ്റ്, ESC കാലിബ്രേഷൻ എന്നിവയ്ക്കിടെ **എപ്പോഴും പ്രൊപ്പല്ലറുകൾ അഴിച്ചുമാറ്റുക**.
- ഓരോ പറക്കലിനും മുമ്പ് ഫെയിൽസേഫ് പരിശോധിക്കുക: നിലത്ത് ARM → റിമോട്ട് ഓഫ് ചെയ്യുക → മോട്ടോറുകൾ നിൽക്കണം.
- LiPo ബാറ്ററികൾ ശ്രദ്ധയോടെ ചാർജ് ചെയ്ത് സൂക്ഷിക്കുക.
- നിങ്ങളുടെ രാജ്യത്തെ ഡ്രോൺ നിയമങ്ങൾ പാലിക്കുക (ഇന്ത്യ: Drone Rules 2021, Digital Sky).

പൂർണ്ണ അറിയിപ്പ്: [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. ലൈസൻസും കടപ്പാടും

- **ലൈസൻസ്:** [MIT](../LICENSE) © 2026 Araham Abeddin
- **കടപ്പാട്:** [MultiWii](http://www.multiwii.com/) (Alexandre Dubus-ഉം സഹപ്രവർത്തകരും) പ്രചോദനം: ഫ്ലൈറ്റ് മോഡുകൾ, MSP പ്രോട്ടോക്കോൾ ഫോർമാറ്റ്, കോൺഫിഗറേറ്റർ ആശയം. കോഡ് പുതുതായി എഴുതിയതാണ്; MultiWii-ക്കോ അതിന്റെ രചയിതാക്കൾക്കോ ഈ പ്രോജക്റ്റുമായി ബന്ധമില്ല.
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
