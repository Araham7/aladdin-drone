🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · **🇮🇳 हिन्दी** · [🇮🇳 தமிழ்](README.ta.md) · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 DIY Transmitter

**Aladdin फ़्लाइट कंट्रोलर के लिए 8-चैनल 2.4 GHz रिमोट: ESP32 + nRF24L01 PA+LNA + 2 गिम्बल + OLED।**

![Remote](../images/remote-and-drone.svg)

> 📘 पूरी तकनीकी गाइड (Hinglish, ~820 लाइन): [README.hinglish.md](README.hinglish.md)। यह पेज एक छोटा परिचय है।

---

## खूबियाँ

- 8 चैनल: Roll, Pitch, Yaw, Throttle, ARM, MODE, BTN1, BTN2 (MultiWii क्रम, 1000–2000)
- nRF24: 250 kbps, चैनल 110, CRC-16, हर सेकंड 50 पैकेट
- ड्रोन की बैटरी और armed / failsafe स्थिति टेलीमेट्री में वापस आती है
- स्टिक कैलिब्रेशन (min / center / max) फ़्लैश में सेव
- स्टार्टअप सुरक्षा: ARM चालू या थ्रॉटल ऊपर हो तो रेडियो बंद रहता है
- लिंक टूटने और रिमोट की बैटरी कम होने पर अलार्म
- OLED पर लिंक क्वालिटी %, जो अलग core पर चलता है

---

## पुर्ज़े

| पार्ट | संख्या |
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

## पिन मैप

| काम | ESP32 पिन |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

स्टिक और बैटरी ADC1 पिन पर हैं (ADC2 WiFi के साथ काम नहीं करता)। बूट पिन 0, 2, 12, 15 और फ़्लैश पिन 6–11 खाली छोड़े गए हैं।

---

## सॉफ़्टवेयर सेटअप

1. Arduino IDE 2.x + Boards Manager में **esp32 by Espressif Systems** (3.x)
2. लाइब्रेरी: **RF24** (TMRh20) और **U8g2** (olikraus)
3. Board **ESP32 Dev Module** → `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` खोलें → Upload। `config.h` और `protocol.h` उसी फ़ोल्डर में रहें।

---

## टेस्ट

| टेस्ट | क्या जाँचता है |
|---|---|
| `T01` | गिम्बल ADC: चारों स्टिक एक सिरे से दूसरे सिरे तक आराम से चलें |
| `T02` | स्विच और बटन: ARM, MODE और BTN1/BTN2 की स्थिति बदले |
| `T03` | nRF24 जाँच + 2.4 GHz चैनल स्कैनर |
| `T04` | I2C पर OLED |
| `T05` | रिमोट की बैटरी वोल्टेज |
| `receiver/ESP32_Receiver_Test` | दूसरा ESP32 रिसीवर बनकर: आठों चैनल दिखाए और टेलीमेट्री वापस भेजे |

मुख्य फ़र्मवेयर से पहले इन्हें इसी क्रम में चलाएँ।

---

## सुरक्षा

- रिमोट टेस्ट करते समय ड्रोन से प्रोपेलर उतार दें।
- पावर ON करते समय ARM स्विच OFF और थ्रॉटल नीचे होना चाहिए।
- `protocol.h` ट्रांसमीटर और फ़्लाइट कंट्रोलर में बिल्कुल एक जैसी होनी चाहिए।

---

**लाइसेंस:** [MIT](../../LICENSE) · **अस्वीकरण:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.hi.md)
