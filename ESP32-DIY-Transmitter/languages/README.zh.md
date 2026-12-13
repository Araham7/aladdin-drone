🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · **🇨🇳 中文** · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 DIY Transmitter

**为 Aladdin 飞控设计的 8 通道 2.4 GHz 遥控器：ESP32 + nRF24L01 PA+LNA + 2 个摇杆 + OLED。**

![Remote](../images/remote-and-drone.svg)

> 📘 完整技术文档（Hinglish，~820 行）：[README.hinglish.md](README.hinglish.md)。本页为简要介绍。

---

## 功能

- 8 个通道：Roll、Pitch、Yaw、Throttle、ARM、MODE、BTN1、BTN2（MultiWii 顺序，1000–2000）
- nRF24：250 kbps，信道 110，CRC-16，每秒 50 个数据包
- 无人机电池电压和解锁 / 失控保护状态通过回传返回
- 摇杆校准（最小 / 中位 / 最大）保存在闪存中
- 开机保护：ARM 打开或油门不在最低时，射频保持关闭
- 链路丢失和遥控器电池低电量报警
- OLED 显示链路质量 %，在独立核心上运行

---

## 元器件

| 部件 | 数量 |
|---|---|
| ESP32-WROOM-32 DevKit | 1 |
| nRF24L01+ PA+LNA (+ adapter) | 1 |
| Potentiometer gimbal | 2 |
| 1.3" SH1106 / 0.96" SSD1306 OLED | 1 |
| Toggle switch (ARM) · 3-pos switch (MODE) | 1 · 1 |
| Push button | 2 |
| Buzzer + BC547 · LED | 1 · 1 |
| 18650 Li-ion + TP4056 charger + MT3608 boost (5 V) | 1 |

---

## 引脚图

| 功能 | ESP32 引脚 |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

摇杆和电池使用 ADC1 引脚（ADC2 与 WiFi 不能同时使用）。启动引脚 0、2、12、15 和闪存引脚 6–11 保持空闲。

---

## 软件设置

1. Arduino IDE 2.x，并在 Boards Manager 中安装 **esp32 by Espressif Systems**（3.x）
2. 库：**RF24**（TMRh20）和 **U8g2**（olikraus）
3. Board 选 **ESP32 Dev Module** → 打开 `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` → Upload。`config.h` 和 `protocol.h` 需放在同一文件夹。

---

## 测试

| 测试 | 检查内容 |
|---|---|
| `T01` | 摇杆 ADC：4 个摇杆轴从一端到另一端平滑变化 |
| `T02` | 开关和按键：ARM、MODE 和 BTN1/BTN2 状态切换 |
| `T03` | nRF24 检测 + 2.4 GHz 信道扫描 |
| `T04` | I2C OLED 显示屏 |
| `T05` | 遥控器电池电压读取 |
| `receiver/ESP32_Receiver_Test` | 第二块 ESP32 作接收机：显示全部 8 个通道并回传数据 |

请在主固件之前按此顺序运行。

---

## 安全

- 测试遥控器时请拆下无人机的螺旋桨。
- 开机时 ARM 开关必须关闭，油门在最低位。
- `protocol.h` 在遥控器和飞控中必须完全相同。

---

**许可证：** [MIT](../../LICENSE) · **免责声明：** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.zh.md)
