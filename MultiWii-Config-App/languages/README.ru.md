🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · **🇷🇺 Русский** · [🇸🇦 العربية](README.ar.md)

---

# MultiWii Config App

**Настройка и калибровка полётного контроллера MultiWii/MSP (например, Aladdin FC) с телефона Android или в браузере.**

> 📘 Полное техническое руководство (Hinglish, ~140 строк): [README.hinglish.md](README.hinglish.md). Эта страница — краткий обзор.

---

## 🚁 Попробуйте приложение настройки в браузере

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="Скриншот веб-интерфейса MultiWiiConf"></a>

*Нажмите на скриншот, чтобы открыть приложение.*

- Кнопка **Demo**: всё приложение работает с имитацией полётного контроллера, железо не нужно.
- Chrome / Edge на компьютере: можно подключить настоящий FC по USB-кабелю (Web Serial).
- Офлайн: откройте файл `MultiWii-Config-App/web/MultiWiiConf-Web.html` прямо в браузере.

> 💡 GitHub открывает ссылки в той же вкладке. Для новой вкладки: Ctrl/Cmd + клик на компьютере или долгое нажатие → «Открыть в новой вкладке» на телефоне.

---

## Подключение

| Подключение | Подробности |
|---|---|
| **Bluetooth** | Классический Bluetooth SPP: ESP32 (`BluetoothSerial`), HC-05, HC-06; только сопряжённые устройства |
| **USB (OTG)** | OTG-кабель: платы ESP32 (CP2102 / CH340), встроенный USB ESP32-S3, Arduino Uno / Nano / Mega |
| **WiFi** | TCP-сокет, по умолчанию `192.168.4.1:23` |
| **Demo** | Встроенная имитация полётного контроллера, железо не нужно |

---

## Возможности

- Статус в реальном времени, авиагоризонт, компас, моторы и каналы RC
- Графики датчиков (акселерометр, гироскоп, магнитометр, высота, курс)
- Чтение / запись PID, RC rate и expo, режимов AUX-переключателей
- Калибровка акселерометра и магнитометра
- Тест моторов (без пропеллеров!), настройки failsafe и предупреждений о батарее
- Панель GPS: фикс, спутники, координаты, расстояние и направление домой
- Сохранение / загрузка настроек в файл, журнал обмена MSP

---

## Сборка и загрузка

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

Чтобы изменить интерфейс, отредактируйте `web/MultiWiiConf-Web.html`, затем выполните `npm run build-ui` и пересоберите приложение.

---

## Как это работает

- Весь интерфейс — один HTML-файл (`web/MultiWiiConf-Web.html`): в Android-приложении он показывается внутри WebView и также работает как обычная веб-страница.
- `App.js` передаёт байты между интерфейсом и нативной частью; `modules/mw-serial` — небольшой модуль на Kotlin для USB-serial (usb-serial-for-android).
- `esp32/ESP32_MSP_Test` — тестовая прошивка, которая отвечает на MSP одновременно по USB, Bluetooth и WiFi.

---

**Лицензия:** [MIT](../../LICENSE) · **Отказ от ответственности:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ru.md)
