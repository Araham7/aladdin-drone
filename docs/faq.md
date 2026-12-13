# FAQ

[← Guides](README.md)

### Has Aladdin flown yet?

Not yet. The code passes 110 host unit tests and a closed-loop physics simulation, and the MPU6050 build compiles on the real ESP32 compiler. The ICM-20948 SPI driver has only been checked on a PC so far. Follow the [testing order](testing.md) with the propellers off.

### Which IMU should I use?

The default is the **SparkFun ICM-20948** on SPI (accel + gyro only). It is more than enough for a 500 Hz loop with PWM ESCs. For a future upgrade (1–8 kHz loops, DShot, smoother flight), the **ICM-42688-P** is the common modern drone gyro. The **MPU6050** (I2C) is still supported as a backup: change `IMU_TYPE` in `config.h`.

### Why SPI and not I2C for the IMU?

SPI lines are push-pull, so motor and ESC noise affects them less than I2C's open-drain lines with pull-ups. A stuck I2C device can hang the whole bus; SPI doesn't have that problem. Reading 12 bytes takes about 20 µs at 7 MHz SPI versus about 350 µs on 400 kHz I2C.

### Why is the IMU on a separate SPI bus?

The nRF24 radio uses VSPI (GPIO 18/19/23) and is read by the radio task on core 0. The IMU is read by the flight task on core 1. A separate HSPI bus (GPIO 14/15/34/27) means no shared-bus locking and no timing jitter in the flight loop.

### Why not use the ICM-20948's built-in magnetometer?

It sits on the flight controller, right next to motor wires, ESCs and the battery, which disturb the magnetic field. The Holybro M8N GPS has its own IST8310 compass and is mounted on a mast above the frame, so its heading is much cleaner. The ICM-20948's AK09916 is switched off in firmware.

### Can I use GPIO 12, 14 or 15 for a motor?

No. GPIO 12 is a boot strapping pin and can stop the ESP32 from booting. GPIO 14 and 15 glitch during boot, which can twitch a motor. They are fine for the IMU because it is set up after boot.

### Can I use this code in my own project, even commercially?

Yes. Aladdin is under the [MIT License](../LICENSE): use, change, share or sell it, just keep the copyright notice. Use is entirely at your own risk, see the [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md).

### Is this MultiWii?

No. Aladdin is **inspired by** MultiWii (flight modes, MSP protocol format, the configurator workflow), but the code is newly written for the ESP32. MultiWii and its authors are not connected with this project.

### Can I read the guides in my language?

Every folder's README has a language bar at the top: English, Hinglish, বাংলা, हिन्दी, தமிழ், മലയാളം, 中文, 日本語, Русский, العربية. These `docs/` guides are in English.
