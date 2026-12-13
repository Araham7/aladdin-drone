🌐 [🇬🇧 English](README.en.md) · [🇮🇳 Hinglish](../README.md) · **🇮🇳 বাংলা** · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 Flight Controller

**ESP32-WROOM-32-এ ড্রোনের মস্তিষ্ক: সেন্সর পড়ে, ড্রোনকে সোজা রাখে, 4টি মোটর মিক্স করে, রিমোট আর কনফিগ অ্যাপের সঙ্গে কথা বলে।**

![QUAD-X](../images/quadx-motor-layout.svg)

> 📘 সম্পূর্ণ টেকনিক্যাল গাইড (Hinglish, ~1200 লাইন): [README.md](../README.md)। এই পাতাটি একটি সংক্ষিপ্ত পরিচিতি।

---

## বৈশিষ্ট্য

- FreeRTOS-এ 500 Hz ফ্লাইট লুপ (core 1), যোগাযোগ core 0-তে
- IMU: SPI-তে ICM-20948 (ডিফল্ট) অথবা I2C-তে MPU6050; কমপ্লিমেন্টারি ফিল্টার
- ক্যাসকেডেড PID (angle → rate), ACRO / ANGLE / HORIZON মোড, QUAD-X মিক্সার
- ESC আউটপুট: PWM (SimonK) অথবা DShot600 (BLHeli_S)
- আর্মিং চেক, ক্র্যাশ শনাক্তকরণ, ফেইলসেফ (disarm / land / বাড়ি ফেরা)
- USB, Bluetooth ও WiFi-তে MSP v1; MultiWii Config App-এর সঙ্গে চলে
- ব্যারো দিয়ে উচ্চতা হোল্ড, GPS পজিশন হোল্ড ও RTH (পরীক্ষামূলক)
- রিমোটের বোতাম দিয়ে PID টিউনিং; সেটিং NVS-এ সেভ হয়

---

## হার্ডওয়্যার

| যন্ত্রাংশ | পছন্দ |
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

## পিন ম্যাপ

| কাজ | ESP32 পিন |
|---|---|
| Motor M1 · M2 · M3 · M4 | GPIO25 · 26 · 32 · 33 |
| ICM-20948 SCLK · MOSI · MISO · CS | GPIO14 · 15 · 34 · 27 |
| I2C SDA · SCL (compass, BMP280, MPU6050) | GPIO21 · 22 |
| nRF24 CE · CSN | GPIO4 · 5 (SCK 18, MISO 19, MOSI 23) |
| GPS RX · TX | GPIO16 · 17 |
| VBAT (100k / 22k) | GPIO36 |
| Buzzer · LED | GPIO13 · 2 |

![FC wiring](../images/fc-wiring-diagram.svg)

ওয়্যারিং ছবিতে এখনও MPU6050 দেখায়; উপরের পিন টেবিলটি সঠিক।

---

## বিল্ড ও আপলোড

1. Arduino IDE 2.x → Board: **ESP32 Dev Module** · Partition: **Huge APP (3MB No OTA/1MB SPIFFS)** · লাইব্রেরি: **RF24**
2. `firmware/ESP32_FlightController/ESP32_FlightController.ino` খুলুন → Upload (অথবা PlatformIO: ফোল্ডার খুলুন → Build → Upload)
3. পিন, IMU, ESC প্রোটোকল ও Bluetooth/WiFi `src/config.h`-এ বদলান

ICM-20948-এর বদলে **MPU6050** লাগাবেন? ওয়্যারিং + কোড পরিবর্তন: [MPU6050 গাইড](../firmware/ESP32_FlightController/README.md#mpu6050-use-karna-ho-to-icm-20948-ki-jagah) (`config.h`-এ মাত্র এক লাইন)।

---

## প্রথম আপলোডের পরে

1. 1টি বিপ (অথবা প্রথমবার 3টি লম্বা বিপ = ডিফল্ট) → ড্রোন নাড়াবেন না → 2টি বিপ = gyro ঠিক
2. ড্রোন সমতলে রেখে অ্যাপ থেকে **Calibrate ACC** করুন। এটা ছাড়া আর্ম হবে না।
3. আর্ম: থ্রটল নিচে, ড্রোন সমতলে, রিমোট যুক্ত → ARM সুইচ ON → লম্বা বিপ

---

## পরীক্ষা

- `firmware/ESP32_FlightController/tests/`-এ হার্ডওয়্যার টেস্ট স্কেচ: **T01b → T12** ক্রমে চালান, **প্রপেলার খুলে**।
- 110টি হোস্ট ইউনিট টেস্ট ESP32 ছাড়াই PC-তে চলে:

```bash
cd firmware/ESP32_FlightController/host_tests
./run.sh             # g++ -> 110 tests
```

---

## নিরাপত্তা

- বেঞ্চে কাজ, মোটর টেস্ট ও ESC ক্যালিব্রেশনের সময় **সবসময় প্রপেলার খুলে রাখুন**।
- প্রতি ওড়ার আগে ফেইলসেফ পরীক্ষা করুন: মাটিতে ARM → রিমোট বন্ধ → মোটর থেমে যেতে হবে।
- LiPo ব্যাটারি সাবধানে চার্জ ও সংরক্ষণ করুন।
- নিজের দেশের ড্রোন আইন মেনে চলুন (ভারত: Drone Rules 2021, Digital Sky)।

---

**লাইসেন্স:** [MIT](../../LICENSE) · **দায়মুক্তি:** [DISCLAIMER.md](../DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.bn.md)
