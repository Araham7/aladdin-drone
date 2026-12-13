🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · **🇮🇳 हिन्दी** · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# MultiWii Config App

**Android फ़ोन या ब्राउज़र से MultiWii/MSP फ़्लाइट कंट्रोलर (जैसे Aladdin FC) को कॉन्फ़िगर और कैलिब्रेट करें।**

> 📘 पूरी तकनीकी गाइड (Hinglish, ~140 लाइन): [README.hinglish.md](README.hinglish.md)। यह पेज एक छोटा परिचय है।

---

## 🚁 कॉन्फ़िग ऐप ब्राउज़र में चलाकर देखें

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf वेब UI स्क्रीनशॉट"></a>

*ऐप खोलने के लिए स्क्रीनशॉट पर क्लिक करें।*

- **Demo** बटन: बिना हार्डवेयर के, नकली फ्लाइट कंट्रोलर के साथ पूरा ऐप चलाएँ।
- डेस्कटॉप Chrome / Edge पर USB केबल से असली FC जोड़ सकते हैं (Web Serial)।
- ऑफ़लाइन: `MultiWii-Config-App/web/MultiWiiConf-Web.html` फ़ाइल सीधे ब्राउज़र में खोलें।

> 💡 GitHub लिंक को उसी टैब में खोलता है। नए टैब के लिए: डेस्कटॉप पर Ctrl/Cmd + क्लिक, फ़ोन पर देर तक दबाएँ → "Open in new tab"।

---

## कनेक्शन

| कनेक्शन | विवरण |
|---|---|
| **Bluetooth** | क्लासिक Bluetooth SPP: ESP32 (`BluetoothSerial`), HC-05, HC-06; सिर्फ़ पेयर किए गए डिवाइस |
| **USB (OTG)** | OTG केबल: ESP32 dev बोर्ड (CP2102 / CH340), ESP32-S3 native USB, Arduino Uno / Nano / Mega |
| **WiFi** | TCP सॉकेट, डिफ़ॉल्ट `192.168.4.1:23` |
| **Demo** | अंदर बना नकली फ़्लाइट कंट्रोलर, हार्डवेयर की ज़रूरत नहीं |

---

## खूबियाँ

- लाइव स्टेटस, एटीट्यूड होराइज़न, कम्पास, मोटर और RC चैनल
- सेंसर ग्राफ़ (acc, gyro, mag, ऊँचाई, heading)
- PID, RC rate और expo, AUX स्विच मोड पढ़ें / लिखें
- एक्सेलेरोमीटर और मैग्नेटोमीटर कैलिब्रेशन
- मोटर टेस्ट (प्रोपेलर उतारकर!), फ़ेलसेफ़ और बैटरी चेतावनी सेटिंग
- GPS पैनल: फ़िक्स, सैटेलाइट, पोज़िशन, घर की दूरी और दिशा
- सेटिंग फ़ाइल में सेव / लोड, MSP ट्रैफ़िक लॉग

---

## बिल्ड और अपलोड

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

UI बदलना हो तो `web/MultiWiiConf-Web.html` एडिट करें, फिर `npm run build-ui` चलाकर दोबारा बिल्ड करें।

---

## यह कैसे काम करता है

- पूरा UI एक HTML फ़ाइल है (`web/MultiWiiConf-Web.html`), जो Android ऐप में WebView के अंदर दिखती है और आम वेब पेज की तरह भी चलती है।
- `App.js` UI और native हिस्से के बीच बाइट भेजता है; `modules/mw-serial` USB सीरियल के लिए छोटा Kotlin मॉड्यूल है (usb-serial-for-android)।
- `esp32/ESP32_MSP_Test` एक टेस्ट फ़र्मवेयर है जो USB, Bluetooth और WiFi पर एक साथ MSP का जवाब देता है।

---

**लाइसेंस:** [MIT](../../LICENSE) · **अस्वीकरण:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.hi.md)
