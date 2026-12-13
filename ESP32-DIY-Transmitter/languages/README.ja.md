🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · **🇯🇵 日本語** · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 DIY Transmitter

**Aladdin フライトコントローラー用の 8 チャンネル 2.4 GHz 送信機：ESP32 + nRF24L01 PA+LNA + ジンバル 2 個 + OLED。**

![Remote](../images/remote-and-drone.svg)

> 📘 詳しい技術ガイド（Hinglish、~820 行）：[README.hinglish.md](README.hinglish.md)。このページは概要です。

---

## 機能

- 8 チャンネル：Roll、Pitch、Yaw、Throttle、ARM、MODE、BTN1、BTN2（MultiWii 順、1000–2000）
- nRF24：250 kbps、チャンネル 110、CRC-16、毎秒 50 パケット
- ドローンのバッテリー電圧とアーム / フェイルセーフ状態がテレメトリで戻る
- スティックのキャリブレーション（最小 / 中央 / 最大）をフラッシュに保存
- 起動時の安全機能：ARM がオン、またはスロットルが上のままだと無線はオフのまま
- リンク切れと送信機バッテリー低下のアラーム
- OLED にリンク品質 % を表示（別コアで動作）

---

## 部品

| 部品 | 数量 |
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

## ピン配置

| 機能 | ESP32 ピン |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

スティックとバッテリーは ADC1 ピンを使用（ADC2 は WiFi と併用不可）。起動ピン 0、2、12、15 とフラッシュ用ピン 6–11 は空けてあります。

---

## ソフトウェアの準備

1. Arduino IDE 2.x と、Boards Manager の **esp32 by Espressif Systems**（3.x）
2. ライブラリ：**RF24**（TMRh20）と **U8g2**（olikraus）
3. Board を **ESP32 Dev Module** にして `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` を開く → Upload。`config.h` と `protocol.h` は同じフォルダに置いてください。

---

## テスト

| テスト | 確認内容 |
|---|---|
| `T01` | ジンバル ADC：4 軸のスティックが端から端まで滑らかに動くか |
| `T02` | スイッチとボタン：ARM、MODE、BTN1/BTN2 の状態が切り替わるか |
| `T03` | nRF24 の確認 + 2.4 GHz チャンネルスキャナー |
| `T04` | I2C 接続の OLED |
| `T05` | 送信機バッテリー電圧の読み取り |
| `receiver/ESP32_Receiver_Test` | 2 台目の ESP32 を受信機として使用：8 チャンネルを表示し、テレメトリを返送 |

メインのファームウェアの前に、この順番で実行してください。

---

## 安全

- 送信機のテスト中はドローンのプロペラを外してください。
- 電源を入れるときは ARM スイッチをオフ、スロットルを最低にしてください。
- `protocol.h` は送信機とフライトコントローラーで同一でなければなりません。

---

**ライセンス：** [MIT](../../LICENSE) · **免責事項：** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ja.md)
