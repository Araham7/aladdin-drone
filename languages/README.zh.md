🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · **🇨🇳 中文** · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# Aladdin Drone

**基于 ESP32 的完整 DIY 四旋翼生态：飞控固件、自制 2.4 GHz 遥控器，以及可在手机或浏览器上配置无人机的应用。**

灵感来自 MultiWii，但代码全部重新编写。本项目用于学习，并帮助 DIY 爱好者。

> **许可证：** [MIT](../LICENSE) · **风险自负：** 请先阅读 [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) · **状态：** 尚未在真实硬件上试飞

---

## 🚁 在浏览器中试用配置应用

无人机配置界面可直接在浏览器中运行，无需安装：

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf 网页界面截图"></a>

*点击截图即可打开应用。*

- **Demo** 按钮：无需硬件，使用模拟飞控运行完整应用。
- 桌面版 Chrome / Edge：可通过 USB 数据线连接真实飞控（Web Serial）。
- 离线使用：直接在浏览器中打开 `MultiWii-Config-App/web/MultiWiiConf-Web.html`。

> 💡 GitHub 会在当前标签页打开链接。如需新标签页：桌面端 Ctrl/Cmd + 点击，手机上长按 →“在新标签页中打开”。

---

## 1. 仓库内容

| 文件夹 | 内容 | 技术 | 文档 |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | 无人机的大脑：IMU、PID、QUAD-X 混控、解锁、失控保护、MSP、GPS（定点 / 返航） | C++ · Arduino / PlatformIO · FreeRTOS | [指南](../ESP32-Flight-Controller/languages/README.zh.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | 自制 8 通道遥控器：2 个摇杆、开关、OLED、无人机电池回传 | C++ · Arduino · nRF24 | [指南](../ESP32-DIY-Transmitter/languages/README.zh.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | 类似 MultiWiiConf 的应用：校准、PID、模式、实时姿态（Android + 浏览器） | React Native + Expo · Kotlin · HTML/JS | [指南](../MultiWii-Config-App/languages/README.zh.md) |

---

## 2. 系统如何连接

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **遥控器 → 无人机：** `protocol.h` 中定义的 19 字节数据包（8 通道 + 序号 + CRC）。该文件在遥控器和飞控中必须**完全相同**。
- **无人机 ↔ 应用：** MultiWii 的 MSP v1 协议（`$M<` / `$M>`），以及自定义命令（50–99）：ESC 校准、链路统计、失控保护设置、无法解锁的原因。
- **WiFi：** 飞控创建自己的热点 `ESP32_FC`，应用中填写 `192.168.4.1:23`。

---

## 3. 硬件（概要）

| 部件 | 无人机（飞控） | 遥控器 |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

完整物料清单、引脚图和接线：[Flight Controller](../ESP32-Flight-Controller/languages/README.zh.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.zh.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. 快速开始

### Flight Controller

1. Arduino IDE 2.x → Board：**ESP32 Dev Module** · Partition：**Huge APP (3MB No OTA/1MB SPIFFS)** · 库：**RF24**（TMRh20）
2. 打开 `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` → Upload（或在 PlatformIO 中打开文件夹 → Build → Upload）
3. 所有设置都在 `src/config.h` 中（引脚、IMU、ESC 协议、蓝牙/WiFi 开关）

想用 **MPU6050** 代替 ICM-20948？接线和代码修改：[MPU6050 指南](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah)（只需改 `config.h` 中的一行）。

### Transmitter

1. 上传 `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino`（库：RF24、U8g2）
2. 先逐个运行 `tests/T01…T05`（摇杆、开关、nRF24、OLED、电池）

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

浏览器版本：[araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### 主机单元测试（在 PC 上运行，无需 ESP32）

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. 目录结构

```mermaid
flowchart LR
    ROOT["aladdin-drone/"]

    ROOT --> FCD["ESP32-Flight-Controller/"]
    ROOT --> TXD["ESP32-DIY-Transmitter/"]
    ROOT --> APD["MultiWii-Config-App/"]
    ROOT --> RF["CHANGELOG.md<br/>LICENSE<br/>README.*.md"]

    FCD --> FW["firmware/ESP32_FlightController/"]
    FCD --> FCO["images/<br/>DISCLAIMER.md<br/>LICENSE"]
    FW --> SRC["src/"]
    FW --> FT["tests/<br/>T01–T12"]
    FW --> HT["host_tests/<br/>110 unit tests"]
    SRC --> S1["core/<br/>scheduler, state, timing, types"]
    SRC --> S2["hal/<br/>i2c, spi, uart, pwm, rmt, adc, storage"]
    SRC --> S3["drivers/<br/>ICM-20948, MPU6050, BMP280, compass,<br/>GPS, nRF24, ESC, LED, buzzer"]
    SRC --> S4["sensors/<br/>gyro, acc, mag, baro, battery, alignment"]
    SRC --> S5["flight/<br/>IMU filter, PID, mixer, modes, arming,<br/>failsafe, alt hold, tuning"]
    SRC --> S6["nav/<br/>GPS, geo maths, pos hold, RTH"]
    SRC --> S7["rx/<br/>nRF24 receiver, RC commands"]
    SRC --> S8["comms/<br/>MSP, USB / BT / WiFi, telemetry"]
    SRC --> S9["settings/<br/>defaults + NVS"]
    SRC --> S10["shared/<br/>protocol.h"]

    TXD --> T1["firmware/ESP32_Transmitter/"]
    TXD --> T2["receiver/ESP32_Receiver_Test/"]
    TXD --> T3["tests/<br/>T01–T05"]
    TXD --> T4["images/"]

    APD --> A1["App.js, index.js,<br/>app.json, eas.json"]
    APD --> A2["web/<br/>UI (HTML) + ui.js"]
    APD --> A3["modules/mw-serial/<br/>USB serial (Kotlin)"]
    APD --> A4["scripts/build-ui.js"]
    APD --> A5["esp32/ESP32_MSP_Test/"]
    APD --> A6["images/"]
```

---

## 6. 版本

每个部分都有自己的版本号（[语义化版本](https://semver.org/)）：

| 部分 | 版本 | 位置 |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

更新历史：[CHANGELOG.md](../CHANGELOG.md)

---

## 7. 测试与状态

| 检查项 | 结果 |
|---|---|
| 主机单元测试（混控、PID、IMU、解锁、失控保护、MSP、GPS、返航、定高…） | ✅ 110 / 110 |
| 闭环物理仿真（从 20° 横滚 / −15° 俯仰进入 ANGLE 模式） | ✅ |
| ESP32 编译器（core 2.0.17 + 3.3.0），MPU6050 版本 | ✅ 0 warnings |
| ICM-20948 SPI 驱动在真实 ESP32 编译器上编译：尚未完成 | ⚠️ |
| **真实硬件试飞：尚未完成** | ❌ |

硬件测试顺序：飞控的 `tests/T01b → T12`，**拆下螺旋桨**，一次测一个部件。

---

## 8. 安全

- 台架调试、电机测试和 ESC 校准时，**务必拆下螺旋桨**。
- 每次飞行前检查失控保护：在地面解锁 → 关闭遥控器 → 电机必须停转。
- 小心充电和存放锂聚合物（LiPo）电池。
- 遵守所在国家的无人机法规（印度：Drone Rules 2021、Digital Sky）。

完整声明：[DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. 许可证与致谢

- **许可证：** [MIT](../LICENSE) © 2026 Araham Abeddin
- **致谢：** 灵感来自 [MultiWii](http://www.multiwii.com/)（Alexandre Dubus 及贡献者）：飞行模式、MSP 协议格式和配置工具的思路。代码为全新编写；MultiWii 及其作者与本项目无关。
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
