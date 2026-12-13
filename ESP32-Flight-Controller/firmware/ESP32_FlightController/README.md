# ESP32 Flight Controller — Firmware v1.1.0

ESP32 ke liye apna naya flight controller firmware, **MultiWii se inspired**. FreeRTOS, nRF24 remote, MultiWiiConf-style app (USB / Bluetooth / WiFi, MSP), optional baro + GPS.
Poora design: `../README.md` (ESP32-FlightController-Design).

> **Status:** v1.0 code asli ESP32 compiler (core 3.3.0 aur 2.0.17) par compile hua tha aur 110 host unit tests pass karta hai.
> **v1.1 (ICM-20948 SPI driver) abhi asli ESP32 compiler par compile nahi hua.** Driver ka init/read logic sirf PC par check hua hai. Pehle `T01b` chalao.
> **Asli hardware par abhi test nahi hua.** Pehli baar hamesha propeller utaar ke, testing guide (T01b → T09) ke order me chalao.

## Quick start (Arduino IDE 2.x)

1. Boards Manager: **esp32 by Espressif Systems** (3.x ya 2.0.x).
2. Library Manager: **RF24** by TMRh20.
3. `ESP32_FlightController.ino` kholo (saara code `src/` me hai, IDE khud compile karta hai).
4. Tools:
   - Board: **ESP32 Dev Module**
   - Partition Scheme: **Huge APP (3MB No OTA/1MB SPIFFS)** ← zaroori (firmware ~1.7 MB hai, BT + WiFi ki wajah se)
5. `src/config.h` me apna hardware set karo (pins, IMU, ESC, sensors).
6. Upload. Serial Monitor ki zarurat nahi (USB par app ka MSP chalta hai). Text debug chahiye to `FC_DEBUG 1`.

## Quick start (PlatformIO / VS Code)

`platformio.ini` ready hai (partition + RF24). Folder kholo → **Build** → **Upload**.

## IMU (default: ICM-20948, SPI)

| ICM-20948 (SparkFun 9DoF Qwiic) | ESP32 |
|---|---|
| SCLK | GPIO14 |
| MOSI (SDI) | GPIO15 |
| MISO (SDO) | GPIO34 |
| CS | GPIO27 |
| VIN / GND | 3.3 V / GND |

- Alag **HSPI** bus, nRF24 wale VSPI (18/19/23) se koi takraav nahi.
- Sirf **accel + gyro**. ICM-20948 ka apna magnetometer (AK09916) **band** hai. Compass GPS module (Holybro M8N, IST8310) se aata hai, jo mast par motors se door rehta hai.
- Board ke **"A G"** wale X arrow drone ke FRONT ki taraf, chip upar (`IMU_ALIGN = ALIGN_CW0`). "M" wale arrows ignore karo.
- MPU6050 (I2C) par wapas jaana ho to `config.h` me `IMU_TYPE` ko `IMU_MPU6050` karo.

## Pehli baar chalane ke baad

| Kya | Kaise |
|---|---|
| Boot | 1 beep (settings mili) ya 3 lambi beep (pehli baar: defaults) |
| Gyro calibration | Power on ke 1.5 s tak drone mat hilao → 2 beep |
| ACC calibration (ek baar) | Drone LEVEL par → app me "Calibrate ACC" (ya stick: THR upar + YAW left + PITCH neeche, 2 s) |
| Arm | ARM switch ON (throttle neeche, drone level, remote link OK) → lambi beep |
| Arm nahi hua (3 chhoti beep) | App me custom MSP 54 / `FC_DEBUG` me `blk` bitmask dekho |
| Disarm | ARM switch OFF |

## Folder

```text
ESP32_FlightController/
├── ESP32_FlightController.ino   <- Arduino IDE entry (khaali, code src/ me)
├── platformio.ini
├── README.md
├── src/
│   ├── main.cpp                 <- setup() -> schedulerStart()
│   ├── config.h                 <- PINS + HARDWARE (sirf ye badlo)
│   ├── version.h
│   ├── shared/protocol.h        <- remote ke saath same packet format
│   ├── core/                    <- scheduler (FreeRTOS tasks), state, timing, types
│   ├── hal/                     <- i2c, spi, uart, pwm (LEDC), rmt (DShot), adc, storage (NVS)
│   ├── drivers/                 <- imu_dev (IMU selector), imu_icm20948, imu_mpu6050, ist8310, qmc5883,
│   │                               hmc5883, bmp280, gps_ublox, nrf24, esc_pwm, esc_dshot, buzzer, led
│   ├── sensors/                 <- gyro, acc, mag, baro, battery, sensor_align
│   ├── rx/                      <- rx (rcCommand), rx_nrf24 (packet + failsafe), rc_commands
│   ├── flight/                  <- flight_loop, imu, pid, mixer, modes, althold, arming, failsafe, tuning
│   ├── nav/                     <- gps, poshold, rth, geo_math
│   ├── comms/                   <- msp, msp_frame, msp_custom, link_usb/bt/wifi, telemetry
│   └── settings/                <- settings (NVS + CRC), defaults (MultiWii jaise PID values)
├── tests/                       <- T01..T12 + T01b (ICM-20948). T08, T09 = README, main firmware se
└── host_tests/                  <- PC par unit tests: ./run.sh
```

License aur disclaimer repo ke root me hain: `../LICENSE` (MIT), `../DISCLAIMER.md`.

## Tasks (FreeRTOS)

| Task | Core | Prio | Rate |
|---|---|---|---|
| flight | 1 | 24 | 500 Hz (`vTaskDelayUntil`, 2 ms) |
| rx (nRF24) | 0 | 20 | 1 kHz poll |
| gps | 0 | 15 | 100 Hz poll (sirf `USE_GPS 1`) |
| msp (app) | 0 | 10 | 500 Hz poll |
| housekeeping | 0 | 5 | 50 Hz (battery, buzzer, LED, NVS save, watchdog) |

## Host tests

```sh
cd host_tests && ./run.sh        # 110 tests: mixer, PID, RC, IMU, closed-loop physics, MSP, GPS, failsafe...
```

## Safety

- Boot par sabse pehle motors = 1000 µs.
- Arm: switch OFF→ON + throttle low + level < 25° + gyro/ACC calibrated + remote OK + battery OK + loop time OK.
- Remote 500 ms lost → zameen par turant disarm, hawa me LAND (hover − 50, 15 s) / RTH (GPS v3).
- IMU 200 ms fail (SPI taar nikla / chip ne jawab nahi diya) → disarm. Crash (> 80°, 1 s) → disarm. Armed me flight loop 200 ms ruka → motors band + restart.
- App ke write commands (PID, calibration, motor test) armed me reject.

## License aur credits

- **License:** MIT (`../LICENSE`). Free to use, modify aur share.
- **Disclaimer:** `../DISCLAIMER.md` padho. Use poori tarah apne risk par.
- **Credits:** Inspired by [MultiWii](http://www.multiwii.com/) (Alexandre Dubus and contributors). Code naya likha gaya hai. MultiWii aur uske authors ka is project se koi sambandh nahi hai.
