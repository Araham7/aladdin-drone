🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · **🇮🇳 বাংলা** · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# Aladdin Drone

**ESP32-এ তৈরি একটি সম্পূর্ণ DIY কোয়াডকপ্টার ইকোসিস্টেম: ফ্লাইট কন্ট্রোলার ফার্মওয়্যার, নিজের 2.4 GHz রিমোট, আর ফোন বা ব্রাউজার থেকে ড্রোন কনফিগার করার অ্যাপ।**

MultiWii থেকে অনুপ্রাণিত, কিন্তু কোড নতুন করে লেখা। এই প্রজেক্ট শেখার জন্য এবং DIY মেকারদের সাহায্যের জন্য।

> **লাইসেন্স:** [MIT](../LICENSE) · **নিজের ঝুঁকিতে ব্যবহার করুন:** আগে [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) পড়ুন · **অবস্থা:** এখনও আসল হার্ডওয়্যারে ওড়ানো হয়নি

---

## 🚁 কনফিগ অ্যাপ ব্রাউজারে চালিয়ে দেখুন

ড্রোন কনফিগার করার GUI সরাসরি ব্রাউজারে চলে, কিছু ইনস্টল করতে হবে না:

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf ওয়েব UI স্ক্রিনশট"></a>

*অ্যাপ খুলতে স্ক্রিনশটে ক্লিক করুন।*

- **Demo** বোতাম: কোনো হার্ডওয়্যার ছাড়াই নকল ফ্লাইট কন্ট্রোলার দিয়ে পুরো অ্যাপ চালান।
- ডেস্কটপ Chrome / Edge-এ USB কেবল দিয়ে আসল FC যুক্ত করা যায় (Web Serial)।
- অফলাইন: `MultiWii-Config-App/web/MultiWiiConf-Web.html` ফাইলটি সরাসরি ব্রাউজারে খুলুন।

> 💡 GitHub লিংক একই ট্যাবে খোলে। নতুন ট্যাবের জন্য: ডেস্কটপে Ctrl/Cmd + ক্লিক, ফোনে লম্বা চাপ দিন → "Open in new tab"।

---

## 1. এই রিপোজিটরিতে কী আছে

| ফোল্ডার | কী | প্রযুক্তি | ডকস |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | ড্রোনের মস্তিষ্ক: IMU, PID, QUAD-X মিক্সার, আর্মিং, ফেইলসেফ, MSP, GPS (পজিশন হোল্ড / RTH) | C++ · Arduino / PlatformIO · FreeRTOS | [গাইড](../ESP32-Flight-Controller/languages/README.bn.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | নিজের 8-চ্যানেল রিমোট: 2টি গিম্বাল, সুইচ, OLED, ড্রোনের ব্যাটারি টেলিমেট্রি | C++ · Arduino · nRF24 | [গাইড](../ESP32-DIY-Transmitter/languages/README.bn.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | MultiWiiConf-এর মতো অ্যাপ: ক্যালিব্রেশন, PID, মোড, লাইভ অ্যাটিটিউড (Android + ব্রাউজার) | React Native + Expo · Kotlin · HTML/JS | [গাইড](../MultiWii-Config-App/languages/README.bn.md) |

---

## 2. সবকিছু কীভাবে যুক্ত

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **রিমোট → ড্রোন:** `protocol.h`-এ নির্ধারিত 19-বাইট প্যাকেট (8 চ্যানেল + সিকোয়েন্স + CRC)। এই ফাইল ট্রান্সমিটার আর FC দুটোতেই **হুবহু এক** হতে হবে।
- **ড্রোন ↔ অ্যাপ:** MultiWii-এর MSP v1 প্রোটোকল (`$M<` / `$M>`), সঙ্গে কাস্টম কমান্ড (50–99): ESC ক্যালিব্রেশন, লিংক স্ট্যাটস, ফেইলসেফ সেটিং, আর্ম না হওয়ার কারণ।
- **WiFi:** FC নিজের অ্যাক্সেস পয়েন্ট `ESP32_FC` তৈরি করে; অ্যাপে `192.168.4.1:23` দিন।

---

## 3. হার্ডওয়্যার (সংক্ষেপে)

| যন্ত্রাংশ | ড্রোন (FC) | রিমোট |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

সম্পূর্ণ BOM, পিন ম্যাপ ও ওয়্যারিং: [Flight Controller](../ESP32-Flight-Controller/languages/README.bn.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.bn.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. দ্রুত শুরু

### Flight Controller

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · লাইব্রেরি: **RF24** (TMRh20)
2. `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` খুলুন → Upload (অথবা PlatformIO-তে ফোল্ডার খুলুন → Build → Upload)
3. সব সেটিং `src/config.h`-এ (পিন, IMU, ESC প্রোটোকল, Bluetooth/WiFi চালু/বন্ধ)

ICM-20948-এর বদলে **MPU6050** লাগাবেন? ওয়্যারিং + কোড পরিবর্তন: [MPU6050 গাইড](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h`-এ মাত্র এক লাইন)।

### Transmitter

1. `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` আপলোড করুন (লাইব্রেরি: RF24, U8g2)
2. আগে `tests/T01…T05` একে একে চালান (গিম্বাল, সুইচ, nRF24, OLED, ব্যাটারি)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

ব্রাউজার সংস্করণ: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### হোস্ট ইউনিট টেস্ট (PC-তে, ESP32 ছাড়া)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. ফোল্ডার কাঠামো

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

## 6. সংস্করণ

প্রতিটি অংশের নিজস্ব সংস্করণ আছে ([Semantic Versioning](https://semver.org/)):

| অংশ | সংস্করণ | কোথায় লেখা |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

পরিবর্তনের ইতিহাস: [CHANGELOG.md](../CHANGELOG.md)

---

## 7. পরীক্ষা ও অবস্থা

| পরীক্ষা | ফলাফল |
|---|---|
| হোস্ট ইউনিট টেস্ট (মিক্সার, PID, IMU, আর্মিং, ফেইলসেফ, MSP, GPS, RTH, অল্ট হোল্ড…) | ✅ 110 / 110 |
| ক্লোজড-লুপ ফিজিক্স সিমুলেশন (20° রোল / −15° পিচ থেকে ANGLE মোড) | ✅ |
| ESP32 কম্পাইলার (core 2.0.17 + 3.3.0), MPU6050 বিল্ড | ✅ 0 warnings |
| আসল ESP32 কম্পাইলারে ICM-20948 SPI ড্রাইভার: এখনও হয়নি | ⚠️ |
| **আসল হার্ডওয়্যারে ওড়ানো: এখনও হয়নি** | ❌ |

হার্ডওয়্যার টেস্টের ক্রম: FC-এর `tests/T01b → T12`, **প্রপেলার খুলে রেখে**, একটা করে অংশ।

---

## 8. নিরাপত্তা

- বেঞ্চে কাজ, মোটর টেস্ট ও ESC ক্যালিব্রেশনের সময় **সবসময় প্রপেলার খুলে রাখুন**।
- প্রতি ওড়ার আগে ফেইলসেফ পরীক্ষা করুন: মাটিতে ARM → রিমোট বন্ধ → মোটর থেমে যেতে হবে।
- LiPo ব্যাটারি সাবধানে চার্জ ও সংরক্ষণ করুন।
- নিজের দেশের ড্রোন আইন মেনে চলুন (ভারত: Drone Rules 2021, Digital Sky)।

পূর্ণ নোটিস: [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. লাইসেন্স ও কৃতজ্ঞতা

- **লাইসেন্স:** [MIT](../LICENSE) © 2026 Araham Abeddin
- **কৃতজ্ঞতা:** [MultiWii](http://www.multiwii.com/) (Alexandre Dubus ও সহযোগীরা) থেকে অনুপ্রাণিত: ফ্লাইট মোড, MSP প্রোটোকলের ফরম্যাট ও কনফিগারেটরের ধারণা। কোড নতুন লেখা; MultiWii ও এর লেখকদের সঙ্গে এই প্রজেক্টের কোনো সম্পর্ক নেই।
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
