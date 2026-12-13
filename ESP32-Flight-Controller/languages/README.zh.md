🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · **🇨🇳 中文** · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 Flight Controller

**运行在 ESP32-WROOM-32 上的无人机大脑：读取传感器、保持机身水平、混控 4 个电机，并与遥控器和配置应用通信。**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 完整技术文档（Hinglish，~1200 行）：[README.md](../README.md)。本页为简要介绍。

---

## 功能

- 基于 FreeRTOS 的 500 Hz 飞控循环（core 1），通信在 core 0
- IMU：SPI 接口的 ICM-20948（默认）或 I2C 接口的 MPU6050；互补滤波
- 串级 PID（角度 → 角速度），ACRO / ANGLE / HORIZON 模式，QUAD-X 混控
- ESC 输出：PWM（SimonK）或 DShot600（BLHeli_S）
- 解锁检查、坠机检测、失控保护（上锁 / 降落 / 返航）
- 通过 USB、蓝牙和 WiFi 的 MSP v1，可配合 MultiWii Config App 使用
- 气压计定高、GPS 定点和返航（实验性）
- 可用遥控器按键调 PID；设置保存在 NVS 中

---

## 硬件

| 部件 | 选型 |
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

## 引脚图

| 功能 | ESP32 引脚 |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

接线图中仍显示 MPU6050；以上方引脚表为准。

---

## 编译与上传

1. Arduino IDE 2.x → Board：**ESP32 Dev Module** · Partition：**Huge APP (3MB No OTA/1MB SPIFFS)** · 库：**RF24**
2. 打开 `firmware/ESP32_FlightController/ESP32_FlightController.ino` → Upload（或 PlatformIO：打开文件夹 → Build → Upload）
3. 在 `src/config.h` 中修改引脚、IMU、ESC 协议和蓝牙/WiFi

想用 **MPU6050** 代替 ICM-20948？接线和代码修改：[MPU6050 指南](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah)（只需改 `config.h` 中的一行）。

---

## 首次上传后

1. 1 声提示音（首次启动为 3 声长音 = 默认设置）→ 不要移动无人机 → 2 声提示音 = 陀螺仪正常
2. 将无人机放平，在应用中执行 **Calibrate ACC**。不校准无法解锁。
3. 解锁：油门最低、机身水平、遥控链路正常 → 打开 ARM 开关 → 长提示音

---

## 测试

- `firmware/ESP32_FlightController/tests/` 中的硬件测试程序：按 **T01b → T12** 顺序运行，**拆下螺旋桨**。
- 110 个主机单元测试可在没有 ESP32 的 PC 上运行：

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 安全

- 台架调试、电机测试和 ESC 校准时，**务必拆下螺旋桨**。
- 每次飞行前检查失控保护：在地面解锁 → 关闭遥控器 → 电机必须停转。
- 小心充电和存放锂聚合物（LiPo）电池。
- 遵守所在国家的无人机法规（印度：Drone Rules 2021、Digital Sky）。

---

**许可证：** [MIT](../../LICENSE) · **免责声明：** [DISCLAIMER.md](../DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.zh.md)
