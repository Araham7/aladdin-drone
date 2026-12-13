🌐 **🇬🇧 English** · [🇮🇳 Hinglish](languages/README.hinglish.md) · [🇮🇳 বাংলা](languages/README.bn.md) · [🇮🇳 हिन्दी](languages/README.hi.md) · [🇮🇳 தமிழ்](languages/README.ta.md) · [🇮🇳 മലയാളം](languages/README.ml.md) · [🇨🇳 中文](languages/README.zh.md) · [🇯🇵 日本語](languages/README.ja.md) · [🇷🇺 Русский](languages/README.ru.md) · [🇸🇦 العربية](languages/README.ar.md)

---

# ESP32 DIY Transmitter

**An 8-channel 2.4 GHz remote for the Aladdin flight controller: ESP32 + nRF24L01 PA+LNA + 2 gimbals + OLED.**

![Remote](images/remote-and-drone.svg)

> 📘 Full technical guide (Hinglish, ~820 lines): [README.hinglish.md](languages/README.hinglish.md). This page is a short overview.

---

## Features

- 8 channels: Roll, Pitch, Yaw, Throttle, ARM, MODE, BTN1, BTN2 (MultiWii order, 1000–2000)
- nRF24 at 250 kbps, channel 110, CRC-16, 50 packets per second
- Drone battery and armed / failsafe status come back as telemetry
- Stick calibration (min / center / max) saved in flash
- Startup safety: radio stays off while ARM is on or throttle is up
- Alarms for lost link and low transmitter battery
- Link quality % on the OLED, which runs on its own core

---

## Components

| Part | Qty |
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

## Pin map

| Function | ESP32 pin |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](images/wiring-diagram.svg)

Sticks and battery use ADC1 pins (ADC2 does not work with WiFi). Boot pins 0, 2, 12, 15 and flash pins 6–11 are left free.

---

## Software setup

1. Arduino IDE 2.x + **esp32 by Espressif Systems** (3.x) in Boards Manager
2. Libraries: **RF24** (TMRh20) and **U8g2** (olikraus)
3. Board **ESP32 Dev Module** → open `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` → Upload. Keep `config.h` and `protocol.h` in the same folder.

---

## Tests

| Test | What it checks |
|---|---|
| `T01` | Gimbal ADC: all 4 stick axes move smoothly from end to end |
| `T02` | Switches and buttons: ARM, MODE and BTN1/BTN2 change state |
| `T03` | nRF24 check + 2.4 GHz channel scanner |
| `T04` | OLED over I2C |
| `T05` | Transmitter battery voltage reading |
| `receiver/ESP32_Receiver_Test` | Second ESP32 as a receiver: shows all 8 channels and sends telemetry back |

Run them in this order before the main firmware.

---

## Safety

- Keep propellers off the drone while testing the remote.
- The ARM switch must be OFF and throttle down when you power on.
- `protocol.h` must be identical in the transmitter and the flight controller.

---

**License:** [MIT](../LICENSE) · **Disclaimer:** [DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../README.md)
