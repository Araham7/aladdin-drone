🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · **🇮🇳 தமிழ்** · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# MultiWii Config App

**Android போன் அல்லது பிரவுசரிலிருந்து MultiWii/MSP ஃப்ளைட் கன்ட்ரோலரை (Aladdin FC போன்றது) கான்ஃபிகர் மற்றும் கேலிப்ரேட் செய்யுங்கள்.**

> 📘 முழு தொழில்நுட்ப வழிகாட்டி (Hinglish, ~140 வரிகள்): [README.hinglish.md](README.hinglish.md). இந்தப் பக்கம் ஒரு சுருக்கமான அறிமுகம்.

---

## 🚁 கான்ஃபிக் ஆப்பை பிரவுசரில் முயற்சி செய்யுங்கள்

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf வெப் UI ஸ்கிரீன்ஷாட்"></a>

*ஆப்பைத் திறக்க ஸ்கிரீன்ஷாட்டைக் கிளிக் செய்யுங்கள்.*

- **Demo** பட்டன்: ஹார்ட்வேர் இல்லாமல், போலி ஃப்ளைட் கன்ட்ரோலருடன் முழு ஆப்பையும் இயக்கலாம்.
- டெஸ்க்டாப் Chrome / Edge-இல் USB கேபிள் மூலம் உண்மையான FC-ஐ இணைக்கலாம் (Web Serial).
- ஆஃப்லைன்: `MultiWii-Config-App/web/MultiWiiConf-Web.html` கோப்பை நேரடியாக பிரவுசரில் திறக்கவும்.

> 💡 GitHub இணைப்புகளை அதே டேபில் திறக்கும். புதிய டேபுக்கு: டெஸ்க்டாப்பில் Ctrl/Cmd + கிளிக், போனில் நீண்ட நேரம் அழுத்தவும் → "Open in new tab".

---

## இணைப்புகள்

| இணைப்பு | விவரம் |
|---|---|
| **Bluetooth** | கிளாசிக் Bluetooth SPP: ESP32 (`BluetoothSerial`), HC-05, HC-06; பெயர் செய்யப்பட்ட சாதனங்கள் மட்டும் |
| **USB (OTG)** | OTG கேபிள்: ESP32 dev போர்டுகள் (CP2102 / CH340), ESP32-S3 native USB, Arduino Uno / Nano / Mega |
| **WiFi** | TCP சாக்கெட், இயல்புநிலை `192.168.4.1:23` |
| **Demo** | ஆப்பிற்குள் உள்ள போலி ஃப்ளைட் கன்ட்ரோலர், ஹார்ட்வேர் தேவையில்லை |

---

## அம்சங்கள்

- நேரடி நிலை, ஆட்டிட்யூட் ஹாரிசான், திசைகாட்டி, மோட்டார்கள் மற்றும் RC சேனல்கள்
- சென்சார் வரைபடம் (acc, gyro, mag, உயரம், heading)
- PID, RC rate மற்றும் expo, AUX சுவிட்ச் மோடுகளைப் படித்தல் / எழுதுதல்
- ஆக்சிலரோமீட்டர் மற்றும் மேக்னடோமீட்டர் கேலிப்ரேஷன்
- மோட்டார் டெஸ்ட் (ப்ரொப்பல்லர் இல்லாமல்!), ஃபெயில்சேஃப் மற்றும் பேட்டரி எச்சரிக்கை அமைப்புகள்
- GPS பேனல்: ஃபிக்ஸ், செயற்கைக்கோள்கள், இருப்பிடம், வீட்டிற்கான தூரம் மற்றும் திசை
- அமைப்புகளை கோப்பில் சேமித்தல் / ஏற்றுதல், MSP டிராஃபிக் பதிவு

---

## பில்டு மற்றும் அப்லோட்

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

UI-ஐ மாற்ற `web/MultiWiiConf-Web.html`-ஐ எடிட் செய்து, `npm run build-ui` இயக்கி மீண்டும் பில்டு செய்யவும்.

---

## இது எப்படி வேலை செய்கிறது

- முழு UI-யும் ஒரு HTML கோப்பு (`web/MultiWiiConf-Web.html`); Android ஆப்பில் WebView-க்குள் காட்டப்படும், சாதாரண வெப் பக்கமாகவும் இயங்கும்.
- `App.js` UI மற்றும் native பகுதிக்கு இடையே பைட்டுகளை அனுப்புகிறது; `modules/mw-serial` USB சீரியலுக்கான சிறிய Kotlin மாட்யூல் (usb-serial-for-android).
- `esp32/ESP32_MSP_Test` என்பது USB, Bluetooth மற்றும் WiFi வழியாக ஒரே நேரத்தில் MSP-க்கு பதிலளிக்கும் டெஸ்ட் ஃபர்ம்வேர்.

---

**உரிமம்:** [MIT](../../LICENSE) · **பொறுப்புத் துறப்பு:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ta.md)
