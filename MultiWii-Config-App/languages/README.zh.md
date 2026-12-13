🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · **🇨🇳 中文** · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# MultiWii Config App

**通过 Android 手机或浏览器配置和校准 MultiWii/MSP 飞控（例如 Aladdin FC）。**

> 📘 完整技术文档（Hinglish，~140 行）：[README.hinglish.md](README.hinglish.md)。本页为简要介绍。

---

## 🚁 在浏览器中试用配置应用

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf 网页界面截图"></a>

*点击截图即可打开应用。*

- **Demo** 按钮：无需硬件，使用模拟飞控运行完整应用。
- 桌面版 Chrome / Edge：可通过 USB 数据线连接真实飞控（Web Serial）。
- 离线使用：直接在浏览器中打开 `MultiWii-Config-App/web/MultiWiiConf-Web.html`。

> 💡 GitHub 会在当前标签页打开链接。如需新标签页：桌面端 Ctrl/Cmd + 点击，手机上长按 →“在新标签页中打开”。

---

## 连接方式

| 连接 | 说明 |
|---|---|
| **Bluetooth** | 经典蓝牙 SPP：ESP32（`BluetoothSerial`）、HC-05、HC-06；仅限已配对设备 |
| **USB (OTG)** | OTG 数据线：ESP32 开发板（CP2102 / CH340）、ESP32-S3 原生 USB、Arduino Uno / Nano / Mega |
| **WiFi** | TCP 套接字，默认 `192.168.4.1:23` |
| **Demo** | 内置模拟飞控，无需硬件 |

---

## 功能

- 实时状态、姿态仪、罗盘、电机和遥控通道
- 传感器曲线（加速度、陀螺仪、磁力计、高度、航向）
- 读取 / 写入 PID、RC 速率和 expo、AUX 开关模式
- 加速度计和磁力计校准
- 电机测试（务必拆桨！）、失控保护和电池报警设置
- GPS 面板：定位状态、卫星数、位置、离家距离和方向
- 设置保存 / 加载到文件，MSP 通信日志

---

## 编译与上传

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

修改界面请编辑 `web/MultiWiiConf-Web.html`，然后运行 `npm run build-ui` 并重新编译。

---

## 工作原理

- 整个界面是一个 HTML 文件（`web/MultiWiiConf-Web.html`），在 Android 应用中显示于 WebView 内，也可作为普通网页使用。
- `App.js` 在界面与原生层之间传递字节；`modules/mw-serial` 是用于 USB 串口的小型 Kotlin 模块（usb-serial-for-android）。
- `esp32/ESP32_MSP_Test` 是一个测试固件，可同时通过 USB、蓝牙和 WiFi 响应 MSP。

---

**许可证：** [MIT](../../LICENSE) · **免责声明：** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.zh.md)
