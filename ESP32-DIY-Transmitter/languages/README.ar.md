<div dir="rtl" align="right">

🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · **🇸🇦 العربية**

---

# ESP32 DIY Transmitter

**جهاز تحكم بثماني قنوات وتردد 2.4 GHz لوحدة التحكم Aladdin: ESP32 + nRF24L01 PA+LNA + عصوان + شاشة OLED.**

![Remote](../images/remote-and-drone.svg)

> 📘 الدليل التقني الكامل (Hinglish، ~820 سطر): [README.hinglish.md](README.hinglish.md). هذه الصفحة نظرة عامة مختصرة.

---

## المزايا

- 8 قنوات: Roll وPitch وYaw وThrottle وARM وMODE وBTN1 وBTN2 (ترتيب MultiWii، 1000–2000)
- nRF24: 250 kbps، القناة 110، CRC-16، 50 حزمة في الثانية
- تعود بطارية الطائرة وحالة التسليح / فقد الإشارة كقياسات عن بُعد
- معايرة العصي (الأدنى / المنتصف / الأقصى) محفوظة في الذاكرة
- أمان عند التشغيل: يبقى الإرسال مطفأً ما دام ARM مفعّلًا أو الخانق مرفوعًا
- تنبيهات عند فقد الاتصال وانخفاض بطارية جهاز التحكم
- جودة الاتصال بالنسبة المئوية على شاشة OLED التي تعمل على نواة مستقلة

---

## المكوّنات

| القطعة | العدد |
|---|---|
| ESP32-WROOM-32 DevKit | 1 |
| nRF24L01+ PA+LNA (+ adapter) | 1 |
| Potentiometer gimbal | 2 |
| 1.3" SH1106 / 0.96" SSD1306 OLED | 1 |
| Toggle switch (ARM) · 3-pos switch (MODE) | 1 · 1 |
| Push button | 2 |
| Buzzer + BC547 · LED | 1 · 1 |
| 18650 Li-ion + TP4056 charger + MT3608 boost (5 V) | 1 |

---

## مخطط الأطراف

| الوظيفة | طرف ESP32 |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

العصي والبطارية على أطراف ADC1 (لا يعمل ADC2 مع WiFi). أطراف الإقلاع 0 و2 و12 و15 وأطراف الذاكرة 6–11 متروكة فارغة.

---

## إعداد البرمجيات

1. Arduino IDE 2.x مع **esp32 by Espressif Systems** (3.x) من Boards Manager
2. المكتبات: **RF24** (TMRh20) و**U8g2** (olikraus)
3. Board **ESP32 Dev Module** ← افتح `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` ← Upload. يجب أن يبقى `config.h` و`protocol.h` في المجلد نفسه.

---

## الاختبارات

| الاختبار | ما الذي يفحصه |
|---|---|
| `T01` | ADC للعصي: تتحرك المحاور الأربعة بسلاسة من طرف إلى طرف |
| `T02` | المفاتيح والأزرار: تتغيّر حالة ARM وMODE وBTN1/BTN2 |
| `T03` | فحص nRF24 + ماسح قنوات 2.4 GHz |
| `T04` | شاشة OLED عبر I2C |
| `T05` | قراءة جهد بطارية جهاز التحكم |
| `receiver/ESP32_Receiver_Test` | ESP32 ثانٍ كمستقبِل: يعرض القنوات الثماني ويرسل القياسات عن بُعد |

شغّلها بهذا الترتيب قبل البرنامج الرئيسي.

---

## السلامة

- انزع مراوح الطائرة أثناء اختبار جهاز التحكم.
- عند التشغيل يجب أن يكون مفتاح ARM على OFF والخانق في الأسفل.
- يجب أن يكون `protocol.h` متطابقًا في جهاز التحكم ووحدة التحكم في الطيران.

---

**الترخيص:** [MIT](../../LICENSE) · **إخلاء المسؤولية:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [→ Aladdin Drone](../../languages/README.ar.md)


</div>
