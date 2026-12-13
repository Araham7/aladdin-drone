<div dir="rtl" align="right">

🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · **🇸🇦 العربية**

---

# Aladdin Drone

**منظومة طائرة رباعية المراوح كاملة تُصنع يدويًا على ESP32: برنامج وحدة التحكم في الطيران، وجهاز تحكم لاسلكي خاص بتردد 2.4 GHz، وتطبيق لضبط الطائرة من الهاتف أو المتصفح.**

مستوحى من MultiWii، لكن الكود مكتوب من جديد. المشروع للتعلّم ولمساعدة هواة الصناعة اليدوية (DIY).

> **الترخيص:** [MIT](../LICENSE) · **الاستخدام على مسؤوليتك:** اقرأ [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) أولًا · **الحالة:** لم تُجرَّب في طيران حقيقي بعد

---

## 🚁 جرّب تطبيق الضبط في المتصفح

واجهة ضبط الطائرة تعمل مباشرة في المتصفح، دون أي تثبيت:

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="لقطة شاشة لواجهة MultiWiiConf على الويب"></a>

*اضغط على لقطة الشاشة لفتح التطبيق.*

- زر **Demo**: شغّل التطبيق كاملًا مع وحدة تحكم طيران افتراضية، دون أي عتاد.
- على Chrome / Edge في الحاسوب: يمكن توصيل وحدة تحكم حقيقية بكابل USB (Web Serial).
- دون إنترنت: افتح الملف `MultiWii-Config-App/web/MultiWiiConf-Web.html` مباشرة في المتصفح.

> 💡 يفتح GitHub الروابط في نفس التبويب. لفتحها في تبويب جديد: Ctrl/Cmd + نقرة على الحاسوب، أو ضغطة طويلة ← "فتح في علامة تبويب جديدة" على الهاتف.

---

## 1. محتويات المستودع

| المجلد | ما هو | التقنية | التوثيق |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | عقل الطائرة: IMU، PID، خالط QUAD-X، التسليح، الحماية عند فقد الإشارة، MSP، GPS (تثبيت الموقع / العودة للمنزل) | C++ · Arduino / PlatformIO · FreeRTOS | [الدليل](../ESP32-Flight-Controller/languages/README.ar.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | جهاز تحكم خاص بثماني قنوات: عصوان، مفاتيح، شاشة OLED، قراءة بطارية الطائرة | C++ · Arduino · nRF24 | [الدليل](../ESP32-DIY-Transmitter/languages/README.ar.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | تطبيق على طراز MultiWiiConf: معايرة، PID، أوضاع طيران، وضعية الطائرة لحظيًا (Android + متصفح) | React Native + Expo · Kotlin · HTML/JS | [الدليل](../MultiWii-Config-App/languages/README.ar.md) |

---

## 2. كيف تترابط الأجزاء

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **جهاز التحكم ← الطائرة:** حزمة من 19 بايت (8 قنوات + رقم تسلسلي + CRC) معرّفة في `protocol.h`. يجب أن يكون هذا الملف **متطابقًا تمامًا** في جهاز التحكم ووحدة التحكم في الطيران.
- **الطائرة ↔ التطبيق:** بروتوكول MSP v1 من MultiWii (`$M<` / `$M>`) مع أوامر خاصة (50–99): معايرة ESC، إحصاءات الاتصال، إعدادات فقد الإشارة، سبب رفض التسليح.
- **WiFi:** تنشئ وحدة التحكم نقطة اتصال خاصة بها `ESP32_FC`؛ استخدم في التطبيق `192.168.4.1:23`.

---

## 3. العتاد (ملخّص)

| القطعة | الطائرة (FC) | جهاز التحكم |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

قائمة القطع الكاملة ومخطط الأطراف والتوصيلات: [Flight Controller](../ESP32-Flight-Controller/languages/README.ar.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.ar.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. البدء السريع

### Flight Controller

1. Arduino IDE 2.x ← Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · المكتبة: **RF24** (TMRh20)
2. افتح `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` ← Upload (أو افتح المجلد في PlatformIO ← Build ← Upload)
3. كل الإعدادات في `src/config.h` (الأطراف، IMU، بروتوكول ESC، تشغيل/إيقاف Bluetooth وWiFi)

تريد استخدام **MPU6050** بدل ICM-20948؟ التوصيل وتعديل الكود: [دليل MPU6050](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (سطر واحد فقط في `config.h`).

### Transmitter

1. ارفع `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` (المكتبات: RF24 وU8g2)
2. شغّل أولًا `tests/T01…T05` واحدًا تلو الآخر (العصي، المفاتيح، nRF24، الشاشة، البطارية)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

نسخة المتصفح: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### اختبارات الوحدات على الحاسوب (دون ESP32)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. هيكل المجلدات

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

## 6. الإصدارات

لكل جزء إصداره الخاص ([الإصدار الدلالي](https://semver.org/)):

| الجزء | الإصدار | مكان كتابته |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

سجل التغييرات: [CHANGELOG.md](../CHANGELOG.md)

---

## 7. الاختبار والحالة

| الفحص | النتيجة |
|---|---|
| اختبارات الوحدات على الحاسوب (الخالط، PID، IMU، التسليح، فقد الإشارة، MSP، GPS، العودة للمنزل، تثبيت الارتفاع…) | ✅ 110 / 110 |
| محاكاة فيزيائية بحلقة مغلقة (وضع ANGLE من ميلان 20° / انحدار −15°) | ✅ |
| مترجم ESP32 (core 2.0.17 + 3.3.0)، نسخة MPU6050 | ✅ 0 warnings |
| مشغّل ICM-20948 عبر SPI على مترجم ESP32 الحقيقي: لم يتم بعد | ⚠️ |
| **الطيران على عتاد حقيقي: لم يتم بعد** | ❌ |

ترتيب اختبار العتاد: `tests/T01b ← T12` لوحدة التحكم، **مع نزع المراوح**، قطعة بعد قطعة.

---

## 8. السلامة

- **انزع المراوح دائمًا** أثناء العمل على الطاولة واختبار المحركات ومعايرة ESC.
- افحص الحماية عند فقد الإشارة قبل كل طيران: سلّح الطائرة على الأرض ← أطفئ جهاز التحكم ← يجب أن تتوقف المحركات.
- اشحن بطاريات LiPo وخزّنها بحذر.
- التزم بقوانين الطائرات المسيّرة في بلدك (الهند: Drone Rules 2021، Digital Sky).

النص الكامل: [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. الترخيص والشكر

- **الترخيص:** [MIT](../LICENSE) © 2026 Araham Abeddin
- **الشكر:** مستوحى من [MultiWii](http://www.multiwii.com/) (Alexandre Dubus والمساهمون): أوضاع الطيران، وصيغة بروتوكول MSP، وفكرة أداة الضبط. الكود مكتوب من جديد؛ ولا علاقة لـ MultiWii أو مؤلفيه بهذا المشروع.
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)


</div>
