🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · **🇮🇳 தமிழ்** · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 Flight Controller

**ESP32-WROOM-32-இல் ட்ரோனின் மூளை: சென்சார்களைப் படிக்கிறது, ட்ரோனை சமநிலையில் வைக்கிறது, 4 மோட்டார்களை மிக்ஸ் செய்கிறது, ரிமோட் மற்றும் கான்ஃபிக் ஆப்புடன் பேசுகிறது.**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 முழு தொழில்நுட்ப வழிகாட்டி (Hinglish, ~1200 வரிகள்): [README.md](../README.md). இந்தப் பக்கம் ஒரு சுருக்கமான அறிமுகம்.

---

## அம்சங்கள்

- FreeRTOS-இல் 500 Hz ஃப்ளைட் லூப் (core 1), தொடர்பு core 0-இல்
- IMU: SPI வழியாக ICM-20948 (இயல்புநிலை) அல்லது I2C வழியாக MPU6050; காம்ப்ளிமென்டரி ஃபில்டர்
- கேஸ்கேடட் PID (angle → rate), ACRO / ANGLE / HORIZON மோடுகள், QUAD-X மிக்ஸர்
- ESC வெளியீடு: PWM (SimonK) அல்லது DShot600 (BLHeli_S)
- ஆர்மிங் சோதனைகள், விபத்துக் கண்டறிதல், ஃபெயில்சேஃப் (disarm / land / வீடு திரும்புதல்)
- USB, Bluetooth மற்றும் WiFi வழியாக MSP v1; MultiWii Config App-உடன் வேலை செய்யும்
- பாரோ உயரம் பிடிப்பு, GPS பொசிஷன் ஹோல்ட் மற்றும் RTH (சோதனை நிலை)
- ரிமோட் பட்டன்களால் PID ட்யூனிங்; அமைப்புகள் NVS-இல் சேமிக்கப்படும்

---

## ஹார்ட்வேர்

| பாகம் | தேர்வு |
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

## பின் மேப்

| செயல்பாடு | ESP32 பின் |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

வயரிங் படத்தில் இன்னும் MPU6050 காட்டப்படுகிறது; மேலே உள்ள பின் அட்டவணையே சரியானது.

---

## பில்டு மற்றும் அப்லோட்

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · லைப்ரரி: **RF24**
2. `firmware/ESP32_FlightController/ESP32_FlightController.ino` திறந்து → Upload (அல்லது PlatformIO: ஃபோல்டரைத் திறந்து → Build → Upload)
3. பின்கள், IMU, ESC புரோட்டோகால் மற்றும் Bluetooth/WiFi-ஐ `src/config.h`-இல் மாற்றவும்

ICM-20948-க்குப் பதிலாக **MPU6050** பயன்படுத்த வேண்டுமா? வயரிங் + கோட் மாற்றம்: [MPU6050 வழிகாட்டி](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h`-இல் ஒரே ஒரு வரி).

---

## முதல் அப்லோடுக்குப் பிறகு

1. 1 பீப் (அல்லது முதல் முறை 3 நீண்ட பீப் = இயல்புநிலை) → ட்ரோனை அசைக்காதீர்கள் → 2 பீப் = gyro சரி
2. ட்ரோனை சமதளத்தில் வைத்து ஆப்பில் **Calibrate ACC** செய்யவும். இது இல்லாமல் ஆர்ம் ஆகாது.
3. ஆர்ம்: த்ராட்டில் கீழே, ட்ரோன் சமதளத்தில், ரிமோட் இணைப்பு சரி → ARM சுவிட்ச் ON → நீண்ட பீப்

---

## சோதனைகள்

- `firmware/ESP32_FlightController/tests/`-இல் ஹார்ட்வேர் டெஸ்ட் ஸ்கெட்சுகள்: **T01b → T12** வரிசையில், **ப்ரொப்பல்லர்கள் இல்லாமல்** இயக்கவும்.
- 110 ஹோஸ்ட் யூனிட் டெஸ்ட்கள் ESP32 இல்லாமல் PC-இல் இயங்கும்:

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## பாதுகாப்பு

- பெஞ்ச் வேலை, மோட்டார் டெஸ்ட் மற்றும் ESC கேலிப்ரேஷனின்போது **எப்போதும் ப்ரொப்பல்லர்களை கழற்றவும்**.
- ஒவ்வொரு பறப்புக்கும் முன் ஃபெயில்சேஃப் சோதிக்கவும்: தரையில் ARM → ரிமோட்டை அணைக்கவும் → மோட்டார்கள் நிற்க வேண்டும்.
- LiPo பேட்டரிகளை கவனமாக சார்ஜ் செய்து வைக்கவும்.
- உங்கள் நாட்டின் ட்ரோன் சட்டங்களைப் பின்பற்றவும் (இந்தியா: Drone Rules 2021, Digital Sky).

---

**உரிமம்:** [MIT](../../LICENSE) · **பொறுப்புத் துறப்பு:** [DISCLAIMER.md](../DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ta.md)
