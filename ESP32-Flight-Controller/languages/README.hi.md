🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · [🇮🇳 বাংলা](README.bn.md) · **🇮🇳 हिन्दी** · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 Flight Controller

**ESP32-WROOM-32 पर ड्रोन का दिमाग: सेंसर पढ़ता है, ड्रोन को सीधा रखता है, 4 मोटर को मिक्स करता है, रिमोट और कॉन्फ़िग ऐप से बात करता है।**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 पूरी तकनीकी गाइड (Hinglish, ~1200 लाइन): [README.md](../README.md)। यह पेज एक छोटा परिचय है।

---

## खूबियाँ

- FreeRTOS पर 500 Hz फ़्लाइट लूप (core 1), कम्युनिकेशन core 0 पर
- IMU: SPI पर ICM-20948 (डिफ़ॉल्ट) या I2C पर MPU6050; कॉम्प्लिमेंटरी फ़िल्टर
- कैस्केडेड PID (angle → rate), ACRO / ANGLE / HORIZON मोड, QUAD-X मिक्सर
- ESC आउटपुट: PWM (SimonK) या DShot600 (BLHeli_S)
- आर्मिंग जाँच, क्रैश पहचान, फ़ेलसेफ़ (disarm / land / घर वापसी)
- USB, Bluetooth और WiFi पर MSP v1; MultiWii Config App के साथ चलता है
- बैरो से ऊँचाई होल्ड, GPS पोज़िशन होल्ड और RTH (प्रायोगिक)
- रिमोट के बटनों से PID ट्यूनिंग; सेटिंग NVS में सेव

---

## हार्डवेयर

| पार्ट | चुनाव |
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

## पिन मैप

| काम | ESP32 पिन |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

वायरिंग इमेज में अभी MPU6050 दिखता है; ऊपर की पिन टेबल सही है।

---

## बिल्ड और अपलोड

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · लाइब्रेरी: **RF24**
2. `firmware/ESP32_FlightController/ESP32_FlightController.ino` खोलें → Upload (या PlatformIO: फ़ोल्डर खोलें → Build → Upload)
3. पिन, IMU, ESC प्रोटोकॉल और Bluetooth/WiFi `src/config.h` में बदलें

ICM-20948 की जगह **MPU6050** लगाना है? वायरिंग + कोड बदलाव: [MPU6050 गाइड](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h` में सिर्फ़ एक लाइन)।

---

## पहली बार अपलोड के बाद

1. 1 बीप (या पहली बार 3 लंबी बीप = डिफ़ॉल्ट) → ड्रोन न हिलाएँ → 2 बीप = gyro ठीक
2. ड्रोन समतल रखकर ऐप से **Calibrate ACC** करें। इसके बिना आर्म नहीं होगा।
3. आर्म: थ्रॉटल नीचे, ड्रोन समतल, रिमोट जुड़ा हो → ARM स्विच ON → लंबी बीप

---

## टेस्ट

- `firmware/ESP32_FlightController/tests/` में हार्डवेयर टेस्ट स्केच: **T01b → T12** क्रम से चलाएँ, **प्रोपेलर उतारकर**।
- 110 होस्ट यूनिट टेस्ट बिना ESP32 के PC पर चलते हैं:

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## सुरक्षा

- बेंच पर काम, मोटर टेस्ट और ESC कैलिब्रेशन के समय **हमेशा प्रोपेलर उतार दें**।
- हर उड़ान से पहले फ़ेलसेफ़ जाँचें: ज़मीन पर ARM → रिमोट बंद → मोटर रुक जाने चाहिए।
- LiPo बैटरी को सावधानी से चार्ज और स्टोर करें।
- अपने देश के ड्रोन क़ानून मानें (भारत: Drone Rules 2021, Digital Sky)।

---

**लाइसेंस:** [MIT](../../LICENSE) · **अस्वीकरण:** [DISCLAIMER.md](../DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.hi.md)
