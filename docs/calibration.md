# Calibration

[← Guides](README.md)

| Calibration | When | How | Saved in |
|---|---|---|---|
| **Gyro** | Every power-on | Automatic, keep the drone still (2 beeps when done) | RAM (fresh each boot) |
| **Accelerometer** | Once, or after changing the frame / IMU / IMU direction | App: **Calibrate ACC** with the drone level | NVS |
| **Compass** | After fitting the GPS, and at a new location | App: **Calibrate MAG**, rotate the drone in every direction for 30 s | NVS |
| **ESC** | Once, for new PWM ESCs (not needed for DShot) | App's custom ESC button, see below | Inside the ESC |
| **Battery divider** | Once | Compare with a multimeter, set the value in the app | NVS |
| **Remote sticks** | On the remote | Hold BTN1 while powering on | Remote's NVS |

Backup for the accelerometer without the app: throttle **up** + yaw **left** + pitch **down** for 2 s (disarmed). Gyro recalibration: throttle **down** + yaw **left** + pitch **down** for 2 s.

## ESC calibration (props off!)

1. **Remove the propellers** and unplug the battery.
2. Power the flight controller from **USB only**.
3. In the app, start **ESC calibration** (custom MSP command 50). The FC checks it is disarmed and sets all motors to 2000 µs.
4. When the app says so, **connect the battery**. The ESCs beep twice (max learned).
5. Press **Next** in the app. All motors go to 1000 µs.
6. ESCs give a **long beep** (min learned). Done.

After calibrating, run [T05](testing.md) to check motor order and direction.

Next: [PID tuning](pid-tuning.md)
