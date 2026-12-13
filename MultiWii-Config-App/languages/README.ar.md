<div dir="rtl" align="right">

🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · **🇸🇦 العربية**

---

# MultiWii Config App

**اضبط وعاير وحدة تحكم طيران MultiWii/MSP (مثل Aladdin FC) من هاتف Android أو من المتصفح.**

> 📘 الدليل التقني الكامل (Hinglish، ~140 سطر): [README.hinglish.md](README.hinglish.md). هذه الصفحة نظرة عامة مختصرة.

---

## 🚁 جرّب تطبيق الضبط في المتصفح

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="لقطة شاشة لواجهة MultiWiiConf على الويب"></a>

*اضغط على لقطة الشاشة لفتح التطبيق.*

- زر **Demo**: شغّل التطبيق كاملًا مع وحدة تحكم طيران افتراضية، دون أي عتاد.
- على Chrome / Edge في الحاسوب: يمكن توصيل وحدة تحكم حقيقية بكابل USB (Web Serial).
- دون إنترنت: افتح الملف `MultiWii-Config-App/web/MultiWiiConf-Web.html` مباشرة في المتصفح.

> 💡 يفتح GitHub الروابط في نفس التبويب. لفتحها في تبويب جديد: Ctrl/Cmd + نقرة على الحاسوب، أو ضغطة طويلة ← "فتح في علامة تبويب جديدة" على الهاتف.

---

## طرق الاتصال

| الاتصال | التفاصيل |
|---|---|
| **Bluetooth** | Bluetooth SPP الكلاسيكي: ESP32 (`BluetoothSerial`)، HC-05، HC-06؛ الأجهزة المقترنة فقط |
| **USB (OTG)** | كابل OTG: لوحات تطوير ESP32 (CP2102 / CH340)، USB الأصلي في ESP32-S3، Arduino Uno / Nano / Mega |
| **WiFi** | مقبس TCP، الافتراضي `192.168.4.1:23` |
| **Demo** | وحدة تحكم طيران افتراضية مدمجة، دون حاجة إلى عتاد |

---

## المزايا

- حالة لحظية، مؤشر وضعية، بوصلة، المحركات وقنوات التحكم
- رسم بياني للحساسات (التسارع، الجيروسكوب، المغناطيسية، الارتفاع، الاتجاه)
- قراءة / كتابة PID ومعدلات RC وexpo وأوضاع مفاتيح AUX
- معايرة مقياس التسارع ومقياس المغناطيسية
- اختبار المحركات (دون مراوح!)، وإعدادات فقد الإشارة وتحذير البطارية
- لوحة GPS: حالة التثبيت، عدد الأقمار، الموقع، المسافة والاتجاه إلى المنزل
- حفظ / تحميل الإعدادات من ملف، وسجل حركة MSP

---

## البناء والرفع

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

لتعديل الواجهة حرّر `web/MultiWiiConf-Web.html` ثم شغّل `npm run build-ui` وأعد البناء.

---

## كيف يعمل

- الواجهة كلها ملف HTML واحد (`web/MultiWiiConf-Web.html`)، تُعرض داخل WebView في تطبيق Android وتعمل أيضًا كصفحة ويب عادية.
- ينقل `App.js` البايتات بين الواجهة والجزء الأصلي؛ و`modules/mw-serial` وحدة Kotlin صغيرة للاتصال التسلسلي عبر USB (usb-serial-for-android).
- `esp32/ESP32_MSP_Test` برنامج اختبار يجيب على MSP عبر USB وBluetooth وWiFi في الوقت نفسه.

---

**الترخيص:** [MIT](../../LICENSE) · **إخلاء المسؤولية:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [→ Aladdin Drone](../../languages/README.ar.md)


</div>
