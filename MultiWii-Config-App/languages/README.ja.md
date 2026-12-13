🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · **🇯🇵 日本語** · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# MultiWii Config App

**Android スマホやブラウザから、MultiWii/MSP フライトコントローラー（Aladdin FC など）を設定・キャリブレーションします。**

> 📘 詳しい技術ガイド（Hinglish、~140 行）：[README.hinglish.md](README.hinglish.md)。このページは概要です。

---

## 🚁 設定アプリをブラウザで試す

### 👉 [https://araham7.github.io/aladdin-drone/](https://araham7.github.io/aladdin-drone/)

<a href="https://araham7.github.io/aladdin-drone/"><img src="../images/web-ui-screenshot.jpg" width="340" alt="MultiWiiConf Web UI のスクリーンショット"></a>

*スクリーンショットをクリックするとアプリが開きます。*

- **Demo** ボタン：ハードウェアなしで、模擬フライトコントローラーを相手にアプリ全体を動かせます。
- デスクトップ版 Chrome / Edge：USB ケーブルで実機の FC に接続できます（Web Serial）。
- オフライン：`MultiWii-Config-App/web/MultiWiiConf-Web.html` をブラウザで直接開きます。

> 💡 GitHub はリンクを同じタブで開きます。新しいタブで開くには：PC では Ctrl/Cmd + クリック、スマホでは長押し →「新しいタブで開く」。

---

## 接続方法

| 接続 | 詳細 |
|---|---|
| **Bluetooth** | クラシック Bluetooth SPP：ESP32（`BluetoothSerial`）、HC-05、HC-06。ペアリング済みのデバイスのみ |
| **USB (OTG)** | OTG ケーブル：ESP32 開発ボード（CP2102 / CH340）、ESP32-S3 ネイティブ USB、Arduino Uno / Nano / Mega |
| **WiFi** | TCP ソケット、初期値 `192.168.4.1:23` |
| **Demo** | 内蔵の模擬フライトコントローラー。ハードウェア不要 |

---

## 機能

- リアルタイムの状態表示、姿勢指示器、コンパス、モーター、RC チャンネル
- センサーグラフ（加速度、ジャイロ、地磁気、高度、方位）
- PID、RC レートと expo、AUX スイッチのモードの読み書き
- 加速度センサーと地磁気センサーのキャリブレーション
- モーターテスト（プロペラは外して！）、フェイルセーフとバッテリー警告の設定
- GPS パネル：測位状態、衛星数、位置、ホームまでの距離と方向
- 設定のファイル保存 / 読み込み、MSP 通信ログ

---

## ビルドと書き込み

```bash
npm install
npm run build-ui     # web/MultiWiiConf-Web.html -> web/ui.js
npm run android      # USB debugging (Android Studio + JDK 17)
npm run apk          # EAS -> installable APK
```

UI を変更するには `web/MultiWiiConf-Web.html` を編集し、`npm run build-ui` を実行してから再ビルドします。

---

## 仕組み

- UI 全体は 1 つの HTML ファイル（`web/MultiWiiConf-Web.html`）で、Android アプリでは WebView 内に表示され、通常の Web ページとしても動きます。
- `App.js` が UI とネイティブ側の間でバイトを受け渡します。`modules/mw-serial` は USB シリアル用の小さな Kotlin モジュールです（usb-serial-for-android）。
- `esp32/ESP32_MSP_Test` は USB・Bluetooth・WiFi で同時に MSP に応答するテスト用ファームウェアです。

---

**ライセンス：** [MIT](../../LICENSE) · **免責事項：** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ja.md)
