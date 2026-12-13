<div dir="rtl" align="right">

🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · **🇸🇦 العربية**

---

# ESP32 Flight Controller

**عقل الطائرة على ESP32-WROOM-32: يقرأ الحساسات، ويحافظ على اتزان الطائرة، ويوزّع القدرة على المحركات الأربعة، ويتواصل مع جهاز التحكم وتطبيق الضبط.**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 الدليل التقني الكامل (Hinglish، ~1200 سطر): [README.md](../README.md). هذه الصفحة نظرة عامة مختصرة.

---

## المزايا

- حلقة طيران بتردد 500 Hz على FreeRTOS (core 1)، والاتصالات على core 0
- IMU: ICM-20948 عبر SPI (افتراضي) أو MPU6050 عبر I2C؛ مرشّح تكاملي
- PID متتالي (الزاوية ← السرعة الزاوية)، أوضاع ACRO / ANGLE / HORIZON، خالط QUAD-X
- خرج ESC: PWM (SimonK) أو DShot600 (BLHeli_S)
- فحوصات قبل التسليح، كشف الاصطدام، حماية فقد الإشارة (فك التسليح / الهبوط / العودة للمنزل)
- MSP v1 عبر USB وBluetooth وWiFi؛ يعمل مع MultiWii Config App
- تثبيت الارتفاع بالبارومتر، وتثبيت الموقع والعودة للمنزل بـ GPS (تجريبي)
- ضبط PID من أزرار جهاز التحكم؛ الإعدادات محفوظة في NVS

---

## العتاد

| القطعة | الاختيار |
|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 |
| IMU | SparkFun ICM-20948 (SPI) · MPU6050 (I2C) |
| Radio | nRF24L01+ PA+LNA |
| GPS + compass | Holybro M8N (NEO-M8N + IST8310) |
| Barometer | BMP280 |
| ESC | 4× 30A SimonK (PWM) · BLHeli_S (DShot600) |
| Motor · Prop · Frame | 4× 2212 1000KV · 1045 · F450 |
| Battery | 3S LiPo 2200–3300 mAh |

---

## مخطط الأطراف

| الوظيفة | طرف ESP32 |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

صورة التوصيل ما زالت تُظهر MPU6050؛ جدول الأطراف أعلاه هو الصحيح.

---

## البناء والرفع

1. Arduino IDE 2.x ← Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · المكتبة: **RF24**
2. افتح `firmware/ESP32_FlightController/ESP32_FlightController.ino` ← Upload (أو PlatformIO: افتح المجلد ← Build ← Upload)
3. غيّر الأطراف وIMU وبروتوكول ESC وBluetooth/WiFi في `src/config.h`

تريد استخدام **MPU6050** بدل ICM-20948؟ التوصيل وتعديل الكود: [دليل MPU6050](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (سطر واحد فقط في `config.h`).

---

## بعد الرفع الأول

1. صفّارة واحدة (أو 3 صفّارات طويلة في أول تشغيل = الإعدادات الافتراضية) ← لا تحرّك الطائرة ← صفّارتان = الجيروسكوب سليم
2. ضع الطائرة مستوية ونفّذ **Calibrate ACC** من التطبيق. لن تتسلّح الطائرة دون ذلك.
3. التسليح: الخانق في الأسفل، الطائرة مستوية، الاتصال بجهاز التحكم سليم ← مفتاح ARM على ON ← صفّارة طويلة

---

## الاختبارات

- برامج اختبار العتاد في `firmware/ESP32_FlightController/tests/`: شغّل **T01b ← T12** بالترتيب، **دون مراوح**.
- 110 اختبار وحدة تعمل على الحاسوب دون ESP32:

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## السلامة

- **انزع المراوح دائمًا** أثناء العمل على الطاولة واختبار المحركات ومعايرة ESC.
- افحص الحماية عند فقد الإشارة قبل كل طيران: سلّح الطائرة على الأرض ← أطفئ جهاز التحكم ← يجب أن تتوقف المحركات.
- اشحن بطاريات LiPo وخزّنها بحذر.
- التزم بقوانين الطائرات المسيّرة في بلدك (الهند: Drone Rules 2021، Digital Sky).

---

**الترخيص:** [MIT](../../LICENSE) · **إخلاء المسؤولية:** [DISCLAIMER.md](../DISCLAIMER.md) · [→ Aladdin Drone](../../languages/README.ar.md)


</div>
