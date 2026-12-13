🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · **🇷🇺 Русский** · [🇸🇦 العربية](README.ar.md)

---

# ESP32 Flight Controller

**Мозг дрона на ESP32-WROOM-32: читает датчики, держит дрон ровно, микширует 4 мотора и общается с пультом и приложением настройки.**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 Полное техническое руководство (Hinglish, ~1200 строк): [README.md](../README.md). Эта страница — краткий обзор.

---

## Возможности

- Полётный цикл 500 Гц на FreeRTOS (core 1), связь на core 0
- IMU: ICM-20948 по SPI (по умолчанию) или MPU6050 по I2C; комплементарный фильтр
- Каскадный PID (угол → угловая скорость), режимы ACRO / ANGLE / HORIZON, микшер QUAD-X
- Выход на ESC: PWM (SimonK) или DShot600 (BLHeli_S)
- Проверки перед армингом, обнаружение крушения, failsafe (дизарм / посадка / возврат домой)
- MSP v1 через USB, Bluetooth и WiFi; работает с MultiWii Config App
- Удержание высоты по барометру, удержание позиции и возврат по GPS (экспериментально)
- Настройка PID кнопками пульта; настройки хранятся в NVS

---

## Железо

| Компонент | Выбор |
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

## Распиновка

| Функция | Пин ESP32 |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

На схеме подключения пока изображён MPU6050; верна таблица пинов выше.

---

## Сборка и загрузка

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · библиотека: **RF24**
2. Откройте `firmware/ESP32_FlightController/ESP32_FlightController.ino` → Upload (или PlatformIO: откройте папку → Build → Upload)
3. Пины, IMU, протокол ESC и Bluetooth/WiFi меняются в `src/config.h`

Хотите **MPU6050** вместо ICM-20948? Подключение и изменения в коде: [руководство по MPU6050](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (всего одна строка в `config.h`).

---

## После первой загрузки

1. 1 сигнал (при самом первом запуске 3 длинных = настройки по умолчанию) → не двигайте дрон → 2 сигнала = гироскоп в порядке
2. Поставьте дрон ровно и выполните **Calibrate ACC** в приложении. Без этого арминг невозможен.
3. Арминг: газ внизу, дрон ровно, связь с пультом есть → переключатель ARM в ON → длинный сигнал

---

## Тесты

- Тестовые скетчи в `firmware/ESP32_FlightController/tests/`: запускайте **T01b → T12** по порядку, **без пропеллеров**.
- 110 модульных тестов запускаются на ПК без ESP32:

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## Безопасность

- При работе на столе, тесте моторов и калибровке ESC **всегда снимайте пропеллеры**.
- Перед каждым полётом проверяйте failsafe: армите на земле → выключите пульт → моторы должны остановиться.
- Аккуратно заряжайте и храните LiPo-аккумуляторы.
- Соблюдайте законы о дронах вашей страны (Индия: Drone Rules 2021, Digital Sky).

---

**Лицензия:** [MIT](../../LICENSE) · **Отказ от ответственности:** [DISCLAIMER.md](../DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ru.md)
