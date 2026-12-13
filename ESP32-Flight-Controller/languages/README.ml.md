🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · **🇮🇳 മലയാളം** · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 Flight Controller

**ESP32-WROOM-32-ലെ ഡ്രോണിന്റെ തലച്ചോറ്: സെൻസറുകൾ വായിക്കുന്നു, ഡ്രോണിനെ സന്തുലിതമായി നിർത്തുന്നു, 4 മോട്ടോറുകൾ മിക്സ് ചെയ്യുന്നു, റിമോട്ടുമായും കോൺഫിഗ് ആപ്പുമായും സംസാരിക്കുന്നു.**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 പൂർണ്ണ സാങ്കേതിക ഗൈഡ് (Hinglish, ~1200 വരികൾ): [README.md](../README.md). ഈ പേജ് ഒരു ചെറിയ പരിചയം മാത്രമാണ്.

---

## സവിശേഷതകൾ

- FreeRTOS-ൽ 500 Hz ഫ്ലൈറ്റ് ലൂപ്പ് (core 1), ആശയവിനിമയം core 0-ൽ
- IMU: SPI വഴി ICM-20948 (സ്ഥിരസ്ഥിതി) അല്ലെങ്കിൽ I2C വഴി MPU6050; കോംപ്ലിമെന്ററി ഫിൽട്ടർ
- കാസ്കേഡഡ് PID (angle → rate), ACRO / ANGLE / HORIZON മോഡുകൾ, QUAD-X മിക്സർ
- ESC ഔട്ട്‌പുട്ട്: PWM (SimonK) അല്ലെങ്കിൽ DShot600 (BLHeli_S)
- ആർമിംഗ് പരിശോധനകൾ, ക്രാഷ് കണ്ടെത്തൽ, ഫെയിൽസേഫ് (disarm / land / വീട്ടിലേക്ക് മടങ്ങൽ)
- USB, Bluetooth, WiFi വഴി MSP v1; MultiWii Config App-മായി പ്രവർത്തിക്കും
- ബാരോ ഉയരം നിലനിർത്തൽ, GPS പൊസിഷൻ ഹോൾഡ്, RTH (പരീക്ഷണാത്മകം)
- റിമോട്ട് ബട്ടണുകൾ വഴി PID ട്യൂണിംഗ്; സജ്ജീകരണങ്ങൾ NVS-ൽ സേവ് ചെയ്യുന്നു

---

## ഹാർഡ്‌വെയർ

| ഭാഗം | തിരഞ്ഞെടുപ്പ് |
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

## പിൻ മാപ്പ്

| പ്രവർത്തനം | ESP32 പിൻ |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

വയറിംഗ് ചിത്രത്തിൽ ഇപ്പോഴും MPU6050 കാണിക്കുന്നു; മുകളിലെ പിൻ പട്ടികയാണ് ശരി.

---

## ബിൽഡും അപ്‌ലോഡും

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · ലൈബ്രറി: **RF24**
2. `firmware/ESP32_FlightController/ESP32_FlightController.ino` തുറക്കുക → Upload (അല്ലെങ്കിൽ PlatformIO: ഫോൾഡർ തുറക്കുക → Build → Upload)
3. പിനുകൾ, IMU, ESC പ്രോട്ടോക്കോൾ, Bluetooth/WiFi എന്നിവ `src/config.h`-ൽ മാറ്റുക

ICM-20948-ന് പകരം **MPU6050** ഉപയോഗിക്കണോ? വയറിംഗ് + കോഡ് മാറ്റം: [MPU6050 ഗൈഡ്](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h`-ൽ ഒരു വരി മാത്രം).

---

## ആദ്യ അപ്‌ലോഡിന് ശേഷം

1. 1 ബീപ്പ് (അല്ലെങ്കിൽ ആദ്യ തവണ 3 നീണ്ട ബീപ്പ് = സ്ഥിരസ്ഥിതി) → ഡ്രോൺ അനക്കരുത് → 2 ബീപ്പ് = gyro ശരി
2. ഡ്രോൺ നിരപ്പായി വെച്ച് ആപ്പിൽ **Calibrate ACC** ചെയ്യുക. ഇതില്ലാതെ ആർം ആകില്ല.
3. ആർം: ത്രോട്ടിൽ താഴെ, ഡ്രോൺ നിരപ്പിൽ, റിമോട്ട് ബന്ധം ശരി → ARM സ്വിച്ച് ON → നീണ്ട ബീപ്പ്

---

## ടെസ്റ്റുകൾ

- `firmware/ESP32_FlightController/tests/`-ലെ ഹാർഡ്‌വെയർ ടെസ്റ്റ് സ്കെച്ചുകൾ: **T01b → T12** ക്രമത്തിൽ, **പ്രൊപ്പല്ലറുകൾ ഇല്ലാതെ** പ്രവർത്തിപ്പിക്കുക.
- 110 ഹോസ്റ്റ് യൂണിറ്റ് ടെസ്റ്റുകൾ ESP32 ഇല്ലാതെ PC-യിൽ പ്രവർത്തിക്കും:

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## സുരക്ഷ

- ബെഞ്ച് ജോലി, മോട്ടോർ ടെസ്റ്റ്, ESC കാലിബ്രേഷൻ എന്നിവയ്ക്കിടെ **എപ്പോഴും പ്രൊപ്പല്ലറുകൾ അഴിച്ചുമാറ്റുക**.
- ഓരോ പറക്കലിനും മുമ്പ് ഫെയിൽസേഫ് പരിശോധിക്കുക: നിലത്ത് ARM → റിമോട്ട് ഓഫ് ചെയ്യുക → മോട്ടോറുകൾ നിൽക്കണം.
- LiPo ബാറ്ററികൾ ശ്രദ്ധയോടെ ചാർജ് ചെയ്ത് സൂക്ഷിക്കുക.
- നിങ്ങളുടെ രാജ്യത്തെ ഡ്രോൺ നിയമങ്ങൾ പാലിക്കുക (ഇന്ത്യ: Drone Rules 2021, Digital Sky).

---

**ലൈസൻസ്:** [MIT](../../LICENSE) · **നിരാകരണം:** [DISCLAIMER.md](../DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ml.md)
