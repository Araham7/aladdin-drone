# Getting started

[← Guides](README.md)

## 1. What you need

| Part | Used in Aladdin |
|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin), one for the drone, one for the remote |
| IMU | SparkFun 9DoF ICM-20948 (SPI, accel + gyro only). MPU6050 also supported |
| Radio | 2× nRF24L01+ PA+LNA with adapter boards |
| GPS + compass | Holybro M8N (NEO-M8N + IST8310), optional (v3) |
| Barometer | BMP280, optional (v2) |
| Frame / motors / ESC | F450, 4× 2212 1000KV, 4× 30A ESC (SimonK = PWM, BLHeli_S = PWM + DShot600) |
| Battery | 3S LiPo 2200–3300 mAh |
| Power | 5V 3A buck (or one ESC's BEC), 100k/22k battery divider, capacitors |

Full BOM and pin map: [Flight controller README](../ESP32-Flight-Controller/README.md) · wiring image: [fc-wiring-diagram.svg](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

## 2. Build order

Build one part, test it, then move on. **Every phase must pass its test before the next.**

| Phase | What | Tests |
|---|---|---|
| 1 | ESP32 + IMU (ICM-20948 on SPI) | T01b, T02 |
| 2 | nRF24 receiver + failsafe | T03 |
| 3 | Config app over USB / Bluetooth / WiFi | T06 |
| 4 | ESCs + mixer (**props off**) | T04, T05, T07 |
| 5 | IMU filter + PID on a test rod | T08 |
| 6 | Arming + failsafe | T09 |
| ✈ | **First hover** in ANGLE mode, open field | — |
| 7 | BMP280 + altitude hold | T12 |
| 8 | GPS + compass | T10, T11 |
| 9–10 | Position hold, return-to-home | — |

Details for each test: [Testing](testing.md).

## 3. Upload the firmware

### Flight controller

1. Arduino IDE 2.x → Boards Manager: **esp32 by Espressif** (3.x or 2.0.x). Library Manager: **RF24** (TMRh20).
2. Tools → Board: **ESP32 Dev Module**, Partition Scheme: **Huge APP (3MB No OTA/1MB SPIFFS)**. The firmware is about 1.7 MB because of Bluetooth + WiFi.
3. Open `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino`.
4. Check `src/config.h`: pins, `IMU_TYPE`, `ESC_PROTOCOL`, Bluetooth/WiFi on or off.
5. Upload. PlatformIO also works: open the folder → Build → Upload.

### Transmitter

Upload `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` (libraries: RF24, U8g2). Run its tests T01–T05 first, see the [Transmitter README](../ESP32-DIY-Transmitter/README.md).

### Config app

Use it in the browser: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/), or build the Android app, see the [Config app README](../MultiWii-Config-App/README.md).

## 4. First power-on (props off)

1. Power the flight controller. **1 beep** = settings loaded, **3 long beeps** = first boot, defaults loaded.
2. Don't move the drone for about 2 seconds. **2 beeps** = gyro calibrated.
3. Put the drone on a level surface and run **Calibrate ACC** from the app. The drone will not arm without it.
4. Optional: set `FC_DEBUG 1` in `config.h` to see the IMU name, angles, motors, loop time and arm-block reasons on the Serial Monitor (USB app link is off in that mode; Bluetooth/WiFi still work).

Next: [Testing (T01–T12)](testing.md)
