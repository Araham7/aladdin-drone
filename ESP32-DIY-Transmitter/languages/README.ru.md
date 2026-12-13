🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · **🇷🇺 Русский** · [🇸🇦 العربية](README.ar.md)

---

# ESP32 DIY Transmitter

**8-канальный пульт 2,4 ГГц для полётного контроллера Aladdin: ESP32 + nRF24L01 PA+LNA + 2 стика + OLED.**

![Remote](../images/remote-and-drone.svg)

> 📘 Полное техническое руководство (Hinglish, ~820 строк): [README.hinglish.md](README.hinglish.md). Эта страница — краткий обзор.

---

## Возможности

- 8 каналов: Roll, Pitch, Yaw, Throttle, ARM, MODE, BTN1, BTN2 (порядок MultiWii, 1000–2000)
- nRF24: 250 кбит/с, канал 110, CRC-16, 50 пакетов в секунду
- Напряжение батареи дрона и статус арминга / failsafe приходят обратно как телеметрия
- Калибровка стиков (мин / центр / макс) сохраняется во флеш-памяти
- Защита при включении: радио выключено, пока ARM включён или газ не внизу
- Сигналы при потере связи и разряде батареи пульта
- Качество связи в % на OLED, который работает на отдельном ядре

---

## Компоненты

| Компонент | Кол-во |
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

## Распиновка

| Функция | Пин ESP32 |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

Стики и батарея подключены к пинам ADC1 (ADC2 не работает вместе с WiFi). Загрузочные пины 0, 2, 12, 15 и пины флеш-памяти 6–11 оставлены свободными.

---

## Настройка ПО

1. Arduino IDE 2.x и **esp32 by Espressif Systems** (3.x) в Boards Manager
2. Библиотеки: **RF24** (TMRh20) и **U8g2** (olikraus)
3. Board **ESP32 Dev Module** → откройте `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` → Upload. `config.h` и `protocol.h` должны лежать в той же папке.

---

## Тесты

| Тест | Что проверяет |
|---|---|
| `T01` | АЦП стиков: все 4 оси плавно двигаются от края до края |
| `T02` | Переключатели и кнопки: меняется состояние ARM, MODE и BTN1/BTN2 |
| `T03` | Проверка nRF24 + сканер каналов 2,4 ГГц |
| `T04` | OLED по I2C |
| `T05` | Напряжение батареи пульта |
| `receiver/ESP32_Receiver_Test` | Второй ESP32 в роли приёмника: показывает все 8 каналов и отправляет телеметрию обратно |

Запускайте их в этом порядке до основной прошивки.

---

## Безопасность

- Во время проверки пульта снимите пропеллеры с дрона.
- При включении переключатель ARM должен быть в OFF, а газ внизу.
- `protocol.h` должен быть одинаковым в пульте и в полётном контроллере.

---

**Лицензия:** [MIT](../../LICENSE) · **Отказ от ответственности:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ru.md)
