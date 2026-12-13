🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · **🇮🇳 தமிழ்** · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# Aladdin Drone

**ESP32-இல் உருவான முழுமையான DIY குவாட்காப்டர் அமைப்பு: ஃப்ளைட் கன்ட்ரோலர் ஃபர்ம்வேர், சொந்த 2.4 GHz ரிமோட், மற்றும் போன் அல்லது பிரவுசரிலிருந்து ட்ரோனை கான்ஃபிகர் செய்யும் ஆப்.**

MultiWii-யால் ஊக்கம் பெற்றது, ஆனால் கோட் புதிதாக எழுதப்பட்டது. கற்றலுக்காகவும் DIY மேக்கர்களுக்கு உதவவும் உருவாக்கப்பட்டது.

> **உரிமம்:** [MIT](../LICENSE) · **உங்கள் சொந்தப் பொறுப்பில் பயன்படுத்துங்கள்:** முதலில் [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) படியுங்கள் · **நிலை:** உண்மையான ஹார்ட்வேரில் இன்னும் பறக்கவிடப்படவில்லை

---

## 🚁 கான்ஃபிக் ஆப்பை பிரவுசரில் முயற்சி செய்யுங்கள்

ட்ரோனை கான்ஃபிகர் செய்யும் GUI நேரடியாக பிரவுசரில் இயங்கும், எதையும் நிறுவ வேண்டியதில்லை:

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf வெப் UI ஸ்கிரீன்ஷாட்"></a>

*ஆப்பைத் திறக்க ஸ்கிரீன்ஷாட்டைக் கிளிக் செய்யுங்கள்.*

- **Demo** பட்டன்: ஹார்ட்வேர் இல்லாமல், போலி ஃப்ளைட் கன்ட்ரோலருடன் முழு ஆப்பையும் இயக்கலாம்.
- டெஸ்க்டாப் Chrome / Edge-இல் USB கேபிள் மூலம் உண்மையான FC-ஐ இணைக்கலாம் (Web Serial).
- ஆஃப்லைன்: `MultiWii-Config-App/web/MultiWiiConf-Web.html` கோப்பை நேரடியாக பிரவுசரில் திறக்கவும்.

> 💡 GitHub இணைப்புகளை அதே டேபில் திறக்கும். புதிய டேபுக்கு: டெஸ்க்டாப்பில் Ctrl/Cmd + கிளிக், போனில் நீண்ட நேரம் அழுத்தவும் → "Open in new tab".

---

## 1. இந்த ரெப்போவில் என்ன உள்ளது

| ஃபோல்டர் | என்ன | தொழில்நுட்பம் | ஆவணம் |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | ட்ரோனின் மூளை: IMU, PID, QUAD-X மிக்ஸர், ஆர்மிங், ஃபெயில்சேஃப், MSP, GPS (பொசிஷன் ஹோல்ட் / RTH) | C++ · Arduino / PlatformIO · FreeRTOS | [வழிகாட்டி](../ESP32-Flight-Controller/languages/README.ta.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | சொந்த 8-சேனல் ரிமோட்: 2 கிம்பல்கள், சுவிட்சுகள், OLED, ட்ரோன் பேட்டரி டெலிமெட்ரி | C++ · Arduino · nRF24 | [வழிகாட்டி](../ESP32-DIY-Transmitter/languages/README.ta.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | MultiWiiConf போன்ற ஆப்: கேலிப்ரேஷன், PID, மோடுகள், நேரடி ஆட்டிட்யூட் (Android + பிரவுசர்) | React Native + Expo · Kotlin · HTML/JS | [வழிகாட்டி](../MultiWii-Config-App/languages/README.ta.md) |

---

## 2. அனைத்தும் எப்படி இணைகின்றன

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **ரிமோட் → ட்ரோன்:** `protocol.h`-இல் வரையறுக்கப்பட்ட 19-பைட் பாக்கெட் (8 சேனல் + வரிசை எண் + CRC). இந்தக் கோப்பு டிரான்ஸ்மிட்டர் மற்றும் FC இரண்டிலும் **சரியாக ஒன்றாக** இருக்க வேண்டும்.
- **ட்ரோன் ↔ ஆப்:** MultiWii-யின் MSP v1 புரோட்டோகால் (`$M<` / `$M>`), கூடவே தனிப்பயன் கட்டளைகள் (50–99): ESC கேலிப்ரேஷன், லிங்க் புள்ளிவிவரம், ஃபெயில்சேஃப் அமைப்பு, ஆர்ம் ஆகாததற்கான காரணம்.
- **WiFi:** FC தனது சொந்த அக்சஸ் பாயிண்ட் `ESP32_FC`-ஐ உருவாக்கும்; ஆப்பில் `192.168.4.1:23` கொடுக்கவும்.

---

## 3. ஹார்ட்வேர் (சுருக்கம்)

| பாகம் | ட்ரோன் (FC) | ரிமோட் |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

முழு BOM, பின் மேப் மற்றும் வயரிங்: [Flight Controller](../ESP32-Flight-Controller/languages/README.ta.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.ta.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. விரைவுத் தொடக்கம்

### Flight Controller

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · லைப்ரரி: **RF24** (TMRh20)
2. `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` திறந்து → Upload (அல்லது PlatformIO-வில் ஃபோல்டரைத் திறந்து → Build → Upload)
3. எல்லா அமைப்புகளும் `src/config.h`-இல் (பின்கள், IMU, ESC புரோட்டோகால், Bluetooth/WiFi ஆன்/ஆஃப்)

ICM-20948-க்குப் பதிலாக **MPU6050** பயன்படுத்த வேண்டுமா? வயரிங் + கோட் மாற்றம்: [MPU6050 வழிகாட்டி](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h`-இல் ஒரே ஒரு வரி).

### Transmitter

1. `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` அப்லோட் செய்யவும் (லைப்ரரிகள்: RF24, U8g2)
2. முதலில் `tests/T01…T05`-ஐ ஒவ்வொன்றாக இயக்கவும் (கிம்பல், சுவிட்சுகள், nRF24, OLED, பேட்டரி)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

பிரவுசர் பதிப்பு: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### ஹோஸ்ட் யூனிட் டெஸ்ட்கள் (PC-இல், ESP32 இல்லாமல்)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. ஃபோல்டர் அமைப்பு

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

## 6. பதிப்புகள்

ஒவ்வொரு பகுதிக்கும் தனிப் பதிப்பு உள்ளது ([Semantic Versioning](https://semver.org/)):

| பகுதி | பதிப்பு | எங்கே |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

மாற்ற வரலாறு: [CHANGELOG.md](../CHANGELOG.md)

---

## 7. சோதனை மற்றும் நிலை

| சோதனை | முடிவு |
|---|---|
| ஹோஸ்ட் யூனிட் டெஸ்ட்கள் (மிக்ஸர், PID, IMU, ஆர்மிங், ஃபெயில்சேஃப், MSP, GPS, RTH, ஆல்ட் ஹோல்ட்…) | ✅ 110 / 110 |
| குளோஸ்டு-லூப் இயற்பியல் சிமுலேஷன் (20° ரோல் / −15° பிட்சிலிருந்து ANGLE மோடு) | ✅ |
| ESP32 கம்பைலர் (core 2.0.17 + 3.3.0), MPU6050 பில்டு | ✅ 0 warnings |
| உண்மையான ESP32 கம்பைலரில் ICM-20948 SPI டிரைவர்: இன்னும் செய்யவில்லை | ⚠️ |
| **உண்மையான ஹார்ட்வேரில் பறத்தல்: இன்னும் செய்யவில்லை** | ❌ |

ஹார்ட்வேர் சோதனை வரிசை: FC-யின் `tests/T01b → T12`, **ப்ரொப்பல்லர்களை கழற்றிவிட்டு**, ஒவ்வொரு பாகமாக.

---

## 8. பாதுகாப்பு

- பெஞ்ச் வேலை, மோட்டார் டெஸ்ட் மற்றும் ESC கேலிப்ரேஷனின்போது **எப்போதும் ப்ரொப்பல்லர்களை கழற்றவும்**.
- ஒவ்வொரு பறப்புக்கும் முன் ஃபெயில்சேஃப் சோதிக்கவும்: தரையில் ARM → ரிமோட்டை அணைக்கவும் → மோட்டார்கள் நிற்க வேண்டும்.
- LiPo பேட்டரிகளை கவனமாக சார்ஜ் செய்து வைக்கவும்.
- உங்கள் நாட்டின் ட்ரோன் சட்டங்களைப் பின்பற்றவும் (இந்தியா: Drone Rules 2021, Digital Sky).

முழு அறிவிப்பு: [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. உரிமம் மற்றும் நன்றி

- **உரிமம்:** [MIT](../LICENSE) © 2026 Araham Abeddin
- **நன்றி:** [MultiWii](http://www.multiwii.com/) (Alexandre Dubus மற்றும் பங்களிப்பாளர்கள்) மூலம் ஊக்கம் பெற்றது: ஃப்ளைட் மோடுகள், MSP புரோட்டோகால் வடிவம் மற்றும் கான்ஃபிகரேட்டர் யோசனை. கோட் புதிதாக எழுதப்பட்டது; MultiWii மற்றும் அதன் ஆசிரியர்களுக்கு இந்தத் திட்டத்துடன் தொடர்பில்லை.
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
