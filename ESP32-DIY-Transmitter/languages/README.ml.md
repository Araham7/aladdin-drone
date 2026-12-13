🌐 [🇬🇧 English](../README.md) · [🇮🇳 Hinglish](README.hinglish.md) · [🇮🇳 বাংলা](README.bn.md) · [🇮🇳 हिन्दी](README.hi.md) · [🇮🇳 தமிழ்](README.ta.md) · **🇮🇳 മലയാളം** · [🇨🇳 中文](README.zh.md) · [🇯🇵 日本語](README.ja.md) · [🇷🇺 Русский](README.ru.md) · [🇸🇦 العربية](README.ar.md)

---

# ESP32 DIY Transmitter

**Aladdin ഫ്ലൈറ്റ് കൺട്രോളറിനായുള്ള 8-ചാനൽ 2.4 GHz റിമോട്ട്: ESP32 + nRF24L01 PA+LNA + 2 ഗിംബലുകൾ + OLED.**

![Remote](../images/remote-and-drone.svg)

> 📘 പൂർണ്ണ സാങ്കേതിക ഗൈഡ് (Hinglish, ~820 വരികൾ): [README.hinglish.md](README.hinglish.md). ഈ പേജ് ഒരു ചെറിയ പരിചയം മാത്രമാണ്.

---

## സവിശേഷതകൾ

- 8 ചാനലുകൾ: Roll, Pitch, Yaw, Throttle, ARM, MODE, BTN1, BTN2 (MultiWii ക്രമം, 1000–2000)
- nRF24: 250 kbps, ചാനൽ 110, CRC-16, സെക്കൻഡിൽ 50 പാക്കറ്റുകൾ
- ഡ്രോൺ ബാറ്ററിയും armed / failsafe നിലയും ടെലിമെട്രിയായി തിരികെ വരും
- സ്റ്റിക്ക് കാലിബ്രേഷൻ (min / center / max) ഫ്ലാഷിൽ സേവ് ചെയ്യുന്നു
- സ്റ്റാർട്ടപ്പ് സുരക്ഷ: ARM ഓൺ ആണെങ്കിലോ ത്രോട്ടിൽ മുകളിലാണെങ്കിലോ റേഡിയോ ഓഫ് ആയിരിക്കും
- ലിങ്ക് നഷ്ടപ്പെടുമ്പോഴും റിമോട്ട് ബാറ്ററി കുറയുമ്പോഴും അലാറം
- OLED-ൽ ലിങ്ക് ഗുണനിലവാരം %, ഇത് പ്രത്യേക core-ൽ പ്രവർത്തിക്കുന്നു

---

## ഘടകങ്ങൾ

| ഭാഗം | എണ്ണം |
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

## പിൻ മാപ്പ്

| പ്രവർത്തനം | ESP32 പിൻ |
|---|---|
| Throttle · Yaw · Pitch · Roll | GPIO34 · 35 · 32 · 33 (ADC1) |
| TX battery (100k / 100k) | GPIO36 |
| nRF24 CE · CSN · SCK · MISO · MOSI | GPIO4 · 5 · 18 · 19 · 23 |
| OLED SDA · SCL | GPIO21 · 22 |
| ARM · MODE A · MODE B | GPIO25 · 26 · 27 |
| BTN1 · BTN2 | GPIO14 · 13 |
| Buzzer · LED | GPIO16 · 17 |

![Wiring](../images/wiring-diagram.svg)

സ്റ്റിക്കുകളും ബാറ്ററിയും ADC1 പിനുകളിലാണ് (ADC2 WiFi-യുമായി പ്രവർത്തിക്കില്ല). ബൂട്ട് പിനുകൾ 0, 2, 12, 15, ഫ്ലാഷ് പിനുകൾ 6–11 എന്നിവ ഒഴിച്ചിട്ടിരിക്കുന്നു.

---

## സോഫ്റ്റ്‌വെയർ സജ്ജീകരണം

1. Arduino IDE 2.x + Boards Manager-ൽ **esp32 by Espressif Systems** (3.x)
2. ലൈബ്രറികൾ: **RF24** (TMRh20), **U8g2** (olikraus)
3. Board **ESP32 Dev Module** → `firmware/ESP32_Transmitter/ESP32_Transmitter.ino` തുറക്കുക → Upload. `config.h`, `protocol.h` എന്നിവ അതേ ഫോൾഡറിൽ ഉണ്ടായിരിക്കണം.

---

## ടെസ്റ്റുകൾ

| ടെസ്റ്റ് | എന്ത് പരിശോധിക്കുന്നു |
|---|---|
| `T01` | ഗിംബൽ ADC: 4 സ്റ്റിക്ക് അക്ഷങ്ങളും ഒരറ്റം മുതൽ മറ്റേയറ്റം വരെ സുഗമമായി നീങ്ങുന്നുണ്ടോ |
| `T02` | സ്വിച്ചുകളും ബട്ടണുകളും: ARM, MODE, BTN1/BTN2 നില മാറുന്നുണ്ടോ |
| `T03` | nRF24 പരിശോധന + 2.4 GHz ചാനൽ സ്കാനർ |
| `T04` | I2C വഴി OLED |
| `T05` | റിമോട്ട് ബാറ്ററി വോൾട്ടേജ് |
| `receiver/ESP32_Receiver_Test` | രണ്ടാമത്തെ ESP32 റിസീവറായി: 8 ചാനലുകളും കാണിക്കുകയും ടെലിമെട്രി തിരികെ അയയ്ക്കുകയും ചെയ്യുന്നു |

പ്രധാന ഫേംവെയറിന് മുമ്പ് ഇവ ഈ ക്രമത്തിൽ പ്രവർത്തിപ്പിക്കുക.

---

## സുരക്ഷ

- റിമോട്ട് പരിശോധിക്കുമ്പോൾ ഡ്രോണിൽ നിന്ന് പ്രൊപ്പല്ലറുകൾ അഴിച്ചുമാറ്റുക.
- പവർ ON ചെയ്യുമ്പോൾ ARM സ്വിച്ച് OFF-ഉം ത്രോട്ടിൽ താഴെയും ആയിരിക്കണം.
- `protocol.h` ട്രാൻസ്മിറ്ററിലും ഫ്ലൈറ്റ് കൺട്രോളറിലും ഒന്നുതന്നെ ആയിരിക്കണം.

---

**ലൈസൻസ്:** [MIT](../../LICENSE) · **നിരാകരണം:** [DISCLAIMER.md](../../ESP32-Flight-Controller/DISCLAIMER.md) · [← Aladdin Drone](../../languages/README.ml.md)
