🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · **🇮🇳 தமிழ்** · [🇮🇳 മലയാളം](README.ml.md) · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 DIY Transmitter

**Aladdin ஃப்ளைட் கன்ட்ரோலருக்கான 8-சேனல் 2.4 GHz ரிமோட்: ESP32 + nRF24L01 PA+LNA + 2 கிம்பல்கள் + OLED.**

![Remote](../images/remote-and-drone.svg)

> 📘 முழு தொழில்நுட்ப வழிகாட்டி (Hinglish, ~820 வரிகள்): [README.hinglish.md](README.hinglish.md). இந்தப் பக்கம் ஒரு சுருக்கமான அறிமுகம்.

---

## அம்சங்கள்

- 8 சேனல்கள்: Roll, Pitch, Yaw, Throttle, ARM, MODE, BTN1, BTN2 (MultiWii வரிசை, 1000–2000)
- nRF24: 250 kbps, சேனல் 110, CRC-16, வினாடிக்கு 50 பாக்கெட்டுகள்
- ட்ரோன் பேட்டரி மற்றும் armed / failsafe நிலை டெலிமெட்ரியாக திரும்பி வரும்
- ஸ்டிக் கேலிப்ரேஷன் (min / center / max) ஃப்ளாஷில் சேமிக்கப்படும்
- தொடக்கப் பாதுகாப்பு: ARM ஆன் அல்லது த்ராட்டில் மேலே இருந்தால் ரேடியோ அணைந்திருக்கும்
- லிங்க் துண்டிப்பு மற்றும் ரிமோட் பேட்டரி குறைவுக்கு அலாரம்
- OLED-இல் லிங்க் தரம் %, இது தனி core-இல் இயங்கும்

---

## பாகங்கள்

| பாகம் | எண்ணிக்கை |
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

## பின் மேப்

| செயல்பாடு | ESP32 பின் |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

ஸ்டிக்குகள் மற்றும் பேட்டரி ADC1 பின்களில் உள்ளன (ADC2 WiFi-உடன் வேலை செய்யாது). பூட் பின்கள் 0, 2, 12, 15 மற்றும் ஃப்ளாஷ் பின்கள் 6–11 காலியாக விடப்பட்டுள்ளன.

---

## மென்பொருள் அமைப்பு

1. Arduino IDE 2.x + Boards Manager-இல் **esp32 by Espressif Systems** (3.x)
2. லைப்ரரிகள்: **RF24** (TMRh20) மற்றும் **U8g2** (olikraus)
3. Board **ESP32 Dev Module** → `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` திறந்து → Upload. `config.h` மற்றும் `protocol.h` அதே ஃபோல்டரில் இருக்க வேண்டும்.

---

## சோதனைகள்

| டெஸ்ட் | என்ன சோதிக்கிறது |
|---|---|
| `T01` | கிம்பல் ADC: 4 ஸ்டிக் அச்சுகளும் ஒரு முனையிலிருந்து மறு முனை வரை சீராக நகர்கிறதா |
| `T02` | சுவிட்சுகள் மற்றும் பட்டன்கள்: ARM, MODE மற்றும் BTN1/BTN2 நிலை மாறுகிறதா |
| `T03` | nRF24 சோதனை + 2.4 GHz சேனல் ஸ்கேனர் |
| `T04` | I2C வழியாக OLED |
| `T05` | ரிமோட் பேட்டரி மின்னழுத்தம் |
| `receiver/ESP32_Receiver_Test` | இரண்டாவது ESP32 ரிசீவராக: 8 சேனல்களையும் காட்டி டெலிமெட்ரியைத் திருப்பி அனுப்பும் |

முக்கிய ஃபர்ம்வேருக்கு முன் இவற்றை இந்த வரிசையில் இயக்கவும்.

---

## பாதுகாப்பு

- ரிமோட்டைச் சோதிக்கும்போது ட்ரோனிலிருந்து ப்ரொப்பல்லர்களைக் கழற்றவும்.
- பவர் ON செய்யும்போது ARM சுவிட்ச் OFF மற்றும் த்ராட்டில் கீழே இருக்க வேண்டும்.
- `protocol.h` டிரான்ஸ்மிட்டர் மற்றும் ஃப்ளைட் கன்ட்ரோலரில் ஒன்றாகவே இருக்க வேண்டும்.

---

**உரிமம்:** [MIT](../../LICENSE) · **பொறுப்புத் துறப்பு:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ta.md)
