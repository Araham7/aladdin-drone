🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · **🇯🇵 日本語** · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 Flight Controller

**ESP32-WROOM-32 上で動くドローンの頭脳：センサーを読み、機体を水平に保ち、4 つのモーターをミックスし、送信機と設定アプリと通信します。**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 詳しい技術ガイド（Hinglish、~1200 行）：[README.md](../README.md)。このページは概要です。

---

## 機能

- FreeRTOS 上の 500 Hz フライトループ（core 1）、通信は core 0
- IMU：SPI 接続の ICM-20948（標準）または I2C 接続の MPU6050、相補フィルター
- カスケード PID（角度 → 角速度）、ACRO / ANGLE / HORIZON モード、QUAD-X ミキサー
- ESC 出力：PWM（SimonK）または DShot600（BLHeli_S）
- アーミングチェック、墜落検知、フェイルセーフ（ディスアーム / 着陸 / 帰還）
- USB・Bluetooth・WiFi 経由の MSP v1、MultiWii Config App で利用可能
- 気圧計による高度保持、GPS 位置保持と RTH（実験的）
- 送信機のボタンで PID 調整、設定は NVS に保存

---

## ハードウェア

| 部品 | 選定 |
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

## ピン配置

| 機能 | ESP32 ピン |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

配線図はまだ MPU6050 のままです。上のピン表が正しい内容です。

---

## ビルドと書き込み

1. Arduino IDE 2.x → Board：**ESP32 Dev Module** · Partition：**Huge APP (3MB No OTA/1MB SPIFFS)** · ライブラリ：**RF24**
2. `firmware/ESP32_FlightController/ESP32_FlightController.ino` を開く → Upload（または PlatformIO：フォルダを開く → Build → Upload）
3. ピン、IMU、ESC プロトコル、Bluetooth/WiFi は `src/config.h` で変更

ICM-20948 の代わりに **MPU6050** を使う場合の配線とコード変更：[MPU6050 ガイド](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah)（`config.h` を 1 行変えるだけ）。

---

## 初回書き込み後

1. ビープ 1 回（初回起動時は長いビープ 3 回 = 初期設定）→ 機体を動かさない → ビープ 2 回 = ジャイロ OK
2. 機体を水平に置き、アプリで **Calibrate ACC** を実行。これをしないとアームできません。
3. アーム：スロットル最低、機体水平、送信機リンク OK → ARM スイッチ ON → 長いビープ

---

## テスト

- `firmware/ESP32_FlightController/tests/` のハードウェアテスト：**T01b → T12** の順に、**プロペラを外して**実行。
- 110 個のホスト単体テストは ESP32 なしで PC 上で動きます：

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 安全

- ベンチ作業、モーターテスト、ESC キャリブレーションの際は**必ずプロペラを外してください**。
- 毎回の飛行前にフェイルセーフを確認：地上でアーム → 送信機の電源を切る → モーターが止まること。
- LiPo バッテリーの充電と保管には十分注意してください。
- お住まいの国のドローン関連法規に従ってください（インド：Drone Rules 2021、Digital Sky）。

---

**ライセンス：** [MIT](../../LICENSE) · **免責事項：** [DISCLAIMER.md](../DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ja.md)
