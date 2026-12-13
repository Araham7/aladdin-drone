🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · **🇮🇳 বাংলা** · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# MultiWii Config App

**Android ফোন বা ব্রাউজার থেকে MultiWii/MSP ফ্লাইট কন্ট্রোলার (যেমন Aladdin FC) কনফিগার ও ক্যালিব্রেট করুন।**

> 📘 সম্পূর্ণ টেকনিক্যাল গাইড (Hinglish, ~140 লাইন): [README.hinglish.md](README.hinglish.md)। এই পাতাটি একটি সংক্ষিপ্ত পরিচিতি।

---

## 🚁 কনফিগ অ্যাপ ব্রাউজারে চালিয়ে দেখুন

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf ওয়েব UI স্ক্রিনশট"></a>

*অ্যাপ খুলতে স্ক্রিনশটে ক্লিক করুন।*

- **Demo** বোতাম: কোনো হার্ডওয়্যার ছাড়াই নকল ফ্লাইট কন্ট্রোলার দিয়ে পুরো অ্যাপ চালান।
- ডেস্কটপ Chrome / Edge-এ USB কেবল দিয়ে আসল FC যুক্ত করা যায় (Web Serial)।
- অফলাইন: `MultiWii-Config-App/web/MultiWiiConf-Web.html` ফাইলটি সরাসরি ব্রাউজারে খুলুন।

> 💡 GitHub লিংক একই ট্যাবে খোলে। নতুন ট্যাবের জন্য: ডেস্কটপে Ctrl/Cmd + ক্লিক, ফোনে লম্বা চাপ দিন → "Open in new tab"।

---

## সংযোগ

| সংযোগ | বিবরণ |
|---|---|
| **Bluetooth** | ক্লাসিক Bluetooth SPP: ESP32 (`BluetoothSerial`), HC-05, HC-06; শুধু পেয়ার করা ডিভাইস |
| **USB (OTG)** | OTG কেবল: ESP32 dev বোর্ড (CP2102 / CH340), ESP32-S3 native USB, Arduino Uno / Nano / Mega |
| **WiFi** | TCP সকেট, ডিফল্ট `192.168.4.1:23` |
| **Demo** | অ্যাপের ভেতরে নকল ফ্লাইট কন্ট্রোলার, হার্ডওয়্যার লাগবে না |

---

## বৈশিষ্ট্য

- লাইভ স্ট্যাটাস, অ্যাটিটিউড হরাইজন, কম্পাস, মোটর ও RC চ্যানেল
- সেন্সর গ্রাফ (acc, gyro, mag, উচ্চতা, heading)
- PID, RC rate ও expo, AUX সুইচ মোড পড়া / লেখা
- অ্যাক্সিলেরোমিটার ও ম্যাগনেটোমিটার ক্যালিব্রেশন
- মোটর টেস্ট (প্রপেলার খুলে!), ফেইলসেফ ও ব্যাটারি সতর্কতা সেটিং
- GPS প্যানেল: ফিক্স, স্যাটেলাইট, অবস্থান, বাড়ির দূরত্ব ও দিক
- সেটিং ফাইলে সেভ / লোড, MSP ট্রাফিক লগ

---

## বিল্ড ও আপলোড

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

UI বদলাতে `web/MultiWiiConf-Web.html` এডিট করুন, তারপর `npm run build-ui` চালিয়ে আবার বিল্ড করুন।

---

## এটা কীভাবে কাজ করে

- পুরো UI একটি HTML ফাইল (`web/MultiWiiConf-Web.html`), যা Android অ্যাপে WebView-এর ভেতরে দেখায় এবং সাধারণ ওয়েব পেজ হিসেবেও চলে।
- `App.js` UI আর native অংশের মধ্যে বাইট আদান-প্রদান করে; `modules/mw-serial` USB সিরিয়ালের জন্য ছোট একটি Kotlin মডিউল (usb-serial-for-android)।
- `esp32/ESP32_MSP_Test` একটি টেস্ট ফার্মওয়্যার, যা USB, Bluetooth ও WiFi-তে একসঙ্গে MSP-এর উত্তর দেয়।

---

**লাইসেন্স:** [MIT](../../LICENSE) · **দায়মুক্তি:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.bn.md)
