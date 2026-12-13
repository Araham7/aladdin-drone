🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · **🇮🇳 हिन्दी** · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# Aladdin Drone

**ESP32 पर बना पूरा DIY क्वाडकॉप्टर इकोसिस्टम: फ्लाइट कंट्रोलर फर्मवेयर, अपना 2.4 GHz रिमोट, और फ़ोन या ब्राउज़र से ड्रोन कॉन्फ़िगर करने वाला ऐप।**

MultiWii से प्रेरित, लेकिन कोड नया लिखा गया है। यह प्रोजेक्ट सीखने और DIY मेकर्स की मदद के लिए है।

> **लाइसेंस:** [MIT](../LICENSE) · **अपने जोखिम पर इस्तेमाल करें:** पहले [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) पढ़ें · **स्थिति:** अभी असली हार्डवेयर पर उड़ाया नहीं गया

---

## 🚁 कॉन्फ़िग ऐप ब्राउज़र में चलाकर देखें

ड्रोन कॉन्फ़िगर करने वाला GUI सीधे ब्राउज़र में चलता है, कुछ इंस्टॉल नहीं करना:

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf वेब UI स्क्रीनशॉट"></a>

*ऐप खोलने के लिए स्क्रीनशॉट पर क्लिक करें।*

- **Demo** बटन: बिना हार्डवेयर के, नकली फ्लाइट कंट्रोलर के साथ पूरा ऐप चलाएँ।
- डेस्कटॉप Chrome / Edge पर USB केबल से असली FC जोड़ सकते हैं (Web Serial)।
- ऑफ़लाइन: `MultiWii-Config-App/web/MultiWiiConf-Web.html` फ़ाइल सीधे ब्राउज़र में खोलें।

> 💡 GitHub लिंक को उसी टैब में खोलता है। नए टैब के लिए: डेस्कटॉप पर Ctrl/Cmd + क्लिक, फ़ोन पर देर तक दबाएँ → "Open in new tab"।

---

## 1. इस रिपॉज़िटरी में क्या है

| फ़ोल्डर | क्या है | टेक | डॉक्स |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | ड्रोन का दिमाग: IMU, PID, QUAD-X मिक्सर, आर्मिंग, फ़ेलसेफ़, MSP, GPS (पोज़िशन होल्ड / RTH) | C++ · Arduino / PlatformIO · FreeRTOS | [गाइड](../ESP32-Flight-Controller/languages/README.hi.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | अपना 8-चैनल रिमोट: 2 गिम्बल, स्विच, OLED, ड्रोन बैटरी टेलीमेट्री | C++ · Arduino · nRF24 | [गाइड](../ESP32-DIY-Transmitter/languages/README.hi.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | MultiWiiConf जैसा ऐप: कैलिब्रेशन, PID, मोड, लाइव एटीट्यूड (Android + ब्राउज़र) | React Native + Expo · Kotlin · HTML/JS | [गाइड](../MultiWii-Config-App/languages/README.hi.md) |

---

## 2. सब कुछ कैसे जुड़ा है

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **रिमोट → ड्रोन:** `protocol.h` में तय 19-बाइट पैकेट (8 चैनल + सीक्वेंस + CRC)। यह फ़ाइल ट्रांसमीटर और FC दोनों में **बिल्कुल एक जैसी** होनी चाहिए।
- **ड्रोन ↔ ऐप:** MultiWii का MSP v1 प्रोटोकॉल (`$M<` / `$M>`), साथ में कस्टम कमांड (50–99): ESC कैलिब्रेशन, लिंक स्टैट्स, फ़ेलसेफ़ सेटिंग, आर्म न होने का कारण।
- **WiFi:** FC अपना एक्सेस पॉइंट `ESP32_FC` बनाता है; ऐप में `192.168.4.1:23` डालें।

---

## 3. हार्डवेयर (संक्षेप में)

| पार्ट | ड्रोन (FC) | रिमोट |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

पूरी BOM, पिन मैप और वायरिंग: [Flight Controller](../ESP32-Flight-Controller/languages/README.hi.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.hi.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. जल्दी शुरू करें

### Flight Controller

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · लाइब्रेरी: **RF24** (TMRh20)
2. `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` खोलें → Upload (या PlatformIO में फ़ोल्डर खोलें → Build → Upload)
3. सारी सेटिंग `src/config.h` में हैं (पिन, IMU, ESC प्रोटोकॉल, Bluetooth/WiFi चालू/बंद)

ICM-20948 की जगह **MPU6050** लगाना है? वायरिंग + कोड बदलाव: [MPU6050 गाइड](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h` में सिर्फ़ एक लाइन)।

### Transmitter

1. `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` अपलोड करें (लाइब्रेरी: RF24, U8g2)
2. पहले `tests/T01…T05` एक-एक करके चलाएँ (गिम्बल, स्विच, nRF24, OLED, बैटरी)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

ब्राउज़र वर्ज़न: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### होस्ट यूनिट टेस्ट (PC पर, बिना ESP32)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. फ़ोल्डर संरचना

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

## 6. वर्ज़न

हर पार्ट का अपना वर्ज़न है ([Semantic Versioning](https://semver.org/)):

| पार्ट | वर्ज़न | कहाँ लिखा है |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

बदलाव का इतिहास: [CHANGELOG.md](../CHANGELOG.md)

---

## 7. टेस्टिंग और स्थिति

| जाँच | नतीजा |
|---|---|
| होस्ट यूनिट टेस्ट (मिक्सर, PID, IMU, आर्मिंग, फ़ेलसेफ़, MSP, GPS, RTH, ऑल्ट होल्ड…) | ✅ 110 / 110 |
| क्लोज़्ड-लूप फ़िज़िक्स सिमुलेशन (20° रोल / −15° पिच से ANGLE मोड) | ✅ |
| ESP32 कंपाइलर (core 2.0.17 + 3.3.0), MPU6050 बिल्ड | ✅ 0 warnings |
| ICM-20948 SPI ड्राइवर असली ESP32 कंपाइलर पर: अभी नहीं हुआ | ⚠️ |
| **असली हार्डवेयर पर उड़ान: अभी नहीं हुई** | ❌ |

हार्डवेयर टेस्ट का क्रम: FC के `tests/T01b → T12`, **प्रोपेलर उतारकर**, एक-एक पार्ट।

---

## 8. सुरक्षा

- बेंच पर काम, मोटर टेस्ट और ESC कैलिब्रेशन के समय **हमेशा प्रोपेलर उतार दें**।
- हर उड़ान से पहले फ़ेलसेफ़ जाँचें: ज़मीन पर ARM → रिमोट बंद → मोटर रुक जाने चाहिए।
- LiPo बैटरी को सावधानी से चार्ज और स्टोर करें।
- अपने देश के ड्रोन क़ानून मानें (भारत: Drone Rules 2021, Digital Sky)।

पूरा नोटिस: [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. लाइसेंस और श्रेय

- **लाइसेंस:** [MIT](../LICENSE) © 2026 Araham Abeddin
- **श्रेय:** [MultiWii](http://www.multiwii.com/) (Alexandre Dubus और साथी) से प्रेरित: फ़्लाइट मोड, MSP प्रोटोकॉल का फ़ॉर्मेट और कॉन्फ़िगरेटर का विचार। कोड नया लिखा गया है; MultiWii और उसके लेखकों का इस प्रोजेक्ट से कोई संबंध नहीं है।
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
