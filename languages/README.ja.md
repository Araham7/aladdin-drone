🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · **🇯🇵 日本語** · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# Aladdin Drone

**ESP32 で作る DIY クアッドコプターのエコシステム：フライトコントローラーのファームウェア、自作 2.4 GHz 送信機、スマホやブラウザからドローンを設定するアプリ。**

MultiWii に着想を得ていますが、コードは新しく書き起こしたものです。学習と DIY メーカーの支援を目的としています。

> **ライセンス：** [MIT](../LICENSE) · **自己責任で使用してください：** まず [DISCLAIMER](../ESP32-Flight-Controller/DISCLAIMER.md) をお読みください · **状態：** 実機での飛行はまだ未実施

---

## 🚁 設定アプリをブラウザで試す

ドローン設定用 GUI はブラウザでそのまま動きます。インストール不要です：

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../MultiWii-Config-App/images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf Web UI のスクリーンショット"></a>

*スクリーンショットをクリックするとアプリが開きます。*

- **Demo** ボタン：ハードウェアなしで、模擬フライトコントローラーを相手にアプリ全体を動かせます。
- デスクトップ版 Chrome / Edge：USB ケーブルで実機の FC に接続できます（Web Serial）。
- オフライン：`MultiWii-Config-App/web/MultiWiiConf-Web.html` をブラウザで直接開きます。

> 💡 GitHub はリンクを同じタブで開きます。新しいタブで開くには：PC では Ctrl/Cmd + クリック、スマホでは長押し →「新しいタブで開く」。

---

## 1. このリポジトリの内容

| フォルダ | 内容 | 技術 | ドキュメント |
|---|---|---|---|
| [`ESP32-Flight-Controller/`](../ESP32-Flight-Controller/) | ドローンの頭脳：IMU、PID、QUAD-X ミキサー、アーミング、フェイルセーフ、MSP、GPS（位置保持 / RTH） | C++ · Arduino / PlatformIO · FreeRTOS | [ガイド](../ESP32-Flight-Controller/languages/README.ja.md) |
| [`ESP32-DIY-Transmitter/`](../ESP32-DIY-Transmitter/) | 自作 8 チャンネル送信機：ジンバル 2 個、スイッチ、OLED、ドローンのバッテリーテレメトリ | C++ · Arduino · nRF24 | [ガイド](../ESP32-DIY-Transmitter/languages/README.ja.md) |
| [`MultiWii-Config-App/`](../MultiWii-Config-App/) | MultiWiiConf 風アプリ：キャリブレーション、PID、モード、リアルタイム姿勢（Android + ブラウザ） | React Native + Expo · Kotlin · HTML/JS | [ガイド](../MultiWii-Config-App/languages/README.ja.md) |

---

## 2. 全体のつながり

```mermaid
flowchart LR
    TX["DIY Transmitter<br/>ESP32 + nRF24"]
    FC["ESP32 Flight Controller<br/>ESP32 + nRF24 + ICM-20948 + GPS"]
    APP["MultiWii Config App<br/>Android / Browser"]

    TX -- "nRF24 2.4 GHz<br/>RC, 8 channel" --> FC
    FC -. "ACK telemetry<br/>battery, armed / failsafe" .-> TX
    FC <-- "MSP v1<br/>USB / Bluetooth / WiFi" --> APP
```

- **送信機 → ドローン：** `protocol.h` で定義した 19 バイトのパケット（8 チャンネル + シーケンス番号 + CRC）。このファイルは送信機と FC で**完全に同じ**でなければなりません。
- **ドローン ↔ アプリ：** MultiWii の MSP v1 プロトコル（`$M<` / `$M>`）と独自コマンド（50–99）：ESC キャリブレーション、リンク統計、フェイルセーフ設定、アームできない理由。
- **WiFi：** FC が自分のアクセスポイント `ESP32_FC` を作ります。アプリでは `192.168.4.1:23` を指定します。

---

## 3. ハードウェア（概要）

| 部品 | ドローン（FC） | 送信機 |
|---|---|---|
| Controller | ESP32-WROOM-32 DevKit V1 (30-pin) | ESP32-WROOM-32 DevKit |
| Radio | nRF24L01+ PA+LNA | nRF24L01+ PA+LNA |
| IMU | SparkFun ICM-20948 (SPI, acc + gyro) · MPU6050 (I2C) | – |
| GPS + compass | Holybro M8N (IST8310) | – |
| Baro | BMP280 | – |
| ESC / Motor / Frame | 4× 30A SimonK (PWM) · 4× 2212 1000KV · F450 | – |
| Display | – | 1.3" SH1106 OLED |
| Sticks | – | 2× potentiometer gimbal (Mode 2) |

部品表、ピン配置、配線の詳細：[Flight Controller](../ESP32-Flight-Controller/languages/README.ja.md) · [Transmitter](../ESP32-DIY-Transmitter/languages/README.ja.md)

![FC wiring](../ESP32-Flight-Controller/images/fc-wiring-diagram.svg)

---

## 4. クイックスタート

### Flight Controller

1. Arduino IDE 2.x → Board：**ESP32 Dev Module** · Partition：**Huge APP (3MB No OTA/1MB SPIFFS)** · ライブラリ：**RF24**（TMRh20）
2. `ESP32-Flight-Controller/firmware/ESP32_FlightController/ESP32_FlightController.ino` を開く → Upload（または PlatformIO でフォルダを開く → Build → Upload）
3. 設定はすべて `src/config.h` にあります（ピン、IMU、ESC プロトコル、Bluetooth/WiFi のオン/オフ）

ICM-20948 の代わりに **MPU6050** を使う場合の配線とコード変更：[MPU6050 ガイド](../ESP32-Flight-Controller/firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah)（`config.h` を 1 行変えるだけ）。

### Transmitter

1. `ESP32-DIY-Transmitter/firmware/ESP32_Transmitter/ESP32_Transmitter.ino` を書き込む（ライブラリ：RF24、U8g2）
2. まず `tests/T01…T05` を 1 つずつ実行（ジンバル、スイッチ、nRF24、OLED、バッテリー）

### Config App

```bash
cd MultiWii-Config-App
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

ブラウザ版：[araham7.github.io/aladdin-drone](https://araham7.github.io/aladdin-drone/)

### ホスト単体テスト（PC 上で実行、ESP32 不要）

```bash
cd ESP32-Flight-Controller/firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## 5. フォルダ構成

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

## 6. バージョン

各パーツに独自のバージョンがあります（[セマンティック バージョニング](https://semver.org/)）：

| パーツ | バージョン | 記載場所 |
|---|---|---|
| Flight Controller | 1.0.0 | `src/version.h` → `FC_VERSION_STR` |
| Transmitter | 1.1 | `ESP32_Transmitter.ino` |
| Config App | 1.0.1 | `app.json` → `version` |

変更履歴：[CHANGELOG.md](../CHANGELOG.md)

---

## 7. テストと状態

| 確認項目 | 結果 |
|---|---|
| ホスト単体テスト（ミキサー、PID、IMU、アーミング、フェイルセーフ、MSP、GPS、RTH、高度保持…） | ✅ 110 / 110 |
| 閉ループ物理シミュレーション（ロール 20° / ピッチ −15° から ANGLE モード） | ✅ |
| ESP32 コンパイラ（core 2.0.17 + 3.3.0）、MPU6050 版ビルド | ✅ 0 warnings |
| 実際の ESP32 コンパイラでの ICM-20948 SPI ドライバ：未実施 | ⚠️ |
| **実機での飛行：未実施** | ❌ |

ハードウェアテストの順序：FC の `tests/T01b → T12` を、**プロペラを外して**、1 部品ずつ。

---

## 8. 安全

- ベンチ作業、モーターテスト、ESC キャリブレーションの際は**必ずプロペラを外してください**。
- 毎回の飛行前にフェイルセーフを確認：地上でアーム → 送信機の電源を切る → モーターが止まること。
- LiPo バッテリーの充電と保管には十分注意してください。
- お住まいの国のドローン関連法規に従ってください（インド：Drone Rules 2021、Digital Sky）。

全文：[DISCLAIMER.md](../ESP32-Flight-Controller/DISCLAIMER.md)

---

## 9. ライセンスとクレジット

- **ライセンス：** [MIT](../LICENSE) © 2026 Araham Abeddin
- **クレジット：** [MultiWii](http://www.multiwii.com/)（Alexandre Dubus とコントリビューター）に着想を得ています：フライトモード、MSP プロトコルの形式、設定ツールのアイデア。コードは新規に書かれたもので、MultiWii およびその作者は本プロジェクトとは無関係です。
- [usb-serial-for-android](https://github.com/mik3y/usb-serial-for-android) · [RF24](https://github.com/nRF24/RF24) · [U8g2](https://github.com/olikraus/u8g2)
