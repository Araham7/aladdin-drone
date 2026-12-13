<!-- langbar -->
🌐 [🇬🇧 English](languages/README.en.md) · **🇮🇳 Hinglish** · [🇮🇳 বাংলা](languages/README.bn.md) · [🇮🇳 हिन्दी](languages/README.hi.md) · [🇮🇳 தமிழ்](languages/README.ta.md) · [🇮🇳 മലയാളം](languages/README.ml.md) · [🇨🇳 中文](languages/README.zh.md) · [🇯🇵 日本語](languages/README.ja.md) · [🇷🇺 Русский](languages/README.ru.md) · [🇸🇦 العربية](languages/README.ar.md)

# ESP32 Flight Controller — Design Document

**MultiWii se inspired, apna naya code · FreeRTOS · nRF24 remote · MultiWiiConf-style app (USB / Bluetooth / WiFi) · GPS**

Ye document apne khud ke ESP32 flight controller (FC) ka poora naksha hai: hardware, wiring, software architecture, har module ka kaam, maths, safety, calibration, app ke saath connection, GPS navigation aur step-by-step testing. Code isi document ke hisaab se likha gaya hai.

> **License:** MIT ([LICENSE](LICENSE)) · **Use apne risk par:** [DISCLAIMER.md](DISCLAIMER.md) padho · Credits: section 30

![QUAD-X motor layout](images/quadx-motor-layout.svg)

---

## Table of Contents

1. [Goals aur scope](#1-goals-aur-scope)
2. [Hardware (BOM)](#2-hardware-bom)
3. [System overview](#3-system-overview)
4. [Pin map aur wiring](#4-pin-map-aur-wiring)
5. [Power design](#5-power-design)
6. [Motor layout aur mixer](#6-motor-layout-aur-mixer)
7. [Software architecture](#7-software-architecture)
8. [FreeRTOS tasks](#8-freertos-tasks)
9. [Flight loop (har 2 ms)](#9-flight-loop-har-2-ms)
10. [Sensors aur IMU](#10-sensors-aur-imu)
11. [RC input (nRF24 remote)](#11-rc-input-nrf24-remote)
12. [Flight modes](#12-flight-modes)
13. [PID control](#13-pid-control)
14. [Mixer aur motor output](#14-mixer-aur-motor-output)
15. [Arming / disarming](#15-arming--disarming)
16. [Failsafe](#16-failsafe)
17. [Calibration](#17-calibration)
18. [App connection (MSP)](#18-app-connection-msp)
19. [Remote telemetry (nRF24 ACK)](#19-remote-telemetry-nrf24-ack)
20. [Settings aur NVS](#20-settings-aur-nvs)
21. [GPS navigation](#21-gps-navigation)
22. [Safety design](#22-safety-design)
23. [Testing plan (T01–T12)](#23-testing-plan-t01t12)
24. [PID tuning guide](#24-pid-tuning-guide)
25. [Build roadmap](#25-build-roadmap)
26. [Pre-flight checklist](#26-pre-flight-checklist)
27. [Troubleshooting](#27-troubleshooting)
28. [Related project docs](#28-related-project-docs)
29. [Firmware code: build, upload, verification](#29-firmware-code-build-upload-verification)
30. [License, disclaimer aur credits](#30-license-disclaimer-aur-credits)

---

## 1. Goals aur scope

| Version | Kya hoga |
|---|---|
| **v1 (pehli hover)** | IMU, nRF24 remote, ACRO + ANGLE mode, PID, QUAD-X mixer, arming, failsafe (land/disarm), app se calibration + PID tuning |
| **v2** | Barometer: ALT HOLD, HORIZON mode, remote se tuning, remote OLED par drone telemetry |
| **v3** | GPS + compass: POS HOLD, Return To Home (RTH), GPS failsafe |
| **Baad me** | DShot, blackbox logging, waypoints, ICM-42688-P IMU |

**Design ke 5 usool:**

1. **Safety pehle:** motor tabhi ghoomenge jab saari checks pass hon. Shak ho to motor band.
2. **Flight loop sabse upar:** Core 1 par akela, kisi aur kaam se nahi rukega.
3. **MultiWii se idea, apna naya code:** flight modes, MSP format aur configurator ka tareeka MultiWii se inspired; code ESP32 ke liye naye sire se likha gaya.
4. **App compatible:** MSP v1, taaki MultiWiiConf-style app bina badlav ke chale.
5. **Har part ka alag test:** pehle chhota test, phir jodna.

---

## 2. Hardware (BOM)

> **Note:** motor, frame aur battery abhi assumption hain. Asli parts aane par sirf `config.h` aur ye table update hoga, design wahi rahega.

| # | Part | Choice | Kyun |
|---|---|---|---|
| 1 | Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | Dual core, 240 MHz, WiFi + BT |
| 2 | IMU | **SparkFun 9DoF ICM-20948 (Qwiic), SPI par, sirf accel + gyro** · Backup: MPU6050 (I2C) · Upgrade: ICM-42688-P | SPI = noise aur bus-hang se bachav; ICM ka apna mag band |
| 3 | Radio | nRF24L01+ PA+LNA + adapter board | Remote ke saath same |
| 4 | Frame | F450 (450 mm, PDB wala) | Majboot, sasta, beginner ke liye best |
| 5 | Motors | 4× 2212 1000KV | F450 + 10" prop ka standard combo |
| 6 | ESC | **Abhi: 4× 30A SimonK (PWM)** · Upgrade: 4× 30A BLHeli_S (DShot600) | SimonK par PWM se udega. Detail: section 14.3 |
| 7 | Propellers | 1045 (10×4.5), 2 CW + 2 CCW, extra set | – |
| 8 | Battery | 3S LiPo 2200-3300 mAh, 25C+ | ~10-12 min flight |
| 9 | 5V supply | 5V 3A buck (ya ESC ka BEC) | ESP32, nRF, GPS ke liye |
| 10 | Battery sense | 100 kΩ + 22 kΩ divider | 3S (12.6 V) → max 2.27 V |
| 11 | Buzzer | 5V active + BC547 + 1 kΩ | Alarms |
| 12 | Barometer (v2) | BMP280 (I2C) | Altitude hold |
| 13 | GPS + compass (v3) | **Holybro M8N** (NEO-M8N + IST8310 compass), mast par | Pos hold, RTH. Compass motors se door = kam interference |
| 14 | Mounting | Rubber grommets / foam tape, GPS mast | Vibration kam |
| 15 | Safety | LiPo bag, battery checker, test stand | – |

**Thrust check (andaza):** 2212 1000KV + 1045 prop, 3S par har motor ~800-900 g thrust deta hai. 4 motor = ~3.2-3.6 kg. Drone ka wazan ~1.1-1.3 kg. **Thrust-to-weight ~2.5-3**, jo stable udaan ke liye achha hai (kam se kam 2 chahiye).

---

## 3. System overview

```mermaid
flowchart LR
    subgraph REMOTE["Remote (ESP32-DIY-Transmitter)"]
        STK["Sticks + switches"] --> TXN["nRF24 TX"]
    end
    subgraph APP["Config app (phone)"]
        UI["Calibration, PID,<br/>graphs, motor test"]
    end
    subgraph FC["ESP32 Flight Controller"]
        RXN["nRF24 RX<br/>rx_nrf24"] --> RC["rcData[8]"]
        IMU["ICM-20948 (SPI)<br/>gyro + acc"] --> ATT["IMU filter<br/>angle"]
        BARO["BMP280"] --> ALT["Altitude"]
        GPS["Holybro M8N GPS<br/>+ IST8310 compass"] --> NAV["Nav<br/>pos hold, RTH"]
        RC --> CTRL["Modes + PID"]
        ATT --> CTRL
        ALT --> CTRL
        NAV --> CTRL
        CTRL --> MIX["QUAD-X mixer"]
        MSP["MSP server<br/>USB / BT / WiFi"]
    end
    TXN -- "RcPacket @ 50 Hz" --> RXN
    RXN -- "ACK telemetry" --> TXN
    UI <--> MSP
    MIX --> ESC["4x ESC"] --> MOT["4x motors"]
```

---

## 4. Pin map aur wiring

![FC wiring diagram](images/fc-wiring-diagram.svg)

> Wiring diagram image abhi purani hai (MPU6050). Pins ke liye neeche wali table hi sahi hai.

| Function | ESP32 pin | Type | Note |
|---|---|---|---|
| M1 Rear-Right (CW) | GPIO25 | LEDC PWM | `motor[0]` |
| M2 Front-Right (CCW) | GPIO26 | LEDC PWM | `motor[1]` |
| M3 Rear-Left (CCW) | GPIO32 | LEDC PWM | `motor[2]` |
| M4 Front-Left (CW) | GPIO33 | LEDC PWM | `motor[3]` |
| IMU SCLK | GPIO14 | HSPI | ICM-20948 |
| IMU MOSI (SDI) | GPIO15 | HSPI | |
| IMU MISO (SDO) | GPIO34 | HSPI (input-only pin) | |
| IMU CS | GPIO27 | Output | |
| I2C SDA | GPIO21 | I2C 400 kHz | Compass (GPS module), BMP280 |
| I2C SCL | GPIO22 | I2C | |
| nRF24 SCK / MISO / MOSI | GPIO18 / 19 / 23 | VSPI | |
| nRF24 CSN | GPIO5 | Output | |
| nRF24 CE | GPIO4 | Output | |
| GPS TX → ESP RX2 | GPIO16 | UART2 | 57600 baud (UBX) |
| GPS RX ← ESP TX2 | GPIO17 | UART2 | |
| Battery voltage | GPIO36 (VP) | ADC1 | 100k / 22k divider |
| Current sensor | GPIO39 (VN) | ADC1 | Optional |
| Buzzer | GPIO13 | Output | BC547 ke through |
| Status LED | GPIO2 | Output | Onboard LED |
| USB Serial | GPIO1 / 3 | UART0 | App (USB) + debug |

**IMU alag bus par kyun:** nRF24 VSPI par hai aur Core 0 ka rxTask use chalata hai. IMU Core 1 ka flightTask padhta hai. Alag HSPI bus = koi mutex nahi, koi jitter nahi.

**Khaali / avoid:**

- **GPIO12:** boot (strapping) pin. HIGH hua to flash voltage galat, boot fail. Kabhi mat lena.
- **GPIO14, 15:** boot ke time glitch/PWM dete hain. **Motor ke liye kabhi nahi**, IMU ke SCK/MOSI ke liye theek hain (boot ke baad init hota hai).
- **GPIO0:** BOOT button.
- **GPIO6-11:** flash chip.
- **Spare:** GPIO35 (input-only). Future ke liye.

**I2C addresses:**

| Device | Address |
|---|---|
| IST8310 (Holybro M8N compass) | 0x0E |
| QMC5883L (BN-880 compass) | 0x0D (purana HMC5883L: 0x1E) |
| BMP280 | 0x76 |
| MPU6050 (sirf `IMU_TYPE = IMU_MPU6050` me) | 0x68 |

ICM-20948 ka apna magnetometer (AK09916) firmware me band hai (I2C master + bypass OFF), isliye wo kisi bus par nahi aata.

**IMU lagane ka tareeka:** ICM-20948 board par bane **"A G"** wale **X arrow drone ke FRONT** ki taraf ("M" wale arrows magnetometer ke hain, ignore karo). Board ko seedha (chip upar) lagao. Kisi aur direction me lagana pade, to `config.h` me `IMU_ALIGN` badal do (0°, 90°, 180°, 270°, ulta). SPI ke taar 10 cm se chhote, ESC/battery ke power taaron se door.

---

## 5. Power design

```mermaid
flowchart TD
    BAT["3S LiPo<br/>11.1 V nominal, 12.6 V full"] --> PDB["F450 PDB<br/>(frame ka power board)"]
    PDB --> ESC1["ESC 1..4<br/>battery power"]
    ESC1 --> MOT["Motors"]
    PDB --> BUCK["5V 3A buck"]
    PDB --> DIV["100k / 22k divider<br/>to GPIO36"]
    BUCK --> VIN["ESP32 VIN"]
    BUCK --> NRFA["nRF adapter<br/>5V to 3.3V"]
    BUCK --> GPSP["GPS (Holybro M8N) 5V"]
    BUCK --> BZ["Buzzer +"]
    VIN --> LDO["ESP32 3.3V LDO"]
    LDO --> SENS["ICM-20948, BMP280"]
    ESC1 -. "signal + GND only" .-> SIG["FC motor pins"]
```

**Rules:**

1. **ESC ka signal GND FC ke GND se zaroor jodo.** Bina common GND ke ESC ko signal sahi nahi milta.
2. Agar ESC mein BEC (5V out, red wire) hai, to **sirf ek** ESC ka red wire use karo, ya alag buck use karke saare ESC ke red wire hata do. Do supply aapas mein ladengi.
3. **USB + battery ek saath:** bench par USB laga ho aur battery bhi lagi ho, to dono 5V aapas mein na milein. Iske liye ESP32 ke VIN par ek Schottky diode (1N5819) lagao.
4. Buck converter ka input/output capacitor achha ho. Motor jhatka dete hain, aur voltage gira to ESP32 brownout se reset hoga, jo udte hue khatarnak hai.
5. Battery divider: 3S full (12.6 V) → 12.6 × 22 / 122 = **2.27 V** (ADC ke liye safe). 4S ke liye 100k / 15k use karo.
6. nRF24 PA+LNA ke VCC-GND par module ke paas 10–100 µF capacitor.

---

## 6. Motor layout aur mixer

```text
              FRONT
     M4 (CW)          M2 (CCW)
     GPIO33           GPIO26
         \            /
          \  [ FC ]  /
          /  ------  \
         /            \
     M3 (CCW)         M1 (CW)
     GPIO32           GPIO25
```

**QUAD-X mixer table** (MultiWii jaisa hi motor order, taaki config app motors sahi dikhaye):

| Motor | Position | Rotation | ROLL (x) | PITCH (y) | YAW (z) |
|---|---|---|---|---|---|
| M1 `motor[0]` | Rear-Right | CW | −1 | +1 | −1 |
| M2 `motor[1]` | Front-Right | CCW | −1 | −1 | +1 |
| M3 `motor[2]` | Rear-Left | CCW | +1 | +1 | +1 |
| M4 `motor[3]` | Front-Left | CW | +1 | −1 | −1 |

```text
motor[i] = throttle + axisPID[ROLL]·x + axisPID[PITCH]·y + YAW_DIRECTION · axisPID[YAW]·z
```

**Samjho:** right roll karna hai → left wale motor (M3, M4) tez, right wale (M1, M2) dheere. Right yaw karna hai → CCW motor (M2, M3) tez, kyunki unka reaction torque frame ko CW (right) ghumata hai.

Motor ulta ghoom raha ho to code nahi, **ESC ke koi 2 motor taar aapas mein badlo**. Propeller bhi sahi direction ke lagao (CW motor par CW prop).

---

## 7. Software architecture

### 7.1 Layers

```mermaid
flowchart TD
    subgraph L5["Application"]
        MODES["flight/modes"]
        NAV["nav/ gps, poshold, rth"]
        COMMS["comms/ msp, telemetry"]
    end
    subgraph L4["Control"]
        PID["flight/pid"]
        MIX["flight/mixer"]
        ARM["flight/arming + failsafe"]
        IMUF["flight/imu"]
    end
    subgraph L3["Sensors + Input"]
        SENS["sensors/ gyro, acc, mag, baro, battery"]
        RX["rx/ rx_nrf24, rc_commands"]
    end
    subgraph L2["Drivers"]
        DRV["drivers/ imu_dev, imu_icm20948, imu_mpu6050,<br/>ist8310, qmc5883, bmp280,<br/>gps_ublox, nrf24, esc_pwm, buzzer, led"]
    end
    subgraph L1["HAL"]
        HAL["hal/ i2c, spi, uart, pwm, rmt, adc, storage"]
    end
    subgraph L0["ESP32 + FreeRTOS (ESP-IDF / Arduino core)"]
        HW["Hardware"]
    end
    L5 --> L4 --> L3 --> L2 --> L1 --> L0
```

**Rule:** upar wali layer sirf neeche wali ko bulati hai. Jaise `pid.cpp` kabhi seedha SPI/I2C nahi chhuega. Baaki code sirf `drivers/imu_dev.h` (`imuDevInit`, `imuDevRead`) bulata hai. IMU badalna = `config.h` me `IMU_TYPE` badlo. Naya IMU (jaise ICM-42688-P) = ek naya driver + `imu_dev.h` me ek entry.

### 7.2 Folder structure (asli code)

Arduino IDE ke liye saara code `src/` ke andar hai (IDE `src/` ko apne aap compile karta hai). Isliye `config.h` aur `protocol.h` bhi `src/` me hain.

```text
ESP32-Flight-Controller/
├── README.md                       <- ye design document
├── LICENSE                         <- MIT
├── DISCLAIMER.md                   <- use apne risk par
├── images/
└── firmware/ESP32_FlightController/
    ├── ESP32_FlightController.ino  <- Arduino IDE entry (code src/ me)
    ├── platformio.ini              <- PlatformIO (huge_app partition + RF24)
    ├── README.md                   <- quick start
    ├── src/
    │   ├── main.cpp                <- setup() -> schedulerStart()
    │   ├── config.h                <- PINS + HARDWARE (sirf ye badlo)
    │   ├── version.h
    │   ├── shared/protocol.h       <- remote ke saath EXACT same
    │   ├── core/     scheduler (tasks + queue + watchdog), state (snapshot), timing, types
    │   ├── hal/      hal_i2c, hal_spi, hal_uart, hal_pwm, hal_rmt, hal_adc, hal_storage
    │   ├── drivers/  imu_dev (IMU selector), imu_icm20948, imu_mpu6050, mag_ist8310,
    │   │             mag_qmc5883, mag_hmc5883, baro_bmp280, gps_ublox, nrf24_radio,
    │   │             esc_pwm, esc_dshot, buzzer, led
    │   ├── sensors/  gyro, acc, mag, baro, battery, sensor_align
    │   ├── rx/       rx (rcCommand), rx_nrf24 (packet + failsafe), rc_commands
    │   ├── flight/   flight_loop, imu, pid, mixer, modes, althold, arming, failsafe, tuning
    │   ├── nav/      gps, poshold, rth, geo_math
    │   ├── comms/    msp, msp_frame, msp_commands, msp_custom, link_usb, link_bt, link_wifi, telemetry
    │   └── settings/ settings (NVS + CRC), defaults (MultiWii jaise PID values)
    ├── tests/
    │   ├── T01_IMU_Read (MPU6050), T01b_ICM20948_SPI_Read (default IMU)
    │   ├── T02 … T07                              <- Arduino sketches
    │   ├── T08_PID_Single_Axis_Stand/README.md    <- main firmware se
    │   ├── T09_Failsafe/README.md                 <- main firmware se
    │   └── T10_GPS_Read, T11_Compass_Calibration, T12_Baro_Altitude
    └── host_tests/                 <- PC par 110 unit tests (./run.sh)
```

Har `.cpp` ke saath uska `.h` bhi hai (upar sirf naam likhe hain).

### 7.3 MultiWii concept → hamari files (sirf idea reference)

Ye table sirf ye batati hai ki MultiWii ka kaunsa **idea** kis file me hai. Code naya likha gaya hai.

| MultiWii concept | Hamari file(s) | Hamara tareeka |
|---|---|---|
| Main loop | `core/scheduler`, `flight/*` | FreeRTOS tasks, dual core |
| IMU (complementary filter) | `flight/imu` | Same idea, float maths me naya code |
| Sensors | `drivers/*`, `sensors/*` | Driver aur processing alag, IMU selector |
| Output / mixer | `flight/mixer`, `drivers/esc_pwm` | ESP32 LEDC (aur DShot via RMT) |
| RX | `rx/rx_nrf24` | Apna nRF24 packet protocol |
| MSP protocol | `comms/msp`, `comms/link_*` | USB + BT + WiFi, har link ka apna parser |
| EEPROM settings | `settings/` | NVS + CRC |
| GPS | `nav/*`, `drivers/gps_ublox` | UBX NAV-PVT, HardwareSerial |
| Alarms | `drivers/buzzer`, `drivers/led` | Same idea |
| Config | `src/config.h`, `settings/defaults.h` | Sirf hamare hardware ka |

---

## 8. FreeRTOS tasks

### 8.1 Task table

| Task | Core | Priority | Rate | Kaam |
|---|---|---|---|---|
| `flightTask` | 1 | 24 (sabse upar) | 500 Hz (`vTaskDelayUntil`, har 2 ms) | IMU (SPI) + mag + baro (I2C), filter, modes, PID, mixer, motors |
| `rxTask` | 0 | 20 | 50 Hz + jab packet aaye | nRF24 read, failsafe timer, ACK telemetry |
| `gpsTask` | 0 | 15 | GPS data aate hi (5-10 Hz) | UBX parse, nav maths |
| `mspTask` | 0 | 10 | Jab app ka data aaye | USB + BT + WiFi MSP |
| `housekeepingTask` | 0 | 5 | 10 Hz | Battery, buzzer, LED, settings save, stats |

Bluetooth aur WiFi ka apna stack bhi Core 0 par chalta hai. Isliye Core 1 sirf flight ke liye khaali rakha hai.

```mermaid
flowchart LR
    subgraph CORE1["Core 1 (sirf flight)"]
        TMR(["HW timer 2 ms"]) -- notify --> FT["flightTask<br/>prio 24"]
    end
    subgraph CORE0["Core 0 (baaki sab)"]
        RXT["rxTask prio 20"]
        GPT["gpsTask prio 15"]
        MST["mspTask prio 10"]
        HKT["housekeepingTask prio 5"]
        BTW["BT / WiFi stack"]
    end
    RXT -- "rcData (lock)" --> FT
    GPT -- "nav target (lock)" --> FT
    MST -- "command queue" --> FT
    FT -- "snapshot (attitude, motors)" --> MST
    FT -- "snapshot" --> RXT
    HKT -- "vbat" --> FT
```

### 8.2 Data share karne ke rules

| Data | Kaun likhta hai | Kaun padhta hai | Tareeka |
|---|---|---|---|
| `rcData[8]`, `failsafe` | rxTask | flightTask | Spinlock (portMUX), chhota copy |
| Nav target (lat/lon, heading) | gpsTask | flightTask | Spinlock |
| Commands (ACC cal, motor test, PID set) | mspTask | flightTask | FreeRTOS queue |
| Attitude, motors, status snapshot | flightTask | msp, rx, housekeeping | Double buffer + spinlock |
| Settings (PID etc.) | flightTask (queue se) | sab | Sirf disarmed par badlega |
| `vbat` | housekeepingTask | flight, msp, rx | Atomic (single 16-bit value) |

**IMU ka SPI bus (HSPI) aur I2C bus, dono ka maalik sirf `flightTask` hai.** IMU har cycle padha jayega, compass aur baro baari-baari se. Isse kisi bus ke liye mutex nahi chahiye aur koi task flight loop ko rok nahi sakta. nRF24 ka VSPI bus alag hai (rxTask).

### 8.3 Timing budget (Core 1, har 2 ms)

| Kaam | Time (andaza) |
|---|---|
| ICM-20948 read (12 bytes, SPI 7 MHz) | ~0.03-0.05 ms |
| Mag ya baro (baari se, I2C) | ~0.15 ms |
| Gyro/acc scaling + filter | ~0.03 ms |
| IMU (complementary filter) | ~0.03 ms |
| Modes + PID (3 axis) | ~0.02 ms |
| Mixer + LEDC write | ~0.02 ms |
| **Total** | **~0.3 ms (2 ms ka ~15%)** |

Kaafi jagah bachi hai. Baad me 1 kHz (1 ms) loop bhi try kar sakte hain. (MPU6050 I2C par IMU read hi ~0.40 ms leta tha.)

### 8.4 Flight task kaise jagta hai

FreeRTOS tick 1 ms hai, isliye `vTaskDelayUntil` se exact 2 ms par jagta hai. Core 1 par aur koi kaam nahi, to jitter bahut kam hai. `dt` hamesha `micros()` se naapa jata hai.

```cpp
static void flightTask(void*) {
  const TickType_t period = pdMS_TO_TICKS(1000 / LOOP_HZ);   // 2 ticks
  TickType_t last = xTaskGetTickCount();
  for (;;) {
    vTaskDelayUntil(&last, period);
    // dt = micros() se, 0.5..10 ms limit
    flightStep(dt, now);
    g_flightLoopCount++;            // software watchdog ke liye
  }
}
```

**Flight task me kabhi nahi:** `delay()`, `Serial.print`, flash me likhna (NVS), WiFi/BT ka kaam, `malloc`.

---

## 9. Flight loop (har 2 ms)

```mermaid
sequenceDiagram
    participant T as HW Timer
    participant F as flightTask
    participant S as Sensors
    participant R as RC (shared)
    participant P as PID
    participant M as Mixer/ESC

    T->>F: notify (har 2 ms)
    F->>S: ICM-20948 read (SPI, gyro + acc)
    F->>S: mag ya baro (I2C, baari se)
    S-->>F: gyro (deg/s), acc (g)
    F->>F: IMU filter -> roll, pitch, yaw angle
    F->>R: rcData copy + failsafe flag
    F->>F: arming / failsafe / mode decide
    F->>P: setpoint vs measured
    P-->>F: axisPID[ROLL, PITCH, YAW]
    F->>M: mixer -> 4 motor values
    M-->>F: LEDC duty update
    F->>F: snapshot publish (app + telemetry)
```

**Step by step:**

1. **Sensors padho:** gyro (deg/s), acc (g). Gyro bias minus karo, low-pass filter lagao.
2. **IMU update:** complementary filter se roll / pitch angle. Yaw: gyro + compass.
3. **RC copy:** rxTask ka `rcData` aur failsafe flag lo.
4. **State machine:** arm / disarm / failsafe / calibration check.
5. **Mode:** ACRO, ANGLE, HORIZON, ALT HOLD, POS HOLD ya RTH ke hisaab se setpoint banao.
6. **PID:** har axis ka output.
7. **Mixer:** 4 motor values, limit me.
8. **Output:** disarmed → 1000, armed → mixer values.
9. **Snapshot:** app aur remote telemetry ke liye data copy.

---

## 10. Sensors aur IMU

### 10.1 ICM-20948 setting (default IMU)

| Setting | Value | Matlab |
|---|---|---|
| Interface | SPI (HSPI), init 1 MHz, flight 7 MHz | `I2C_IF_DIS` set, chip sirf SPI sunti hai |
| Gyro range | ±2000 °/s | 16.4 LSB per °/s |
| Acc range | ±8 g | 4096 LSB per g |
| Gyro DLPF | 51.2 Hz | Motor vibration ka noise kam |
| Acc DLPF | 50.4 Hz | |
| Sample rate | 1.125 kHz (gyro + acc) | Loop (500 Hz) se tez |
| Magnetometer (AK09916) | **OFF** | I2C master + bypass band. Compass GPS module se |
| Init check | WHO_AM_I = 0xEA + config wapas padh ke match | Galat wiring boot par hi pakdi jati hai |

Scale MPU6050 jaisa hi hai, isliye gyro/acc/PID code dono IMU ke liye same hai. MPU6050 (I2C, DLPF 42 Hz, 1 kHz) chahiye to `config.h` me `IMU_TYPE = IMU_MPU6050`.

### 10.2 Gyro calibration (har power-on)

1. Power-on ke baad 1.5 second tak 750 samples lo.
2. Har axis ka average = **bias**.
3. Samples ke beech zyada fark mila (drone hil raha tha) → dobara karo, buzzer beep.
4. Har reading se bias minus: `gyro = (raw − bias) / 16.4`.

Isliye **battery lagate waqt drone ko hilana nahi.**

### 10.3 ACC calibration (ek baar, app se)

Drone ko bilkul level jagah par rakho → app me "Calibrate ACC" → 512 samples ka average → X aur Y ka offset save, Z se 1 g minus. Ye NVS me save hota hai.

### 10.4 Complementary filter

Gyro tez hai par time ke saath bahakta (drift) hai. Accelerometer bahakta nahi, par vibration se kaanpta hai. Dono ko milao:

```text
gyroAngle = angle + gyroRate × dt
accAngle  = atan2(ay, az)                (roll)
            atan2(−ax, sqrt(ay² + az²))   (pitch)

angle = α × gyroAngle + (1 − α) × accAngle       α ≈ 0.998
```

- α = 0.998 matlab: 99.8% gyro par bharosa, 0.2% acc se dheere-dheere sudhaar.
- Acc ko tabhi maano jab uski length 0.85-1.15 g ho. Tez jhatke (zyada g) me acc galat hota hai.
- MultiWii ka `GYR_CMPF_FACTOR = 600` bhi isi α ke barabar hai (≈ 1 − 1/601).
- **Yaw:** gyro se, aur compass hone par compass se sudhaar (same complementary idea).

Baad me chaho to **Mahony filter** (quaternion) par ja sakte hain. Interface same rahega, sirf `flight/imu.cpp` badlega.

### 10.5 Battery

```text
vbat = analogReadMilliVolts(36) × (122 / 22) / 1000
```

| 3S voltage | Matlab | Action |
|---|---|---|
| > 11.1 V | OK | – |
| < 11.1 V (3.7 V/cell) | Low | Har 2 s beep, remote OLED par warning |
| < 10.5 V (3.5 V/cell) | Critical | Tez beep, utaaro. Arm bhi nahi hoga |

Udte hue (load par) voltage girta hai, isliye ~1 s ka average aur **2 s lagatar** neeche ho tabhi alarm. Values app (MSP_MISC) se badal sakte ho. Battery na lagi ho (USB bench) to check skip.

---

## 11. RC input (nRF24 remote)

`rx/rx_nrf24.cpp` transmitter zip ke `ESP32_Receiver_Test` ka hi logic hai:

- Packet: 19 bytes, `shared/protocol.h` (remote ke saath exactly same file).
- Checks: nRF CRC-16 → size → XOR checksum → har channel 900-2100.
- **500 ms** tak valid packet nahi → `failsafe = true`.

**Channel map (MultiWii order):**

| ch | Naam | Use |
|---|---|---|
| 0 | ROLL | 1000-2000 |
| 1 | PITCH | 1000-2000 |
| 2 | YAW | 1000-2000 |
| 3 | THROTTLE | 1000-2000 |
| 4 | AUX1 | ARM switch |
| 5 | AUX2 | Flight mode (3 position) |
| 6 | AUX3 | BTN1 (tuning / beeper) |
| 7 | AUX4 | BTN2 (tuning) |

**rcData → rcCommand:**

```text
roll/pitch/yaw:  stick = rcData − 1500                 (−500 … +500)
                 deadband ±5 se kam ho to 0
                 expo:  cmd = stick × (1 − expo + expo × (stick/500)²) × rcRate
throttle:        1000 … 2000  (throttle expo/mid baad me)
```

Default: `rcRate = 0.90`, `expo = 0.65` (MultiWii jaise defaults). Expo se stick ke beech me control naram aur kinaare par tez hota hai.

**Stick commands (sirf disarmed, throttle neeche):**

| Stick | Kaam |
|---|---|
| Throttle low + Yaw left + Pitch down (2 s) | Gyro dobara calibrate |
| Throttle high + Yaw left + Pitch down (2 s) | ACC calibrate (app ka backup) |

Arming sirf ARM switch se hoga, stick se nahi (galti se arm na ho).

---

## 12. Flight modes

AUX2 (remote ka 3-position MODE switch) se mode chunte hain. App ke "Modes / Boxes" page se bhi badal sakte ho.

| Switch | v1 | v2 | v3 |
|---|---|---|---|
| Upar (1000) | ANGLE | ANGLE | ANGLE |
| Beech (1500) | ANGLE | ALT HOLD | POS HOLD |
| Neeche (2000) | ACRO | HORIZON | RTH |

| Mode | Kya hota hai | Sensor |
|---|---|---|
| **ACRO (rate)** | Stick = ghoomne ki speed. Chhodo to drone usi angle par rehta hai. | Gyro |
| **ANGLE (self-level)** | Stick = jhukne ka angle (max 30°). Chhodo to seedha ho jata hai. **Beginner ke liye.** | Gyro + acc |
| **HORIZON** | Beech me ANGLE, stick kinaare par ACRO (flip ho sakta hai) | Gyro + acc |
| **ALT HOLD** | Throttle beech me = height fix | + baro |
| **POS HOLD** | Stick chhodo = jagah fix | + GPS + compass |
| **RTH** | Ghar wapas aao aur utro | + GPS + compass |

Agar zaroori sensor kaam nahi kar raha (jaise GPS fix nahi), to mode **ANGLE par gir jata hai** aur buzzer bajta hai.

---

## 13. PID control

### 13.1 Cascaded structure

```mermaid
flowchart LR
    STK["Stick<br/>(rcCommand)"] --> MODE{"Mode?"}
    MODE -- ACRO --> RSP["Rate setpoint<br/>= stick x maxRate"]
    MODE -- ANGLE --> ASP["Angle setpoint<br/>= stick x 30 deg"]
    ASP --> OUT["Outer loop<br/>P_level x (angleSet - angle)"]
    ANG["IMU angle"] --> OUT
    OUT --> RSP2["Rate setpoint"]
    RSP --> INNER
    RSP2 --> INNER["Inner rate PID<br/>error = rateSet - gyro"]
    GYR["Gyro rate"] --> INNER
    INNER --> AX["axisPID<br/>to mixer"]
```

- **Outer loop (sirf ANGLE / HORIZON):** angle ka error → kitni speed se ghoomna hai.
- **Inner loop (hamesha):** speed ka error → motor ko kitna farak dena hai.

### 13.2 Formula

```text
error   = rateSetpoint − gyroRate
P_term  = Kp × error
I_term += Ki × error × dt          (limit ±150, anti-windup)
D_term  = −Kd × d(gyroRate)/dt    (measurement par, LPF ~40 Hz)
output  = clamp(P + I + D, −400, +400)
```

- **D measurement par:** stick ko jhatke se hilane par D jhatka nahi deta.
- **I reset:** disarmed ho ya throttle < 1100, to I = 0. Zameen par I jama nahi hota (warna takeoff par drone palat sakta hai).
- **Yaw:** D = 0. Yaw output ±(100 + |stick yaw|) tak limit, taaki yaw baaki axis ka control na kha jaye.

### 13.3 Default values (MultiWii jaise)

| Axis | P | I | D |
|---|---|---|---|
| Roll | 3.3 | 0.030 | 23 |
| Pitch | 3.3 | 0.030 | 23 |
| Yaw | 6.8 | 0.045 | 0 |
| Level (angle) | 9.0 | 0.010 | 100 |
| Alt (baro) | 6.4 | 0.025 | 24 |
| PosHold (GPS) | 0.11 | 0.0 | 0 |
| PosHold rate | 2.0 | 0.08 | 0.045 |

App ke saath compatible rehne ke liye settings aur MSP me values MultiWii ke byte format me hain (jaise P = 3.3 → byte 33). FC andar float maths use karta hai (`flight/pid.h`):

| Byte | Float gain | Unit | Default se |
|---|---|---|---|
| P8 × 0.02 | Kp | µs per (°/s) | 33 → 0.66 |
| I8 × 0.10 | Ki | µs per ° (integral) | 30 → 3.0 |
| D8 × 0.0005 | Kd | µs per (°/s²) | 23 → 0.0115 |
| LEVEL P8 × 0.05 | Angle P | (°/s) per ° | 90 → 4.5 |

Ye scaling ek safe shuruaat hai (host test ke physics simulation me 20° se 3 s me seedha, bina oscillation). Asli drone par T08 se tune karna hai.

---

## 14. Mixer aur motor output

### 14.1 Mixer steps

1. Har motor: `throttle + roll·x + pitch·y + yaw·z` (section 6 ki table).
2. **Saturation:** sabse bada motor 2000 se upar gaya, to sab motor se utna hi ghatao. Isse attitude control bacha rehta hai, sirf thoda height control kam hota hai.
3. Limit: `MINTHROTTLE (1150) … MAXTHROTTLE (2000)`.
4. Armed + throttle stick neeche → sab motor `MINTHROTTLE` par (idle spin, drone zinda dikhe).
5. Disarmed / failsafe disarm → sab motor `MINCOMMAND (1000)`.

```text
Saturation example:
  motors = [1900, 2100, 1800, 2000]  -> max 2100 > 2000
  sabse 100 ghatao -> [1800, 2000, 1700, 1900]
```

### 14.2 ESC signal

| Setting | Value |
|---|---|
| Driver | LEDC (4 channel, 1 timer) |
| Frequency | 400 Hz (period 2.5 ms) |
| Resolution | 16-bit (~38 ns ka step) |
| Pulse | 1000-2000 µs |
| Boot | Pehla kaam: sab pins par 1000 µs |
| Baad me | DShot600 (RMT): digital, calibration ki zarurat nahi |

`MINTHROTTLE` (1150) ESC ke hisaab se badalna pad sakta hai: armed par motor dheere aur ek saath ghoomne chahiye. Ye T05 test me set karenge.

### 14.3 ESC choice: abhi SimonK, upgrade BLHeli_S

**Abhi ke liye:** **4× 30A SimonK ESC** (jo paas me hain). Ye sirf **PWM** par chalte hain, DShot nahi. Drone inse aaraam se udega.

| Cheez | SimonK par |
|---|---|
| Protocol | PWM 1000-2000 µs, 400 Hz (`ESC_PROTOCOL = ESC_PWM`) |
| ESC calibration | **Zaroori**, chaaron ESC ek saath (T04 / app ka custom button) |
| `MINTHROTTLE` | 1150 se shuru, T05 me adjust (chaaron motor ek saath start hon) |
| DShot | ❌ nahi chalega |

**Future upgrade:** **4× 30A BLHeli_S ESC (2-4S, DShot600).** Ye sasta hai aur PWM aur DShot dono par chalta hai. ESC badalne ke baad bhi pehle PWM par chalega, phir `config.h` se DShot.

**DShot kis ESC firmware me chalta hai:**

| Firmware | DShot | Daam | Note |
|---|---|---|---|
| **BLHeli_S** | ✅ DShot150/300/600 | Sabse sasta | **Hamari choice** |
| **Bluejay** | ✅ + bidirectional DShot | Free | BLHeli_S ESC par flash hota hai, behtar performance |
| AM32 | ✅ | Beech ka | Open-source, naye ESC |
| BLHeli_32 | ✅ + telemetry wire | Mehenga | Sabse powerful |
| KISS | ✅ | Mehenga | Racing ke liye |
| SimonK | ❌ | Sasta | Sirf PWM / OneShot, **mat lena** |
| Purana BLHeli (bina "_S") | ❌ mostly | – | Sirf PWM |

**Kharidte waqt:**

- Search: **"30A BLHeli_S DShot600 ESC"**
- Description me **BLHeli_S** ya **DShot600** likha ho. Sirf "SimonK" likha ho to nahi lena.
- 2-4S support (hamari battery 3S hai).
- 4 lene hain, ek spare ho to aur achha.

**Wiring (PWM aur DShot dono me same):**

| ESC wire | Kahan |
|---|---|
| Mota red + black | PDB / battery |
| 3 motor wire | Motor (direction ulti ho to koi 2 badlo) |
| Signal (white/yellow) | FC: M1 GPIO25, M2 GPIO26, M3 GPIO32, M4 GPIO33 |
| Signal GND (black) | FC GND |
| BEC red (agar ho) | Sirf ek ESC ka, ya kisi ka nahi (section 5) |

**PWM se DShot par switch (baad me):**

1. `config.h` me `ESC_PROTOCOL` ko `ESC_PWM` se `ESC_DSHOT600` karo.
2. Firmware upload karo. Ab `drivers/esc_dshot.cpp` + `hal/hal_rmt.cpp` (ESP32 RMT) use honge.
3. DShot me **ESC calibration ki zarurat nahi**.
4. T05 (motor order + direction) dobara karo.

**Optional upgrade:** free **Bluejay** firmware ([esc-configurator.com](https://esc-configurator.com)) daalne se bidirectional DShot milta hai: motor RPM wapas aata hai, jo baad me better filtering ke kaam aayega.

---

## 15. Arming / disarming

```mermaid
stateDiagram-v2
    [*] --> BOOT
    BOOT --> CALIBRATING: gyro calibration
    CALIBRATING --> DISARMED: OK (2 beep)
    CALIBRATING --> CALIBRATING: drone hila, dobara
    DISARMED --> ARMED: ARM switch ON + saari checks pass
    ARMED --> DISARMED: ARM switch OFF
    ARMED --> FAILSAFE: signal lost 500 ms
    FAILSAFE --> ARMED: signal wapas (control wapas)
    FAILSAFE --> DISARMED: zameen par / time khatam
    ARMED --> DISARMED: crash detect (80 deg se zyada, 1 s)
    DISARMED --> DISARMED: app commands allowed
```

### 15.1 Arm karne ki checks (sab pass honi chahiye)

| # | Check | Fail hone par |
|---|---|---|
| 1 | ARM switch OFF → ON (boot ke baad ek baar OFF dekha ho) | Switch ON par boot hua to arm nahi |
| 2 | Throttle < 1100 | Arm nahi |
| 3 | Roll aur pitch < 25° | "Not level" beep |
| 4 | Gyro calibration ho chuki | Arm nahi |
| 5 | ACC kabhi calibrate hua (flag NVS me) | Arm nahi + app me warning |
| 6 | Remote link OK (failsafe nahi) | Arm nahi |
| 7 | Battery > 10.5 V (3S) | Arm nahi |
| 8 | App motor test / calibration chal nahi raha | Arm nahi |
| 9 | Loop time theek (< 2.5 ms) | Arm nahi |

Arm fail hone par 3 chhoti beep. Kaunsi check fail hui, wo app me custom command **MSP 54 (ARM_BLOCK)** ke bitmask se ya `FC_DEBUG 1` me `blk` se dikhta hai.

### 15.2 Disarm

- ARM switch OFF → turant disarm (udte hue bhi, ye pilot ka faisla hai).
- Failsafe me zameen par (throttle < 1100) → turant disarm.
- Crash: angle > 80° lagatar 1 second → disarm.

---

## 16. Failsafe

```mermaid
stateDiagram-v2
    [*] --> LinkOK
    LinkOK --> Lost: 500 ms koi valid packet nahi
    Lost --> DisarmNow: disarmed ya throttle low
    Lost --> RTH: GPS fix + 6 sats + home set + 10 m door (v3)
    Lost --> Land: GPS nahi
    Land --> DisarmNow: 15 s ya zameen chhu li
    RTH --> Land: home pahunch gaya
    Land --> LinkOK: signal wapas
    RTH --> LinkOK: signal wapas
    DisarmNow --> [*]
```

**Land (v1):**

1. ANGLE mode on, roll / pitch / yaw stick = beech (drone seedha).
2. Throttle = **hover throttle − 50** (hover throttle udte waqt seekh liya jata hai, ya default 1450).
3. 15 second baad (ya zameen chhoone par: acc me jhatka + angle sthir) → disarm.

**Signal wapas aaya:** control turant pilot ko wapas. RTH chal raha ho to MODE switch hila ke cancel kar sakte ho.

Remote side par: armed + link lost → remote ka buzzer bajta hai (transmitter firmware me pehle se hai).

---

## 17. Calibration

| Calibration | Kab | Kaise | Kahan save |
|---|---|---|---|
| **Gyro** | Har power-on | Apne aap, drone sthir rakho | RAM (har baar naya) |
| **ACC** | Ek baar (ya frame badalne par) | App: "Calibrate ACC", drone level par | NVS |
| **Compass (MAG)** | GPS lagane ke baad, nayi jagah par | App: "Calibrate MAG", 30 s me drone ko har direction me ghumao | NVS |
| **ESC** | Ek baar, naye ESC par | App ka custom button (neeche) | ESC ke andar |
| **Battery divider** | Ek baar | Multimeter se match, app me value | NVS |
| **Remote sticks** | Remote par | BTN1 hold + power ON | Remote ka NVS |

### 17.1 ESC calibration flow (props OFF!)

```mermaid
sequenceDiagram
    participant U as Aap
    participant A as App
    participant F as FC (USB power)
    participant E as ESC (battery)

    U->>U: Propeller utaaro, battery hatao
    U->>F: Sirf USB se FC chalu
    A->>F: MSP 50 ESC_CALIBRATE (confirm code)
    F->>F: Disarmed check, sab motor = 2000 us
    F-->>A: "Ab battery lagao"
    U->>E: Battery lagao
    E-->>U: Beep-beep (max yaad)
    A->>F: Next
    F->>F: Sab motor = 1000 us
    E-->>U: Lambi beep (min yaad) - done
    F->>F: Normal mode, 1000 us
```

---

## 18. App connection (MSP)

### 18.1 Links

| Link | Detail |
|---|---|
| USB | UART0, 115200 baud |
| Bluetooth | Classic SPP, naam "ESP32_FC" |
| WiFi | AP "ESP32_FC" (password config me), TCP port 23, IP 192.168.4.1 |

Har link ka **apna MSP parser** hai, isliye USB aur BT ek saath bhi chal sakte hain. Jawab usi link par jata hai jahan se sawal aaya.

### 18.2 Commands

| App feature | MSP command | ID | Armed me? |
|---|---|---|---|
| FC version / type | MSP_IDENT | 100 | ✅ |
| Status, cycle time, sensors, flags | MSP_STATUS | 101 | ✅ |
| Raw gyro / acc / mag | MSP_RAW_IMU | 102 | ✅ |
| Motor values | MSP_MOTOR | 104 | ✅ |
| Remote channels | MSP_RC | 105 | ✅ |
| GPS raw | MSP_RAW_GPS | 106 | ✅ |
| Home distance / direction | MSP_COMP_GPS | 107 | ✅ |
| Attitude (angle) | MSP_ATTITUDE | 108 | ✅ |
| Altitude | MSP_ALTITUDE | 109 | ✅ |
| Battery | MSP_ANALOG | 110 | ✅ |
| RC rates / expo | MSP_RC_TUNING / MSP_SET_RC_TUNING | 111 / 204 | read ✅ / write ❌ |
| PID | MSP_PID / MSP_SET_PID | 112 / 202 | read ✅ / write ❌ |
| Mode boxes | MSP_BOX / MSP_SET_BOX | 113 / 203 | read ✅ / write ❌ |
| Misc (min throttle etc.) | MSP_MISC / MSP_SET_MISC | 114 / 207 | read ✅ / write ❌ |
| Box names | MSP_BOXNAMES | 116 | ✅ |
| PID names | MSP_PIDNAMES | 117 | ✅ |
| ACC calibration | MSP_ACC_CALIBRATION | 205 | ❌ |
| MAG calibration | MSP_MAG_CALIBRATION | 206 | ❌ |
| Factory reset | MSP_RESET_CONF | 208 | ❌ |
| Motor test | MSP_SET_MOTOR | 214 | ❌ |
| Save | MSP_EEPROM_WRITE | 250 | ❌ |

❌ wale commands armed hone par **reject** honge (`$M!` error reply).

### 18.3 Custom commands (50-99)

| ID | Naam | Kaam |
|---|---|---|
| 50 | MSP_ESC_CALIBRATE | ESC calibration steps (confirm code 0xA5 ke saath) |
| 51 | MSP_LINK_STATS | nRF: packets/s, lost, failsafe count |
| 52 | MSP_FAILSAFE_CFG | Failsafe time, land throttle, RTH on/off |
| 53 | MSP_TUNE_STATE | Remote-tuning mode ki state |
| 54 | MSP_ARM_BLOCK | Arm kyun nahi ho raha (bitmask) + state |

App me inke liye naye buttons add karne honge (app hamari hi banayi hui hai, to aasaan hai).

### 18.4 Motor test safety

- Sirf disarmed par.
- App me "Propeller utaar diye?" confirm.
- Max 1300 µs.
- Har 1 second me app se naya command nahi aaya → motors 1000 par (app band ho jaye to motor na chalti rahe).
- Remote ka ARM switch ON hote hi motor test band.

---

## 19. Remote telemetry (nRF24 ACK)

**v1 (abhi, `protocol.h` me):** 4 bytes

| Field | Detail |
|---|---|
| `lastSeq` | Last packet number |
| `vbat_mV` | Drone battery |
| `status` | bit0 armed, bit1 failsafe hua |

**v2 plan (GPS ke saath):** 10 bytes. `protocol.h` me `PROTO_VERSION` badhega, remote aur FC dono ek saath update honge.

| Field | Size | Detail |
|---|---|---|
| `lastSeq` | 1 | |
| `vbat_cV` | 2 | Battery (0.01 V) |
| `status` | 1 | armed, failsafe, mode bits |
| `mode` | 1 | ANGLE / ACRO / ALT / POS / RTH |
| `gpsSats` | 1 | Satellites |
| `homeDist_m` | 2 | Home ki doori |
| `alt_dm` | 2 | Height (0.1 m) |

Remote ki OLED par ye sab dikhega.

---

## 20. Settings aur NVS

```text
struct Settings {
  uint16_t version;            // format badle to number badhao
  PidSet   pid[PID_ITEMS];     // roll, pitch, yaw, level, alt, pos...
  RcTuning rc;                 // rcRate, expo, rates
  int16_t  accTrim[3];         // ACC calibration
  int16_t  magZero[3];         // MAG calibration
  uint16_t minThrottle, maxThrottle, minCommand;
  uint32_t boxes[MODE_COUNT];  // kaunsa mode kis AUX position par
  Failsafe fs;                 // time, land throttle, RTH
  Gps      gps;                // RTH height, landing speed
  float    vbatScale;
  uint8_t  accCalibrated;
  uint16_t crc;                // corruption check
};
```

```mermaid
flowchart TD
    A["Boot"] --> B["NVS se Settings padho"]
    B --> C{"version same<br/>aur CRC sahi?"}
    C -- Haan --> D["Use karo"]
    C -- Nahi --> E["defaults.h load<br/>+ 3 lambi beep<br/>+ app me warning"]
    D --> F["Udaan"]
    E --> F
    G["App: Save / tune exit"] --> H{"Disarmed?"}
    H -- Haan --> I["housekeepingTask:<br/>NVS write + CRC"]
    H -- Nahi --> J["Reject"]
```

NVS me likhna sirf **housekeepingTask** karega aur sirf **disarmed** hone par, kyunki flash write ke time CPU thodi der ruk sakta hai.

**IMU badalne par:** IMU (ya uski direction) badli ho to app se **ACC dobara calibrate** karo, purana ACC offset dusre chip par sahi nahi hoga.

---

## 21. GPS navigation

**Hardware:** Holybro M8N (u-blox NEO-M8N + IST8310 compass), UART2, UBX protocol (NAV-PVT, 5 Hz). Boot par firmware module ko 9600 / 38400 / 57600 / 115200 sab baud par try karke 57600 + UBX + 5 Hz + airborne mode par set karta hai. **Mast par, ESC aur power taaron se kam se kam 10 cm door**, taaki compass par motor/ESC ke magnetic field ka asar kam ho. Isi wajah se ICM-20948 ka apna magnetometer use nahi hota.

| Module | Compass (auto-detect) | I2C address |
|---|---|---|
| **Holybro M8N** (hamara, default 38400 baud) | IST8310 | 0x0E |
| BN-880 | QMC5883L | 0x0D |
| Purane GY-271 | HMC5883L | 0x1E |

**Holybro 6-pin connector (Pixhawk GPS2 standard):** 1 = 5V (red), 2-3 = UART (TX/RX), 4 = SCL, 5 = SDA, 6 = GND. ESP32: UART → GPIO16/17 (data na aaye to dono badal do), SCL → GPIO22, SDA → GPIO21. Compass ke liye SDA/SCL **zaroori** hain. Phir `config.h` me `USE_MAG 1` (aur GPS ke liye `USE_GPS 1`).

**Compass direction:** module ke case ka arrow drone ke FRONT ki taraf. Chip ki apni direction module par alag ho sakti hai, isliye **T11** chalao: wo 8 alignment ke heading ek saath dikhata hai. Jisme nose north = 0° aur east = 90° aaye, wahi `MAG_ALIGN` (config.h).

**Home point:** arm karte waqt agar 3D fix + 6 se zyada satellites hain, to wahi jagah "home" ban jati hai (beep ke saath).

**Maths (`nav/geo_math`):**

```text
dx = (lon2 − lon1) × cos(lat1) × 111320 m
dy = (lat2 − lat1) × 111320 m
distance = sqrt(dx² + dy²)
bearing  = atan2(dx, dy)
```

Chhoti doori (kuch km) ke liye ye flat-earth formula kaafi sahi hai.

**POS HOLD:** target jagah aur abhi ki jagah ka farak → PID → roll/pitch angle (max 20°) → ANGLE mode ke andar daal do.

**RTH:**

```mermaid
stateDiagram-v2
    [*] --> Climb: RTH shuru
    Climb --> Turn: RTH height (jaise 20 m) tak
    Turn --> Fly: nose home ki taraf
    Fly --> Hover: home se 3 m ke andar
    Hover --> Descend: 3 s ruko
    Descend --> Landed: 0.5 m/s neeche
    Landed --> [*]: disarm
    Fly --> PilotControl: MODE switch badla
    Climb --> PilotControl: MODE switch badla
```

**GPS ki checks:** 3D fix, ≥ 6 satellites, HDOP < 2.5, compass calibrated. Inme se kuch bhi nahi → POS HOLD / RTH allowed nahi, ANGLE par rahega.

---

## 22. Safety design

| Khatra | Bachav |
|---|---|
| Boot par motor ghoom jaye | Sabse pehle sab motor pins = 1000 µs. GPIO14/12/15 motor ke liye use nahi |
| Galti se arm | Switch transition + throttle low + level + link OK |
| Remote ka signal gaya | 500 ms failsafe → land / RTH / disarm |
| Flight loop atak gaya | Software watchdog (armed me 200 ms) → motors 1000 + ESP32 restart |
| IMU galat wiring | Boot par WHO_AM_I + config readback fail → IMU off, arm block |
| IMU (SPI) fail udte hue | Saare bytes same (taar kata) = read fail; 200 ms lagatar fail → disarm, arm block |
| Voltage gira (brownout) | Achha buck + capacitor, brownout detector on |
| Settings kharab | Version + CRC, warna defaults |
| App se galat command udte hue | Write commands armed me reject |
| Motor test chalta reh gaya | 1 s timeout, max 1300 µs, ARM switch se cancel |
| Crash ke baad motor chalti rahe | 80° se zyada 1 s → disarm |
| I-term jama ho ke takeoff par flip | Zameen par I = 0 |
| Battery khatam | Low warning, critical par beep tez (v3: auto land) |
| Compass galat (GPS mode) | GPS checks, fail par ANGLE |

**Watchdog note:** watchdog sirf armed me chalta hai (disarmed me flash save ke time CPU thoda rukta hai, tab motor waise bhi band hain). Watchdog se reset ka matlab hai motor band, yaani udte hue drone girega. Phir bhi ye atke hue loop (jo galat motor values deta rahega) se behtar hai. Asli bachav ye hai ki flight task me kabhi blocking code na ho.

---

## 23. Testing plan (T01–T12)

**Propeller sirf T08 (rod par) aur uske baad lagenge.**

| Test | Kya check | Pass |
|---|---|---|
| **T01b ICM-20948 read** (default IMU) | SPI, raw gyro + acc Serial par | WHO_AM_I 0xEA, config 0x1F/0x1D; sthir par gyro ~0, acc Z ~4096; jhukao to sahi axis badle |
| T01 MPU6050 read | Sirf agar `IMU_MPU6050` use kar rahe ho | Same as upar, I2C 0x68 |
| **T02 Gyro/ACC calibration** | Bias, level | Calibration ke baad level par roll/pitch < 1° |
| **T03 RX nRF24** | Remote ke 8 channel + failsafe | 50 pkt/s; remote band → 0.5 s me failsafe |
| **T04 ESC calibration** | ESC min/max yaad | Lambi beep; sab motor 1100 par ek saath ghoomein |
| **T05 Motor order + direction** | App motor test, ek-ek motor | M1 RR CW, M2 FR CCW, M3 RL CCW, M4 FL CW |
| **T06 App MSP** | USB, BT, WiFi teeno se app (ICM-20948 ke saath) | Attitude live, RC bars, PID read/write, save ho |
| **T07 Mixer on stand** | Armed (props OFF), drone haath se jhukao | Jo side neeche, uske motor tez ho |
| **T08 PID single axis** | Rod par roll, phir pitch | Stick chhodne par jaldi seedha, kaanpna nahi |
| **T09 Failsafe** | Armed, remote band | Zameen par turant disarm; stand par land throttle |
| **T10 GPS read** | Sats, fix, lat/lon | Khule me 2-5 min me 3D fix, ≥ 6 sats |
| **T11 Compass** | Heading (Holybro IST8310) | North = 0°, ghumane par sahi badle |
| **T12 Baro** | Height | 1 m upar uthane par ~1 m badle |

> T02 sketch abhi MPU6050 (I2C) ke liye hai. ICM-20948 par gyro/ACC calibration main firmware se karo (app: "Calibrate ACC", `FC_DEBUG 1` me angles dekho).

**T07 ka tareeka (props OFF):**

1. Drone ko haath me pakdo, ARM karo, throttle thoda (~1300).
2. Right side neeche jhukao → **right wale motor (M1, M2) tez** hone chahiye (drone khud ko seedha karna chahta hai).
3. Nose neeche jhukao → **front motor (M2, M4) tez**.
4. Drone ko CW ghumao → **CCW motor (M2, M3) dheere / CW motor tez** (wo virodh karta hai).

Ulta hua → IMU direction (`IMU_ALIGN`) ya mixer sign galat. **Isko theek kiye bina propeller mat lagana.**

---

## 24. PID tuning guide

1. **Mechanics pehle:** balanced props, tight screws, FC soft-mounted, battery beech me.
2. **Defaults se shuru** (section 13.3).
3. **Rod par, ACRO mode, ek axis:**
   - I = 0, D = 0. P badhao jab tak tez kaanpna shuru ho, phir 30-40% kam.
   - D badhao jab tak jhatke ke baad jaldi shaant ho.
   - I badhao jab tak dheere bahakna band ho.
4. Roll ke baad pitch (aksar same values).
5. Phir hover me yaw.
6. Phir ANGLE mode ka `Level P`.
7. Har badlav app se (`MSP_SET_PID`), ya field me remote se (tune mode).

| Drone kya kar raha hai | Kya badlo |
|---|---|
| Tez kaanpna / bhinbhinahat | P ya D kam |
| Dheere jhoolna | P badhao ya I kam |
| Ek taraf dheere bahakna | I badhao (ya ACC calibrate) |
| Stick chhodne par bounce back | D badhao |
| Motor garam | D kam |
| Throttle badhane par kaanpna | P thoda kam (baad me TPA) |

**Remote se tuning:** disarmed, BTN1 + BTN2 2 s → tune mode (5 chhoti beep). BTN1 daba ke **chhodo** = ROLL + PITCH P +5% (1 beep), BTN2 = −5% (lambi beep). Dono phir 2 s → save (lambi beep). Arm hote hi tune mode band. Udte hue value nahi badlegi.

---

## 25. Build roadmap

```mermaid
flowchart TD
    P1["Phase 1: HAL + ICM-20948 (SPI)<br/>T01b, T02"] --> P2["Phase 2: nRF24 RX + failsafe<br/>T03"]
    P2 --> P3["Phase 3: MSP + app<br/>T06"]
    P3 --> P4["Phase 4: ESC + mixer<br/>T04, T05, T07 (props OFF)"]
    P4 --> P5["Phase 5: IMU filter + PID<br/>T08 rod par"]
    P5 --> P6["Phase 6: arming + failsafe<br/>T09"]
    P6 --> P7(["PEHLI HOVER<br/>ANGLE mode, khula maidan"])
    P7 --> P8["Phase 7: BMP280 + ALT HOLD<br/>T12"]
    P8 --> P9["Phase 8: GPS + compass (Holybro M8N)<br/>T10, T11"]
    P9 --> P10["Phase 9: POS HOLD"]
    P10 --> P11(["Phase 10: RTH + GPS failsafe"])
```

Har phase ke end me us phase ka test pass hona chahiye, tabhi agla phase.

---

## 26. Pre-flight checklist

1. ☐ Propeller sahi motor par, sahi direction, tight, toote nahi
2. ☐ Battery full (3S: 12.4-12.6 V), achhe se bandhi hui
3. ☐ Remote ON pehle, LQ 100%, ARM switch OFF, throttle neeche
4. ☐ Drone ki battery lagao, **2-3 s hilana nahi** (gyro cal), 2 beep
5. ☐ Antenna seedha, GPS mast seedha
6. ☐ Khula maidan, log aur gaadiyan door, local drone niyam aur zone check (India: Digital Sky)
7. ☐ Arm → motors idle par ek saath dheere ghoomein
8. ☐ Remote band karke failsafe check (zameen par disarm)
9. ☐ Thoda upar (1 m) hover, sab theek ho tab aage
10. ☐ Land karke pehle drone ki battery hatao, phir remote band

---

## 27. Troubleshooting

| Problem | Wajah | Hal |
|---|---|---|
| Boot par LED error, arm nahi (NO_IMU) | ICM-20948 nahi mila | T01b chalao: WHO_AM_I 0x00/0xFF = MISO/CS/VIN/GND check, taar chhote |
| Takeoff par drone palat jata hai | Motor order / direction / prop galat, ya IMU orientation | T05 + T07 dobara, `IMU_ALIGN` check ("A G" arrow aage) |
| Ek taraf bahakta hai | ACC calibration, CG | Level par ACC calibrate, battery beech me |
| Hawa me kaanpta hai | P / D zyada, vibration | Section 24, props balance, IMU soft mount |
| Yaw par ghoomta rehta hai | Prop galat, yaw direction | CW/CCW props check, `YAW_DIRECTION` |
| Arm nahi hota | Koi check fail | App me `MSP_STATUS` flags, beep pattern dekho |
| ESC beep karte rehte hain, motor nahi | ESC ko signal nahi / calibrate nahi | Common GND, T04 |
| Motors ek saath start nahi | ESC calibration alag-alag | T04 sab ESC ek saath |
| Udte hue ESP32 reset | Brownout | Buck converter, capacitor, BEC check |
| Loop time zyada (> 2 ms) | Flight task me blocking code | Serial print / NVS flight task se hatao |
| App connect nahi | Link / baud / BT pairing | T06, USB 115200, BT "ESP32_FC" pair |
| Remote link baar-baar toot ta hai | Antenna props/carbon ke paas, power noise | Antenna bahar, nRF adapter + caps |
| GPS fix nahi | Ghar ke andar, interference | Khule me 5 min, GPS ko ESP32/nRF se door |
| Compass heading galat | Power taar paas, cal nahi, SDA/SCL nahi jude | Mast oonchi, MAG calibrate bahar, T11 |

---

## 28. Related project docs

| Doc | Kya hai |
|---|---|
| `claude/esp32-diy-transmitter-README.md` | Remote ka poora document (yahi `protocol.h` use karta hai) |
| `claude/esp32-flight-controller-folder-structure.md` | FC folder structure + MSP table |
| `claude/multiwii-firmware-README.md` | Original MultiWii firmware ka explanation (reference) |
| `claude/arduino-avr-vs-esp32-flight-controller.md` | AVR vs ESP32 comparison |
| `claude/drone-terminology-A-to-Z.md` | Saare terms ka matlab |
| `claude/important-links.md` | MultiWii firmware + GUI links |

---

## 29. Firmware code: build, upload, verification

Poora code `firmware/ESP32_FlightController/` folder me hai (README + quick start bhi wahin).

### 29.1 Build

| Tool | Steps |
|---|---|
| **Arduino IDE 2.x** | Board: ESP32 Dev Module · **Partition: Huge APP (3MB No OTA/1MB SPIFFS)** · Library: RF24 · `ESP32_FlightController.ino` kholo → Upload |
| **PlatformIO** | Folder kholo → Build → Upload (`platformio.ini` me partition + RF24 pehle se) |

Firmware ~1.7 MB ka hai (Bluetooth + WiFi), isliye default 1.3 MB partition me fit nahi hota. Huge APP zaroori hai. Sirf USB chahiye to `USE_BLUETOOTH 0`, `USE_WIFI 0` karke ~0.35 MB.

### 29.2 Kya verify hua

| Check | Result |
|---|---|
| v1.0 (MPU6050): asli ESP32 compiler, **core 3.3.0** | ✅ 0 warnings, 1.70 MB |
| v1.0 (MPU6050): asli ESP32 compiler, **core 2.0.17** | ✅ 0 warnings, 1.55 MB |
| v1.0 variant: baro + mag + GPS + DShot + debug (core 3.3.0) | ✅ |
| v1.0 variant: sensors, bina BT/WiFi (core 2.0.17) | ✅ 0.33 MB |
| v1.0: galat setting (DShot on core 2.x) | ✅ saaf error message deta hai |
| v1.0: saare test sketches T01–T12, dono core | ✅ |
| Transmitter + receiver test (shared `protocol.h` ke saath), dono core | ✅ |
| **Host unit tests: 110** (mixer, PID, RC expo, modes, IMU, mag heading, arming, failsafe, tuning, settings CRC, MSP framing, GPS UBX, geo, pos hold, RTH, alt hold, DShot CRC, packet) | ✅ 110 / 110 |
| **Closed-loop physics:** IMU + PID + mixer + motor lag, 20° roll / −15° pitch se ANGLE mode | ✅ 3 s me < 0.1°, oscillation nahi |
| **v1.1: ICM-20948 SPI driver** (`imu_icm20948`, `imu_dev`), T01b, T06 | ⚠️ PC par nakli chip ke saath init + readback + byte order check ✅. **Asli ESP32 compiler par abhi compile nahi hua** |

Verification ke time pakde aur theek kiye bugs (v1.0): BMP280 ke variable naam ESP32 touch-pin naamon se takra rahe the · `packed` settings struct (ESP32 par unaligned crash) · settings CRC galat bytes par (har boot reset) · failsafe LAND ke time alt hold land nahi hone deta · RTH ke beech GPS jane par land timer nahi chalta · IMU fail hone par purane data par PID · `BatState::LOW` Arduino macro se takrata.

### 29.3 Kya verify NAHI hua

**Asli hardware par abhi kuch nahi chala, aur v1.1 (ICM-20948) asli compiler par compile bhi nahi hua.** Hardware par ye cheezein alag ho sakti hain: sensor ki asli direction, ESC ka response, vibration, PID values, BT + WiFi + nRF ek saath, IST8310 compass ka axis, SPI wiring. Isliye **T01b → T12 order** me, **propeller utaar ke**, ek-ek part test karo.

### 29.4 Pehli upload ke baad

1. 1 beep (ya pehli baar 3 lambi beep = defaults) → drone mat hilao → 2 beep (gyro OK).
2. App se **ACC calibrate** (level par). Iske bina arm nahi hoga.
3. `FC_DEBUG 1` karke Serial Monitor me IMU naam/WHO_AM_I, state, angles, motors, loop time, arm-block dekh sakte ho (tab app USB se nahi judegi; BT/WiFi chalenge).

---

## 30. License, disclaimer aur credits

- **License:** [MIT](LICENSE). Koi bhi free me use, modify, share aur commercial use kar sakta hai; bas copyright notice saath rahe.
- **Disclaimer:** [DISCLAIMER.md](DISCLAIMER.md). Ye project sirf study aur DIY makers ki madad ke liye hai, certified product nahi. Use, nuksaan aur kanoon ki zimmedari poori tarah user ki hai.
- **Credits:** Inspired by [MultiWii](http://www.multiwii.com/) (Alexandre Dubus and contributors): flight modes, MSP protocol format aur configurator ka idea. Code naya likha gaya hai. MultiWii aur uske authors ka is project se koi sambandh nahi hai.

---

*Version 1.1 — ESP32 Flight Controller design. IMU: ICM-20948 (SPI, sirf acc + gyro), compass: Holybro M8N (IST8310).*
