🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · **🇮🇳 বাংলা** · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 DIY Transmitter

**Aladdin ফ্লাইট কন্ট্রোলারের জন্য 8-চ্যানেল 2.4 GHz রিমোট: ESP32 + nRF24L01 PA+LNA + 2টি গিম্বাল + OLED।**

![Remote](../images/remote-and-drone.svg)

> 📘 সম্পূর্ণ টেকনিক্যাল গাইড (Hinglish, ~820 লাইন): [README.hinglish.md](README.hinglish.md)। এই পাতাটি একটি সংক্ষিপ্ত পরিচিতি।

---

## বৈশিষ্ট্য

- 8 চ্যানেল: Roll, Pitch, Yaw, Throttle, ARM, MODE, BTN1, BTN2 (MultiWii ক্রম, 1000–2000)
- nRF24: 250 kbps, চ্যানেল 110, CRC-16, প্রতি সেকেন্ডে 50টি প্যাকেট
- ড্রোনের ব্যাটারি ও armed / failsafe অবস্থা টেলিমেট্রি হয়ে ফিরে আসে
- স্টিক ক্যালিব্রেশন (min / center / max) ফ্ল্যাশে সেভ
- স্টার্টআপ নিরাপত্তা: ARM চালু বা থ্রটল উপরে থাকলে রেডিও বন্ধ থাকে
- লিংক হারালে ও রিমোটের ব্যাটারি কম হলে অ্যালার্ম
- OLED-এ লিংক কোয়ালিটি %, যা আলাদা core-এ চলে

---

## উপকরণ

| যন্ত্রাংশ | সংখ্যা |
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

## পিন ম্যাপ

| কাজ | ESP32 পিন |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

স্টিক ও ব্যাটারি ADC1 পিনে (ADC2 WiFi-এর সঙ্গে কাজ করে না)। বুট পিন 0, 2, 12, 15 ও ফ্ল্যাশ পিন 6–11 খালি রাখা হয়েছে।

---

## সফটওয়্যার সেটআপ

1. Arduino IDE 2.x + Boards Manager-এ **esp32 by Espressif Systems** (3.x)
2. লাইব্রেরি: **RF24** (TMRh20) ও **U8g2** (olikraus)
3. Board **ESP32 Dev Module** → `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` খুলুন → Upload। `config.h` ও `protocol.h` একই ফোল্ডারে রাখুন।

---

## পরীক্ষা

| টেস্ট | কী পরীক্ষা করে |
|---|---|
| `T01` | গিম্বাল ADC: চারটি স্টিক এক প্রান্ত থেকে অন্য প্রান্তে মসৃণভাবে চলে কি না |
| `T02` | সুইচ ও বোতাম: ARM, MODE ও BTN1/BTN2-এর অবস্থা বদলায় কি না |
| `T03` | nRF24 পরীক্ষা + 2.4 GHz চ্যানেল স্ক্যানার |
| `T04` | I2C-তে OLED |
| `T05` | রিমোটের ব্যাটারির ভোল্টেজ |
| `receiver/ESP32_Receiver_Test` | দ্বিতীয় ESP32 রিসিভার হিসেবে: আটটি চ্যানেল দেখায় ও টেলিমেট্রি ফেরত পাঠায় |

মূল ফার্মওয়্যারের আগে এগুলো এই ক্রমে চালান।

---

## নিরাপত্তা

- রিমোট পরীক্ষার সময় ড্রোন থেকে প্রপেলার খুলে রাখুন।
- পাওয়ার ON করার সময় ARM সুইচ OFF ও থ্রটল নিচে থাকতে হবে।
- `protocol.h` ট্রান্সমিটার ও ফ্লাইট কন্ট্রোলারে হুবহু এক হতে হবে।

---

**লাইসেন্স:** [MIT](../../LICENSE) · **দায়মুক্তি:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.bn.md)
