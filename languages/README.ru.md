🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · **🇷🇺 Русский** · [🇸🇦 العربية](README.ar.md)

---

# Aladdin Drone

**Полная DIY-экосистема квадрокоптера на ESP32: прошивка полётного контроллера, собственный пульт 2,4 ГГц и приложение для настройки дрона с телефона или в браузере.**

Вдохновлено MultiWii, но код написан с нуля. Проект создан для обучения и в помощь DIY-энтузиастам.

> **Лицензия:** [MIT](../LICENSE) · **Используйте на свой риск:** сначала прочитайте [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) · **Статус:** на реальном железе ещё не летал

---

## 🚁 Попробуйте приложение настройки в браузере

Интерфейс настройки дрона работает прямо в браузере, ничего устанавливать не нужно:

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="Скриншот веб-интерфейса MultiWiiConf"></a>

*Нажмите на скриншот, чтобы открыть приложение.*

- Кнопка **Demo**: всё приложение работает с имитацией полётного контроллера, железо не нужно.
- Chrome / Edge на компьютере: можно подключить настоящий FC по USB-кабелю (Web Serial).
- Офлайн: откройте файл `MultiWii-Config-App/web/MultiWiiConf-Web.html` прямо в браузере.

> 💡 GitHub открывает ссылки в той же вкладке. Для новой вкладки: Ctrl/Cmd + клик на компьютере или долгое нажатие → «Открыть в новой вкладке» на телефоне.

---

## 1. Что в репозитории

| Папка | Что это | Технологии | Документация |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | Мозг дрона: IMU, PID, микшер QUAD-X, арминг, failsafe, MSP, GPS (удержание позиции / возврат домой) | C++ · Arduino / PlatformIO · FreeRTOS | [Руководство](../ESP32-Flight-Controller/languages/README.ru.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | Собственный 8-канальный пульт: 2 стика, переключатели, OLED, телеметрия батареи дрона | C++ · Arduino · nRF24 | [Руководство](../ESP32-DIY-Transmitter/languages/README.ru.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | Приложение в стиле MultiWiiConf: калибровка, PID, режимы, положение в реальном времени (Android + браузер) | React Native + Expo · Kotlin · HTML/JS | [Руководство](../MultiWii-Config-App/languages/README.ru.md) |

---

## 2. Как всё связано

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **Пульт → дрон:** 19-байтовый пакет (8 каналов + номер + CRC), описанный в `protocol.h`. Этот файл должен быть **полностью одинаковым** в пульте и в FC.
- **Дрон ↔ приложение:** протокол MSP v1 из MultiWii (`$M<` / `$M>`) и собственные команды (50–99): калибровка ESC, статистика связи, настройки failsafe, причина запрета арминга.
- **WiFi:** FC создаёт свою точку доступа `ESP32_FC`; в приложении укажите `192.168.4.1:23`.

---

## 3. Железо (кратко)

| Компонент | Дрон (FC) | Пульт |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

Полный список компонентов, распиновка и схема подключения: [Flight Controller](../ESP32-Flight-Controller/languages/README.ru.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.ru.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. Быстрый старт

### Flight Controller

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · библиотека: **RF24** (TMRh20)
2. Откройте `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` → Upload (или откройте папку в PlatformIO → Build → Upload)
3. Все настройки в `src/config.h` (пины, IMU, протокол ESC, включение Bluetooth/WiFi)

Хотите **MPU6050** вместо ICM-20948? Подключение и изменения в коде: [руководство по MPU6050](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (всего одна строка в `config.h`).

### Transmitter

1. Загрузите `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` (библиотеки: RF24, U8g2)
2. Сначала по очереди запустите `tests/T01…T05` (стики, переключатели, nRF24, OLED, батарея)

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

Версия для браузера: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### Модульные тесты на ПК (без ESP32)

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. Структура папок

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

## 6. Версии

У каждой части своя версия ([семантическое версионирование](https://semver.org/)):

| Часть | Версия | Где указана |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

История изменений: [CHANGELOG.md](../CHANGELOG.md)

---

## 7. Тестирование и статус

| Проверка | Результат |
|---|---|
| Модульные тесты на ПК (микшер, PID, IMU, арминг, failsafe, MSP, GPS, возврат домой, удержание высоты…) | ✅ 110 / 110 |
| Физическая симуляция в замкнутом контуре (режим ANGLE из крена 20° / тангажа −15°) | ✅ |
| Компилятор ESP32 (core 2.0.17 + 3.3.0), сборка с MPU6050 | ✅ 0 warnings |
| Драйвер ICM-20948 по SPI на настоящем компиляторе ESP32: ещё не проверен | ⚠️ |
| **Полёт на реальном железе: ещё не было** | ❌ |

Порядок проверки железа: `tests/T01b → T12` для FC, **со снятыми пропеллерами**, по одному узлу.

---

## 8. Безопасность

- При работе на столе, тесте моторов и калибровке ESC **всегда снимайте пропеллеры**.
- Перед каждым полётом проверяйте failsafe: армите на земле → выключите пульт → моторы должны остановиться.
- Аккуратно заряжайте и храните LiPo-аккумуляторы.
- Соблюдайте законы о дронах вашей страны (Индия: Drone Rules 2021, Digital Sky).

Полный текст: [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. Лицензия и благодарности

- **Лицензия:** [MIT](../LICENSE) © 2026 Araham Abeddin
- **Благодарности:** вдохновлено [MultiWii](http://www.multiwii.com/) (Alexandre Dubus и участники): полётные режимы, формат протокола MSP и идея конфигуратора. Код написан заново; MultiWii и его авторы не связаны с этим проектом.
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
