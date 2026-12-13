# Aladdin Drone — Guides

Step-by-step guides for building, testing and flying Aladdin. These pages live in the repo, so they always match the code in the same commit.

> **Before you start:** read the [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md). Aladdin has **not flown on real hardware yet**. Keep the propellers off until the guides tell you otherwise.

| Guide | What it covers |
|---|---|
| [Getting started](getting-started.md) | Parts, build order, first firmware upload, first power-on |
| [Testing (T01–T12)](testing.md) | Bench tests for every part, in the right order, with pass criteria |
| [Calibration](calibration.md) | Gyro, accelerometer, compass, ESC, battery and remote sticks |
| [PID tuning](pid-tuning.md) | How to tune on a rod, symptom → fix table, tuning from the remote |
| [Pre-flight checklist](preflight-checklist.md) | 10 checks before every flight, plus safety rules |
| [Troubleshooting](troubleshooting.md) | Flight controller and transmitter problems with fixes |
| [FAQ](faq.md) | IMU choice, SPI vs I2C, compass placement, license and more |

**Reference material** (pin maps, architecture, maths) stays with each part:

- Flight controller: [README](../ESP32-Flight-Controller/README.md) · full technical guide (Hinglish): [languages/README.hinglish.md](../ESP32-Flight-Controller/languages/README.hinglish.md)
- Transmitter: [README](../ESP32-DIY-Transmitter/README.md) · full guide (Hinglish): [languages/README.hinglish.md](../ESP32-DIY-Transmitter/languages/README.hinglish.md)
- Config app: [README](../MultiWii-Config-App/README.md) · live in your browser: [araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

[← Back to Aladdin Drone](../README.md)
