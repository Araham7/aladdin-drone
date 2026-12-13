# Testing (T01–T12)

[← Guides](README.md)

Test sketches live in `ESP32-Flight-Controller/firmware/ESP32_FlightController/tests/`. Run them **in order**, one part at a time.

> **Propellers go on only from T08 (on a test rod) onwards.**

| Test | What it checks | Pass when |
|---|---|---|
| **T01b ICM-20948 read** (default IMU) | SPI link, raw gyro + accel on Serial | WHO_AM_I = `0xEA`, config readback `0x1F` / `0x1D`; still drone → gyro ≈ 0, acc Z ≈ 4096; tilting moves the right axis |
| T01 MPU6050 read | Only if you use `IMU_MPU6050` | Same as above, I2C address `0x68` |
| **T02 Gyro / ACC calibration** | Bias and level | After calibration, roll/pitch < 1° on a level surface |
| **T03 nRF24 receiver** | All 8 remote channels + failsafe | ~50 packets/s; remote off → failsafe within 0.5 s |
| **T04 ESC calibration** | ESC learns min/max | Long beep; all motors spin together at 1100 µs |
| **T05 Motor order + direction** | App motor test, one motor at a time | M1 rear-right CW, M2 front-right CCW, M3 rear-left CCW, M4 front-left CW |
| **T06 App MSP** | USB, Bluetooth and WiFi links | Live attitude, RC bars, PID read/write and save work on all three |
| **T07 Mixer on stand** | Armed, **props off**, tilt by hand | The side you push down speeds up |
| **T08 PID, single axis** | On a rod: roll, then pitch | Returns level quickly when the stick is released, no shaking |
| **T09 Failsafe** | Armed, then switch the remote off | On the ground: disarms immediately. On the stand: goes to land throttle |
| **T10 GPS read** | Satellites, fix, lat/lon | 3D fix with ≥ 6 satellites within 2–5 min outdoors |
| **T11 Compass** | Heading (Holybro IST8310) | Nose north = 0°, turns follow correctly; pick `MAG_ALIGN` from its 8 outputs |
| **T12 Barometer** | Height | Lifting by 1 m shows about +1 m |

> The T02 sketch is written for the MPU6050 (I2C). With the ICM-20948, calibrate from the main firmware (app: "Calibrate ACC") and watch the angles with `FC_DEBUG 1`.

## How to do T07 (props off)

1. Hold the drone, arm it, raise throttle a little (~1300).
2. Tilt the **right side down** → the **right motors (M1, M2)** must speed up (the drone tries to level itself).
3. Tilt the **nose down** → the **front motors (M2, M4)** must speed up.
4. Twist the drone **clockwise** → the **CCW motors (M2, M3)** slow down and the CW motors speed up (it resists the turn).

If anything is reversed, the IMU orientation (`IMU_ALIGN`) or a mixer sign is wrong. **Do not fit propellers until T07 passes.**

## Transmitter tests

The remote has its own tests T01–T05 (gimbals, switches, nRF24, OLED, battery). See the [Transmitter README](../ESP32-DIY-Transmitter/README.md).

Next: [Calibration](calibration.md)
