🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · **🇮🇳 മലയാളം** · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# MultiWii Config App

**Android ഫോണിൽ നിന്നോ ബ്രൗസറിൽ നിന്നോ MultiWii/MSP ഫ്ലൈറ്റ് കൺട്രോളർ (Aladdin FC പോലെ) കോൺഫിഗർ ചെയ്യുകയും കാലിബ്രേറ്റ് ചെയ്യുകയും ചെയ്യുക.**

> 📘 പൂർണ്ണ സാങ്കേതിക ഗൈഡ് (Hinglish, ~140 വരികൾ): [README.hinglish.md](README.hinglish.md). ഈ പേജ് ഒരു ചെറിയ പരിചയം മാത്രമാണ്.

---

## 🚁 കോൺഫിഗ് ആപ്പ് ബ്രൗസറിൽ പരീക്ഷിക്കൂ

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf വെബ് UI സ്ക്രീൻഷോട്ട്"></a>

*ആപ്പ് തുറക്കാൻ സ്ക്രീൻഷോട്ടിൽ ക്ലിക്ക് ചെയ്യുക.*

- **Demo** ബട്ടൺ: ഹാർഡ്‌വെയർ ഇല്ലാതെ, വ്യാജ ഫ്ലൈറ്റ് കൺട്രോളറുമായി മുഴുവൻ ആപ്പും പ്രവർത്തിപ്പിക്കാം.
- ഡെസ്ക്ടോപ്പ് Chrome / Edge-ൽ USB കേബിൾ വഴി യഥാർത്ഥ FC ബന്ധിപ്പിക്കാം (Web Serial).
- ഓഫ്‌ലൈൻ: `MultiWii-Config-App/web/MultiWiiConf-Web.html` ഫയൽ നേരിട്ട് ബ്രൗസറിൽ തുറക്കുക.

> 💡 GitHub ലിങ്കുകൾ അതേ ടാബിൽ തുറക്കും. പുതിയ ടാബിനായി: ഡെസ്ക്ടോപ്പിൽ Ctrl/Cmd + ക്ലിക്ക്, ഫോണിൽ നീണ്ട അമർത്തൽ → "Open in new tab".

---

## കണക്ഷനുകൾ

| കണക്ഷൻ | വിശദാംശം |
|---|---|
| **Bluetooth** | ക്ലാസിക് Bluetooth SPP: ESP32 (`BluetoothSerial`), HC-05, HC-06; പെയർ ചെയ്ത ഉപകരണങ്ങൾ മാത്രം |
| **USB (OTG)** | OTG കേബിൾ: ESP32 dev ബോർഡുകൾ (CP2102 / CH340), ESP32-S3 native USB, Arduino Uno / Nano / Mega |
| **WiFi** | TCP സോക്കറ്റ്, സ്ഥിരസ്ഥിതി `192.168.4.1:23` |
| **Demo** | ആപ്പിനുള്ളിലെ വ്യാജ ഫ്ലൈറ്റ് കൺട്രോളർ, ഹാർഡ്‌വെയർ ആവശ്യമില്ല |

---

## സവിശേഷതകൾ

- ലൈവ് സ്റ്റാറ്റസ്, ആറ്റിറ്റ്യൂഡ് ഹൊറൈസൺ, കോമ്പസ്, മോട്ടോറുകൾ, RC ചാനലുകൾ
- സെൻസർ ഗ്രാഫ് (acc, gyro, mag, ഉയരം, heading)
- PID, RC rate, expo, AUX സ്വിച്ച് മോഡുകൾ വായിക്കുക / എഴുതുക
- ആക്സിലറോമീറ്റർ, മാഗ്നെറ്റോമീറ്റർ കാലിബ്രേഷൻ
- മോട്ടോർ ടെസ്റ്റ് (പ്രൊപ്പല്ലർ ഇല്ലാതെ!), ഫെയിൽസേഫ്, ബാറ്ററി മുന്നറിയിപ്പ് സജ്ജീകരണങ്ങൾ
- GPS പാനൽ: ഫിക്സ്, ഉപഗ്രഹങ്ങൾ, സ്ഥാനം, വീട്ടിലേക്കുള്ള ദൂരവും ദിശയും
- സജ്ജീകരണങ്ങൾ ഫയലിൽ സേവ് / ലോഡ്, MSP ട്രാഫിക് ലോഗ്

---

## ബിൽഡും അപ്‌ലോഡും

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

UI മാറ്റാൻ `web/MultiWiiConf-Web.html` എഡിറ്റ് ചെയ്ത്, `npm run build-ui` പ്രവർത്തിപ്പിച്ച് വീണ്ടും ബിൽഡ് ചെയ്യുക.

---

## ഇത് എങ്ങനെ പ്രവർത്തിക്കുന്നു

- മുഴുവൻ UI-യും ഒരു HTML ഫയലാണ് (`web/MultiWiiConf-Web.html`); Android ആപ്പിൽ WebView-നുള്ളിൽ കാണിക്കുന്നു, സാധാരണ വെബ് പേജായും പ്രവർത്തിക്കും.
- `App.js` UI-ക്കും native ഭാഗത്തിനും ഇടയിൽ ബൈറ്റുകൾ കൈമാറുന്നു; `modules/mw-serial` USB സീരിയലിനുള്ള ചെറിയ Kotlin മൊഡ്യൂൾ (usb-serial-for-android).
- `esp32/ESP32_MSP_Test` USB, Bluetooth, WiFi വഴി ഒരേസമയം MSP-ക്ക് മറുപടി നൽകുന്ന ടെസ്റ്റ് ഫേംവെയറാണ്.

---

**ലൈസൻസ്:** [MIT](../../LICENSE) · **നിരാകരണം:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ml.md)
