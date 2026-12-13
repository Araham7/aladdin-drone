🌐 **🇬🇧 English** · [🇮🇳 Hinglish](languages/README.hinglish.md) · [🇮🇳 বাংলা](languages/README.bn.md) · [🇮🇳 हिन्दी](languages/README.hi.md) · [🇮🇳 தமிழ்](languages/README.ta.md) · [🇮🇳 മലയാളം](languages/README.ml.md) · [🇨🇳 中文](languages/README.zh.md) · [🇯🇵 日本語](languages/README.ja.md) · [🇷🇺 Русский](languages/README.ru.md) · [🇸🇦 العربية](languages/README.ar.md)

---

# ESP32 Flight Controller

**The drone's brain on an ESP32-WROOM-32: reads the sensors, keeps the drone level, mixes the 4 motors, talks to the remote and the config app.**

![QUAD-X](images/quadx-motor-layout.svg)

> 📘 Full technical guide (Hinglish, ~1200 lines): [README.hinglish.md](languages/README.hinglish.md). This page is a short overview.

---

## Features

- 500 Hz flight loop on FreeRTOS (core 1), comms on core 0
- IMU: ICM-20948 over SPI (default) or MPU6050 over I2C; complementary filter
- Cascaded PID (angle → rate), ACRO / ANGLE / HORIZON modes, QUAD-X mixer
- ESC output: PWM (SimonK) or DShot600 (BLHeli_S)
- Arming checks, crash detection, failsafe (disarm / land / return-to-home)
- MSP v1 over USB, Bluetooth and WiFi; works with the MultiWii Config App
- Baro altitude hold, GPS position hold and RTH (experimental)
- PID tuning from the remote buttons; settings saved in NVS

---

## Hardware

| Part | Choice |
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

## Pin map

| Function | ESP32 pin |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](images/fc-wiring-diagram.svg)

---

## Build & upload

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · Library: **RF24**
2. Open `firmware/ESP32_FlightController/ESP32_FlightController.ino` → Upload (or PlatformIO: open the folder → Build → Upload)
3. Change pins, IMU, ESC protocol and Bluetooth/WiFi in `src/config.h`

Using an **MPU6050** instead of the ICM-20948? Wiring + code change: [MPU6050 guide](firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (one line in `config.h`).

---

## After the first upload

1. 1 beep (or 3 long beeps on the very first boot = defaults) → don't move the drone → 2 beeps = gyro OK
2. Put the drone level and run **Calibrate ACC** from the app. It will not arm without this.
3. Arm: ARM switch ON with throttle low, drone level and remote link OK → long beep

---

## Tests

- Hardware test sketches in `firmware/ESP32_FlightController/tests/`: run **T01b → T12** in order, **propellers off**.
- 110 host unit tests run on a PC without an ESP32:

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## Safety

- **Always remove the propellers** for bench work, motor tests and ESC calibration.
- Check failsafe before every flight: arm on the ground → switch the remote off → motors must stop.
- Charge and store LiPo batteries carefully.
- Follow your country's drone laws (India: Drone Rules 2021, Digital Sky).

---

**License:** [MIT](../LICENSE) · **Disclaimer:** [DISCLAIMER.md](DISCLAIMER.md) · [← Aladdin Drone](../README.md)
