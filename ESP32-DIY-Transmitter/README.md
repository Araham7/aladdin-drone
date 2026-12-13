<!-- langbar -->
🌐 [🇬🇧 English](languages/README.en.md) · **🇮🇳 Hinglish** · [🇮🇳 বাংলা](languages/README.bn.md) · [🇮🇳 हिन्दी](languages/README.hi.md) · [🇮🇳 தமிழ்](languages/README.ta.md) · [🇮🇳 മലയാളം](languages/README.ml.md) · [🇨🇳 中文](languages/README.zh.md) · [🇯🇵 日本語](languages/README.ja.md) · [🇷🇺 Русский](languages/README.ru.md) · [🇸🇦 العربية](languages/README.ar.md)

# ESP32 DIY Drone Transmitter

**ESP32-WROOM-32 DevKit + nRF24L01 PA+LNA + 2 potentiometer gimbals + 1.3" OLED**

Ye apne khud ke ESP32 flight controller (MultiWii logic ka port) ke liye bana hua 8-channel 2.4 GHz remote hai. Isme stick calibration, startup safety, failsafe, link quality aur drone se battery telemetry, sab kuch hai.

![Remote aur drone illustration](images/remote-and-drone.svg)

> Upar wali image ek illustration hai (asli photo nahi). Layout Mode 2 hai: left stick = Throttle + Yaw, right stick = Pitch + Roll.

---

## Table of Contents

1. [Features](#1-features)
2. [System overview](#2-system-overview)
3. [Components required](#3-components-required)
4. [Pin map](#4-pin-map-final)
5. [Wiring](#5-wiring)
6. [Power design](#6-power-design)
7. [Zero PCB par banana](#7-zero-pcb-par-banana)
8. [Software setup](#8-software-setup)
9. [Folder structure](#9-folder-structure)
10. [Testing guide (step by step)](#10-testing-guide-step-by-step)
11. [Firmware kaise kaam karta hai](#11-firmware-kaise-kaam-karta-hai)
12. [Radio protocol](#12-radio-protocol)
13. [OLED screens](#13-oled-screens)
14. [Settings (config.h)](#14-settings-configh)
15. [Troubleshooting](#15-troubleshooting)
16. [Safety rules](#16-safety-rules)
17. [Aage kya (FC integration)](#17-aage-kya-fc-integration)

---

## 1. Features

| Feature | Detail |
|---|---|
| Channels | 8 (Roll, Pitch, Yaw, Throttle, ARM, MODE, BTN1, BTN2) |
| Channel order | MultiWii `rcData` order, values 1000-2000 |
| Radio | nRF24L01 PA+LNA, 250 kbps, channel 110 (2.510 GHz), CRC-16 |
| Update rate | 50 Hz (har 20 ms ek packet) |
| Telemetry | ACK payload ke andar drone battery + status wapas |
| Calibration | Min / center / max har axis ka, flash (NVS) me save |
| Stick processing | 4x oversampling, EMA smoothing, deadband, reverse option |
| Startup safety | ARM ON ya throttle upar ho to radio band + beep |
| Alarms | Link lost (armed hone par), TX battery low |
| Display | 1.3" SH1106 ya 0.96" SSD1306 OLED, alag core par chalta hai |
| Link quality | Har second % me (kitne packets ka ACK aaya) |

---

## 2. System overview

```mermaid
flowchart LR
    subgraph TX["Transmitter (remote)"]
        LS["Left stick<br/>THR + YAW"] --> ADC["ESP32 ADC1<br/>GPIO34/35/32/33"]
        RS["Right stick<br/>PITCH + ROLL"] --> ADC
        SW["ARM / MODE<br/>BTN1 / BTN2"] --> GPIO["ESP32 GPIO<br/>pull-up inputs"]
        ADC --> FW["Firmware<br/>calibrate, map, pack"]
        GPIO --> FW
        FW --> NRF1["nRF24 PA+LNA<br/>SPI"]
        FW --> OLED["OLED I2C"]
        FW --> BZ["Buzzer + LED"]
    end
    NRF1 -- "RcPacket 19 bytes @ 50 Hz" --> NRF2
    NRF2 -- "ACK + Telemetry 4 bytes" --> NRF1
    subgraph DR["Drone"]
        NRF2["nRF24 PA+LNA"] --> FC["ESP32 Flight Controller<br/>rcData[8]"]
        FC --> MIX["PID + Mixer"] --> ESC["4x ESC + motors"]
    end
```

---

## 3. Components required

### 3.1 Transmitter (remote)

| # | Component | Qty | Kyun / Note | Approx price (₹) |
|---|---|---|---|---|
| 1 | ESP32-WROOM-32 DevKit V1 (30-pin) | 1 | Main controller (aapke paas hai) | 350-450 |
| 2 | nRF24L01+ PA+LNA module + SMA antenna | 1 | 2.4 GHz radio, ~1 km tak range | 250-400 |
| 3 | nRF24L01 adapter base board (5V → 3.3V) | 1 | nRF ko saaf 3.3V supply + capacitor | 40-80 |
| 4 | Potentiometer gimbals (RC remote se nikale) | 2 | Sticks (aapke paas hai) | – |
| 5 | 1.3" OLED SH1106 I2C 4-pin (128×64) | 1 | Status screen | 250-350 |
| 6 | Toggle switch 2-position (SPDT) | 1 | ARM | 20-40 |
| 7 | Toggle switch 3-position ON-OFF-ON | 1 | MODE | 30-60 |
| 8 | Tactile push button 12×12 mm | 2 | BTN1 (calibration), BTN2 | 10-20 |
| 9 | Active buzzer 5V | 1 | Warnings | 15-25 |
| 10 | BC547 NPN transistor | 1 | Buzzer driver | 2-5 |
| 11 | LED 5 mm (green) | 1 | Link status | 2 |
| 12 | Resistor 220 Ω | 1 | LED | 1 |
| 13 | Resistor 1 kΩ | 1 | BC547 base | 1 |
| 14 | Resistor 100 kΩ | 2 | Battery voltage divider | 2 |
| 15 | Ceramic capacitor 100 nF (104) | 6 | 4 stick wiper + nRF + spare | 5 |
| 16 | Electrolytic capacitor 100 µF 16V | 1 | nRF power (adapter board na ho to) | 5 |
| 17 | 18650 Li-ion cell + holder | 1 | Battery | 150-250 |
| 18 | TP4056 charger module (USB-C, protection wala) | 1 | Battery charging | 30-50 |
| 19 | MT3608 boost module (5.0V par set) | 1 | 3.7V → 5V for ESP32 VIN | 40-60 |
| 20 | Slide switch SS12D00 | 1 | Main power ON/OFF | 5-10 |
| 21 | Zero PCB (perfboard) ~9×15 cm | 1 | Sab kuch lagane ke liye | 40-60 |
| 22 | Female berg strip 40-pin | 2 | ESP32, nRF, OLED plug-in | 20-30 |
| 23 | Male berg strip 40-pin | 1 | Modules ke pins | 10-15 |
| 24 | JST-XH 4-pin connector set | 2 | Har stick: VCC, GND, sig1, sig2 | 20-40 |
| 25 | JST-XH 2/3-pin connector set | 3 | ARM, MODE switch, battery | 20-30 |
| 26 | Hookup wire, solder, heat-shrink | – | – | – |
| 27 | Enclosure (purane RC remote ka shell / project box / 3D print) | 1 | Body | – |

### 3.2 Drone side (link test ke liye)

| # | Component | Qty | Note |
|---|---|---|---|
| 1 | ESP32-WROOM-32 DevKit | 1 | Drone ka FC wala board |
| 2 | nRF24L01+ PA+LNA + antenna | 1 | Same module |
| 3 | nRF24L01 adapter base board | 1 | Ya alag 3.3V regulator + caps |
| 4 | Resistor 100 kΩ + 22 kΩ | 1 each | Optional: 3S drone battery sense |

### 3.3 Tools

Soldering iron, multimeter (bahut zaroori), wire stripper, small screwdriver (MT3608 ka pot set karne ke liye), hot glue.

> **MT3608 warning:** isko ESP32 se jodne se **pehle** multimeter laga ke output 5.0V par set karo. Naya module aksar 12V+ par set aata hai, seedha jodoge to ESP32 jal jayega.

---

## 4. Pin map (final)

| Function | ESP32 pin | Type | Note |
|---|---|---|---|
| Throttle | GPIO34 | ADC1 input | Left stick up/down |
| Yaw | GPIO35 | ADC1 input | Left stick left/right |
| Pitch | GPIO32 | ADC1 input | Right stick up/down |
| Roll | GPIO33 | ADC1 input | Right stick left/right |
| TX battery | GPIO36 (VP) | ADC1 input | 100k/100k divider |
| nRF CE | GPIO4 | Output | |
| nRF CSN | GPIO5 | Output | |
| nRF SCK | GPIO18 | VSPI | |
| nRF MISO | GPIO19 | VSPI | |
| nRF MOSI | GPIO23 | VSPI | |
| OLED SDA | GPIO21 | I2C | |
| OLED SCL | GPIO22 | I2C | |
| ARM switch | GPIO25 | Input pull-up | LOW = ARM |
| MODE end A | GPIO26 | Input pull-up | LOW = Mode 1 |
| MODE end B | GPIO27 | Input pull-up | LOW = Mode 3 |
| BTN1 | GPIO14 | Input pull-up | Calibration |
| BTN2 | GPIO13 | Input pull-up | Spare / AUX4 |
| Buzzer | GPIO16 | Output | BC547 ke through |
| LED | GPIO17 | Output | 220 Ω ke through |

**Kyun ye pins?**

- Sticks aur battery **ADC1** (32-39) par hain. ADC2 WiFi ke saath kaam nahi karta, aage kabhi WiFi use kiya to dikkat na ho.
- GPIO **34-39 input-only** hain aur inme pull-up nahi hota, isliye inpe sirf analog signal hain, koi switch nahi.
- GPIO **0, 2, 12, 15** boot (strapping) pins hain. Inpe kuch lagaya to board boot nahi hoga ya flash nahi hoga. Isliye khaali hain.
- GPIO **6-11** andar flash chip se jude hain. Kabhi mat chhuna.
- GPIO **1, 3** USB Serial hain (upload aur Serial Monitor).

**Bache hue pins:** GPIO39 (sirf input, analog) aur GPIO2 (onboard LED, boot pin). Inko future ke liye khaali rakha hai.

---

## 5. Wiring

![Wiring diagram](images/wiring-diagram.svg)

> Diagram **30-pin DevKit V1** ka hai. 38-pin board par pins ki jagah alag hoti hai, isliye hamesha **pin ka naam** (D34, D23 ...) dekh ke jodo.

### 5.1 Sticks (har stick se 4 taar: VCC, GND, signal-1, signal-2)

| Stick | Taar | Kahan |
|---|---|---|
| Left | Throttle pot ka wiper | GPIO34 |
| Left | Yaw pot ka wiper | GPIO35 |
| Right | Pitch pot ka wiper | GPIO32 |
| Right | Roll pot ka wiper | GPIO33 |
| Dono | Pot ke ek end (VCC) | **3.3V** (5V kabhi nahi) |
| Dono | Pot ka doosra end (GND) | GND |

Har wiper pin aur GND ke beech **100 nF** capacitor lagao (ESP32 ke paas). Pot ka wiper pehchanne ke liye multimeter se check karo: jis pin ka resistance stick hilane par badle, wahi wiper hai.

### 5.2 nRF24L01 PA+LNA

| nRF pin | Kahan |
|---|---|
| VCC | Adapter board ke through 5V se (ya alag 3.3V regulator) |
| GND | GND |
| CE | GPIO4 |
| CSN | GPIO5 |
| SCK | GPIO18 |
| MOSI | GPIO23 |
| MISO | GPIO19 |
| IRQ | Khaali |

**ESP32 ka 3.3V pin nRF PA+LNA ko mat do.** Transmit karte waqt ye ~115 mA ka jhatka leta hai. Voltage girega aur radio reset hoga ya packets drop honge.

### 5.3 OLED

| OLED pin | Kahan |
|---|---|
| VCC | 3.3V |
| GND | GND |
| SCL | GPIO22 |
| SDA | GPIO21 |

Lagane se pehle module par pin ka order padh lo. Kuch module par GND pehle hota hai, kuch par VCC.

### 5.4 Switches aur buttons

```text
ARM toggle:        GPIO25 ----o/ o---- GND

MODE 3-pos:        GPIO26 ----o
                              \
                    GND  ------o  (common, beech wala pin)
                              /
                   GPIO27 ----o

BTN1:              GPIO14 ----[ push ]---- GND
BTN2:              GPIO13 ----[ push ]---- GND
```

| MODE switch position | GPIO26 | GPIO27 | Channel value |
|---|---|---|---|
| Upar | LOW | HIGH | 1000 (Mode 1) |
| Beech | HIGH | HIGH | 1500 (Mode 2) |
| Neeche | HIGH | LOW | 2000 (Mode 3) |

Resistor ki zarurat nahi hai, code `INPUT_PULLUP` use karta hai.

### 5.5 Buzzer, LED, battery divider

```text
LED:      GPIO17 --[220R]-->|-- GND

Buzzer:   5V ----(+)BUZZER(-)----+
                                 C
          GPIO16 --[1k]--------B  BC547
                                 E
                                 |
                                GND

Battery:  BAT+ --[100k]--+--[100k]-- GND
                         |
                       GPIO36
```

Agar buzzer 3.3V wala chhota hai aur 10 mA se kam leta hai, to BC547 ke bina seedha GPIO16 → buzzer(+) → buzzer(−) → GND bhi chal jayega.

---

## 6. Power design

```mermaid
flowchart TD
    USB["USB-C charger"] --> TP["TP4056<br/>charger + protection"]
    TP --> CELL["18650 Li-ion<br/>3.0 - 4.2 V"]
    CELL --> SWT["Slide switch<br/>main power"]
    SWT --> BOOST["MT3608 boost<br/>set to 5.0 V"]
    SWT --> DIV["100k / 100k divider<br/>to GPIO36"]
    BOOST --> VIN["ESP32 VIN"]
    BOOST --> ADP["nRF adapter board<br/>5V to 3.3V"]
    BOOST --> BUZ["Buzzer +"]
    VIN --> LDO["ESP32 onboard 3.3V LDO"]
    LDO --> POTS["4 stick pots"]
    LDO --> OL["OLED"]
    ADP --> NRF["nRF24 PA+LNA"]
```

**Current budget (andaza):**

| Part | Current |
|---|---|
| ESP32 (WiFi/BT band) | 50-80 mA |
| nRF24 PA+LNA (transmit peaks) | ~115 mA peak, average kam |
| OLED | 10-25 mA |
| 4 pots (5 kΩ) | ~3 mA |
| LED + buzzer | 10-30 mA |
| **Total** | **~150-250 mA @ 5V** |

2500 mAh 18650 cell se lagbhag **5-7 ghante** chalega (boost ki efficiency ~85% maan ke).

Code me battery low warning **3.50 V** par hai. 3.3 V ke neeche cell ko mat chalao.

---

## 7. Zero PCB par banana

| Part | Kaise lagayein |
|---|---|
| ESP32 DevKit | Female berg strip solder karo, board usme plug karo |
| nRF24 + adapter | Adapter board ko female header me lagao, PCB ke kinaare par taaki SMA antenna bahar nikle |
| OLED | 4-pin female header, ya chhote taar se front panel tak |
| TP4056, MT3608 | Male pins solder karke, ya taar se jodo + double-sided tape |
| Resistors, caps, BC547, LED | Seedha PCB par |
| Sticks | JST-XH 4-pin connector (taaki gimbal nikal sako) |
| ARM / MODE switch | Body par lagao, PCB tak JST connector se |

**Layout tips:**

1. ESP32 ko beech me rakho. Antenna wala hissa (board ka upar ka metal can) kisi bhi taar ya ground copper ke upar nahi hona chahiye.
2. nRF module ESP32 ke antenna se thoda door rakho, dono 2.4 GHz par hain.
3. 100 nF capacitor ESP32 ke ADC pins ke bilkul paas lagao, pot ke paas nahi.
4. GND ka ek mota rail (bus) banao aur sab GND usi par lao.
5. Pehle power section bana ke multimeter se 5V aur 3.3V check karo, phir ESP32 lagao.

---

## 8. Software setup

1. **Arduino IDE 2.x** install karo.
2. *File → Preferences → Additional boards manager URLs* me ye daalo:
   `https://espressif.github.io/arduino-esp32/package_esp32_index.json`
3. *Boards Manager* me **"esp32 by Espressif Systems"** install karo (3.x).
4. *Library Manager* se install karo:
   - **RF24** by TMRh20
   - **U8g2** by olikraus
5. Board select: **ESP32 Dev Module**. Upload speed 921600, Serial Monitor 115200.

> Firmware folder me 3 files hain (`.ino`, `config.h`, `protocol.h`). Arduino IDE me `.ino` kholo, baaki do tabs apne aap khul jayenge. Teeno ek hi folder me rehni chahiye.

---

## 9. Folder structure

```text
ESP32-DIY-Transmitter/
├── README.md                          <- ye file
├── images/
│   ├── remote-and-drone.svg           <- illustration
│   └── wiring-diagram.svg             <- poora wiring
├── firmware/
│   └── ESP32_Transmitter/             <- REMOTE ka final firmware
│       ├── ESP32_Transmitter.ino      <- main code
│       ├── config.h                   <- pins + settings (sirf ise badlo)
│       └── protocol.h                 <- packet format (TX/RX dono me same)
├── receiver/
│   └── ESP32_Receiver_Test/           <- DRONE wale ESP32 ke liye test
│       ├── ESP32_Receiver_Test.ino
│       └── protocol.h                 <- same copy
└── tests/                             <- ek-ek part ko alag se test karo
    ├── T01_Gimbal_ADC_Test/
    ├── T02_Switches_Buttons_Test/
    ├── T03_nRF24_Check_Scanner/
    ├── T04_OLED_I2C_Test/
    └── T05_Battery_Voltage_Test/
```

---

## 10. Testing guide (step by step)

**Rule:** ek-ek cheez jodo aur test karo. Sab ek saath jod ke test karoge to galti dhoondhna mushkil hoga.

```mermaid
flowchart TD
    A["Power section<br/>multimeter: 5V, 3.3V"] --> B["T01 Gimbals"]
    B --> C["T02 Switches, buttons, buzzer, LED"]
    C --> D["T03 nRF24 check + scanner<br/>dono ESP32 par"]
    D --> E["T04 OLED"]
    E --> F["T05 Battery voltage"]
    F --> G["Final firmware upload<br/>+ calibration"]
    G --> H["T06 Link test<br/>remote + receiver"]
    H --> I["T07 Failsafe test"]
    I --> J["T08 Range test (bahar)"]
    J --> K["Drone FC se jodna"]
```

### T00 – Power check (bina ESP32 ke)

1. MT3608 ko battery se jodo, multimeter laga ke pot ghuma ke **5.00 V** set karo.
2. nRF adapter board ka output check karo: **3.3 V**.
3. Ab ESP32 lagao, uske 3V3 pin par **3.3 V** aana chahiye.

### T01 – Gimbal ADC test

Sketch: `tests/T01_Gimbal_ADC_Test`

1. Upload karo, Serial Monitor 115200 kholo.
2. Dono sticks ko chaaro taraf poora ghumao.

Expected output:

```text
THR:1834 [ 210-3920] OK  YAW:2010 [ 180-3890] OK  PIT:2045 [ 150-3960] OK  ROL:1990 [ 230-3880] OK
```

**PASS:** har axis ke aage `OK` (range > 2500). Spring wale sticks chhodne par ~1800-2300 par wapas aayein.
**Agar value hil nahi rahi:** wiper galat pin par hai. **Agar 0 ya 4095 par atki hai:** VCC ya GND ka taar wiper ki jagah laga hai.

### T02 – Switches, buttons, buzzer, LED

Sketch: `tests/T02_Switches_Buttons_Test`

1. Upload karte hi buzzer aur LED 2 baar chalenge.
2. Har switch aur button chalao. Har badlav par buzzer "tick" karega aur line print hogi:

```text
ARM:ON   MODE-2    BTN1:up    BTN2:up
ARM:ON   MODE-1    BTN1:up    BTN2:up
```

**PASS:** ARM ON/OFF, MODE-1/2/3, BTN1/BTN2 sab sahi dikhe. BTN2 dabane par LED jale.

### T03 – nRF24 check + channel scanner

Sketch: `tests/T03_nRF24_Check_Scanner` (remote **aur** drone wale ESP32, dono par chalao)

Expected:

```text
PASS: nRF24 mil gaya.
PA+LNA / + variant: YES (nRF24L01+)
... register details ...
Scanning...
(3 line channel number header: 000..125)
---------124664321---------------3586631----------------------2475542---------------------------------------------------------
```

**Scanner kaise padhein:** har column ek channel hai. `-` matlab khaali, number jitna bada utna zyada noise (WiFi). Upar ke example me 100-125 khaali hain, isliye code me **channel 110** rakha hai. Aapke ghar me 110 par noise dikhe to `config.h` me `RF_CHANNEL` badal do (remote aur receiver dono me same).

**FAIL "radio.begin()":** SPI taar (18/19/23/5/4) check karo.
**FAIL "chip connected nahi":** nRF ki 3.3V supply aur capacitor check karo.

### T04 – OLED

Sketch: `tests/T04_OLED_I2C_Test`

Expected Serial:

```text
T04 I2C scan:
  device at 0x3C
```

Screen par "OLED TEST OK" aur ek chalta hua bar dikhna chahiye.

- Scan me kuch nahi mila → SDA/SCL ulte ya VCC/GND galat.
- 0x3C mila par screen kaali/kachra → 0.96" SSD1306 hai to sketch me `OLED_SH1106` ko `0` karo.
- Screen par right side 2 pixel ki patti ya shifted image → SH1106 hai, `OLED_SH1106 1` rakho.

### T05 – Battery voltage

Sketch: `tests/T05_Battery_Voltage_Test`

1. Multimeter se cell ka voltage naapo (jaise 3.95 V).
2. Serial me dekho kya aa raha hai (jaise 3.88 V).
3. Fark ho to: `naya DIVIDER = 2.0 × (3.95 / 3.88) = 2.036`. Ye value `config.h` me `VBAT_DIVIDER` me daalo.

### Final firmware + calibration

1. `firmware/ESP32_Transmitter` upload karo.
2. Pehli baar calibration mode apne aap khulega (OLED par "CALIBRATION 1/2"):
   - Sticks center me chhodo, throttle **poora neeche**, **BTN1** dabao.
   - Dono sticks ko chaaro kono me poora ghumao (2-3 baar), **BTN1** dabao.
   - Lamba beep = saved. 6 chhote beep = range kam (wiring check karo).
3. Dobara calibrate karna ho: **BTN1 dabaye rakh ke power ON** karo.
4. Agar ARM switch ON hai ya throttle upar hai, to OLED par "NOT SAFE" aayega aur beep hoga. ARM OFF aur throttle neeche karo.

### T06 – Link test (remote + drone receiver)

1. Drone wale ESP32 par `receiver/ESP32_Receiver_Test` upload karo, Serial Monitor kholo.
2. Remote ON karo.

Expected receiver output:

```text
--- 50 pkt/s | bad:0 | lost:0 ---
[OK] R:1500 P:1500 Y:1500 T:1000 | ARM:1000 MODE:1500 B1:1000 B2:1000
[OK] R:1500 P:1500 Y:1500 T:1342 | ARM:1000 MODE:1500 B1:1000 B2:1000
```

**PASS:**

- ~50 pkt/s, `bad` aur `lost` 0 ya bahut kam
- Stick hilane par sahi channel badle (right stick right = ROLL badhe, left stick upar = T badhe)
- Remote ke OLED par **LQ 100%** aur LED solid ON

**Direction check:** stick right/upar karne par value **badhni** chahiye. Ulta ho to `config.h` me us axis ka `REV_xxx` ko `true` karo.

### T07 – Failsafe test

1. Link chalte hue remote ka power band karo.
2. Receiver par 0.5 second ke andar:

```text
!!! SIGNAL LOST -> FAILSAFE !!!
[FS] R:1500 P:1500 Y:1500 T:1000 | ARM:1000 ...
```

3. Remote wapas ON karo → `>>> SIGNAL OK <<<`.
4. Ek baar remote par ARM ON karke receiver ka power band karo: remote ka buzzer bajna chahiye (armed + link lost alarm).

**PASS:** failsafe me throttle 1000 aur ARM 1000 ho jaye.

### T08 – Range test (bahar khule me)

1. `config.h` me `RF_PA_LEVEL` ko `RF24_PA_HIGH` karo (dono side), dobara upload karo.
2. Receiver ko laptop ke saath ek jagah rakho, remote le ke door chalo.
3. Remote ke OLED par LQ % dekhte raho.

| LQ % | Matlab |
|---|---|
| 90-100 | Bahut badhiya |
| 70-90 | Theek, udaan ho sakti hai |
| 50-70 | Kinare par, waapas aao |
| < 50 | Khatra, failsafe aa sakta hai |

Antenna hamesha **seedha (vertical)** rakho aur dono antenna ek hi direction me ho.

---

## 11. Firmware kaise kaam karta hai

### 11.1 Startup flow

```mermaid
flowchart TD
    A["Power ON"] --> B["Pins setup<br/>ADC 12-bit, 11 dB"]
    B --> C["OLED task start<br/>(core 0)"]
    C --> D{"BTN1 dabaya hai<br/>ya calibration nahi mili?"}
    D -- Haan --> E["Calibration mode"]
    D -- Nahi --> F["Flash se calibration load"]
    E --> G
    F --> G{"nRF24 mila?"}
    G -- Nahi --> H["NO RADIO screen<br/>lamba beep, ruk jao"]
    G -- Haan --> I["Radio setup<br/>ch 110, 250 kbps, ACK payload"]
    I --> J["Battery check"]
    J --> K{"ARM OFF aur<br/>throttle neeche?"}
    K -- Nahi --> L["NOT SAFE screen + beep"] --> K
    K -- Haan --> M["2 beep, TX READY"]
    M --> N["Main loop 50 Hz"]
```

### 11.2 Main loop (core 1)

```mermaid
flowchart TD
    A["loop()"] --> B{"20 ms ho gaye?"}
    B -- Haan --> C["readSticks()<br/>4x oversample, EMA, map 1000-2000"]
    C --> D["readSwitches()<br/>ARM, MODE, BTN1, BTN2"]
    D --> E["seq++ , CRC banao"]
    E --> F["radio.write()"]
    F --> G{"ACK aaya?"}
    G -- Haan --> H["txOk++, telemetry padho"]
    G -- Nahi --> I["packet lost"]
    H --> J["OLED data update"]
    I --> J
    B -- Nahi --> K
    J --> K{"1 second ho gaya?"}
    K -- Haan --> L["Link % nikalo<br/>battery padho"]
    K -- Nahi --> M
    L --> M["LED + buzzer update"]
    M --> N{"200 ms?"}
    N -- Haan --> O["Serial debug print"]
    N -- Nahi --> A
    O --> A
```

### 11.3 Do core ka use

OLED ko poora screen bhejne me I2C par ~25 ms lagta hai. Agar ye radio wale loop me hota to packets late ho jate. Isliye display alag core par chalta hai.

```mermaid
flowchart LR
    subgraph C1["Core 1 - loop() - time critical"]
        S["Sticks + switches"] --> P["Packet"] --> R["Radio 50 Hz"]
        R --> U["publishUi()"]
    end
    subgraph SH["Shared (portMUX lock)"]
        UI[("UiData<br/>channels, LQ, battery, state")]
    end
    subgraph C0["Core 0 - displayTask"]
        D["Copy UiData"] --> DR["Draw screen"] --> SB["sendBuffer() I2C"] --> W["150 ms wait"] --> D
    end
    U --> UI
    UI --> D
```

### 11.4 Calibration

```mermaid
stateDiagram-v2
    [*] --> Step1: BTN1 hold at boot / no saved cal
    Step1: CAL 1/2 - sticks center, throttle down
    Step1 --> Step2: BTN1 click (center save)
    Step2: CAL 2/2 - sab kono me ghumao (min/max record)
    Step2 --> Check: BTN1 click
    Check --> Saved: har axis range > 1000
    Check --> Failed: range kam
    Failed --> Step1: 6 beep, dobara
    Saved --> [*]: flash (NVS) me save + lamba beep
```

### 11.5 Stick value ka hisaab

Har axis ke 3 point yaad rakhe jaate hain: `min`, `center`, `max` (ADC 0-4095 me).

Roll / Pitch / Yaw (center wale sticks):

```text
raw >= center :  out = 1500 + 500 × (raw − center) / (max − center)
raw <  center :  out = 1500 − 500 × (center − raw) / (center − min)
```

Throttle (center nahi hota):

```text
out = 1000 + 1000 × (raw − min) / (max − min)
```

Phir:

1. `constrain(1000, 2000)`
2. Reverse ho to `out = 3000 − out`
3. Deadband: center ke ±8 ke andar ho to 1500

Center ke dono taraf alag hisaab isliye hai kyunki asli pot ka center exact beech me nahi hota. Isse stick chhodne par hamesha 1500 hi aata hai.

**Smoothing (EMA):** `filt = filt + 0.35 × (naya − filt)`. Isse ADC ka noise (jitter) kam hota hai, aur 50 Hz par stick ka response fir bhi tez rehta hai.

---

## 12. Radio protocol

### 12.1 RcPacket (TX → RX, 19 bytes)

| Byte | Field | Detail |
|---|---|---|
| 0 | `seq` | Har packet me +1, receiver lost packets ginta hai |
| 1-2 | `ch[0]` ROLL | uint16, little-endian, 1000-2000 |
| 3-4 | `ch[1]` PITCH | |
| 5-6 | `ch[2]` YAW | |
| 7-8 | `ch[3]` THROTTLE | |
| 9-10 | `ch[4]` AUX1 ARM | 1000 / 2000 |
| 11-12 | `ch[5]` AUX2 MODE | 1000 / 1500 / 2000 |
| 13-14 | `ch[6]` AUX3 BTN1 | 1000 / 2000 |
| 15-16 | `ch[7]` AUX4 BTN2 | 1000 / 2000 |
| 17 | `flags` | bit0 ARM, bit1 TX battery low |
| 18 | `crc` | Byte 0-17 ka XOR |

### 12.2 Telemetry (RX → TX, ACK payload ke andar, 4 bytes)

| Byte | Field | Detail |
|---|---|---|
| 0 | `lastSeq` | Last mila hua packet number |
| 1-2 | `vbat_mV` | Drone battery (mV), 0 = abhi nahi napa |
| 3 | `status` | bit0 armed, bit1 failsafe hua tha |

### 12.3 Safety layers

Packet 3 jagah check hota hai:

1. **nRF ka CRC-16** (hardware): kharab packet radio hi phenk deta hai.
2. **Size check:** exactly 19 bytes nahi to reject.
3. **XOR checksum + range check** (software): har channel 900-2100 ke beech hona chahiye.

### 12.4 Ek packet ka safar

```mermaid
sequenceDiagram
    participant TX as Remote ESP32
    participant N1 as nRF (TX)
    participant N2 as nRF (Drone)
    participant RX as Drone ESP32

    Note over RX,N2: Pehle se ACK payload (telemetry) load hai
    TX->>N1: radio.write(RcPacket 19 B)
    N1->>N2: 2.4 GHz packet (CRC-16)
    N2-->>N1: Auto ACK + Telemetry 4 B
    N1-->>TX: write() = true, telemetry available
    N2->>RX: available()
    RX->>RX: size + CRC + range check
    RX->>RX: rc[] update, lastRx = now
    RX->>N2: writeAckPayload(next telemetry)
    Note over TX,RX: Har 20 ms yahi repeat (50 Hz)
```

### 12.5 Failsafe (receiver side)

```mermaid
stateDiagram-v2
    [*] --> Waiting: power ON (rc = safe values)
    Waiting --> Linked: valid packet
    Linked --> Linked: valid packet har 20 ms
    Linked --> Failsafe: 500 ms tak koi valid packet nahi
    Failsafe --> Linked: valid packet wapas
    note right of Failsafe
        ROLL/PITCH/YAW = 1500
        THROTTLE = 1000
        ARM = 1000 (disarm)
    end note
```

> Asli drone me failsafe aane par seedha motor band karna (disarm) sabse safe hai jab drone neeche ho. Udte hue drone ke liye baad me "slowly land" failsafe FC me add karenge.

---

## 13. OLED screens

```text
RUN screen (128 x 64):
+------------------------------------------+
| [SAFE]   M2                     LQ 100%  |
| +------+                       +------+  |
| |      |  T 1000               |      |  |
| |  .   |  Y 1500               |  .   |  |
| |      |  P 1500               |      |  |
| |o     |  R 1500               |      |  |
| +------+                       +------+  |
| TX3.95V                        DR11.80V  |
+------------------------------------------+
 left box = yaw (x) / throttle (y)
 right box = roll (x) / pitch (y)
```

| Screen | Kab aati hai |
|---|---|
| DIY TRANSMITTER / starting | Boot |
| CALIBRATION 1/2 | Sticks center + throttle down karke BTN1 |
| CALIBRATION 2/2 | Sticks ghumao, phir BTN1 |
| CAL FAILED | Range kam mili |
| !! NOT SAFE !! | ARM ON ya throttle upar (startup par) |
| nRF24 NOT FOUND | Radio nahi mila |
| RUN | Normal chalte waqt |

RUN screen par: `ARMED` ulte (white box) me dikhta hai. `NO LINK` = ACK nahi aa raha. `TX3.40V!` = remote ki battery low. `DR --` = drone battery abhi nahi aa rahi.

---

## 14. Settings (config.h)

| Setting | Default | Kab badlein |
|---|---|---|
| `RF_CHANNEL` | 110 | Scanner me noise dikhe (TX aur RX dono me same) |
| `RF_ADDRESS` | "DRN01" | Ek se zyada drone/remote ho to har jodi ka alag |
| `RF_PA_LEVEL` | `RF24_PA_LOW` | Bahar udaane ke liye `RF24_PA_HIGH` / `RF24_PA_MAX` |
| `TX_PERIOD_MS` | 20 | 10 = 100 Hz (zyada tez, link thoda kamzor) |
| `DEADBAND_US` | 8 | Stick chhodne par value hilti rahe to badhao |
| `EMA_ALPHA` | 0.35 | Kam = zyada smooth, zyada = tez response |
| `REV_ROLL` ... `REV_THR` | false | Stick ulta chale to true |
| `HAS_OLED` | 1 | Display nahi laga to 0 |
| `OLED_SH1106` | 1 | 0.96" SSD1306 hai to 0 |
| `HAS_VBAT` | 1 | Divider nahi laga to 0 |
| `VBAT_DIVIDER` | 2.0 | T05 ke baad calibrate karke |
| `VBAT_LOW_V` | 3.50 | Warning voltage |

---

## 15. Troubleshooting

| Problem | Wajah | Hal |
|---|---|---|
| Upload nahi ho raha | Boot pin par kuch laga, ya driver nahi | GPIO 0/2/12/15 khaali rakho. CP2102/CH340 driver install karo. Upload ke time BOOT button dabao |
| `nRF24 NOT FOUND` | SPI taar ya power | 18/19/23/5/4 check. Adapter board use karo |
| Link % 30-70 table par hi | PA+LNA bahut paas me saturate | `RF24_PA_LOW` rakho, modules 1-2 m door rakho |
| Link kabhi-kabhi toot ta hai | Power noise | nRF ke VCC-GND par 100 µF + 100 nF, mota GND |
| Bahar range kam | PA level LOW, antenna tedha | `RF24_PA_HIGH`, antenna vertical, metal se door |
| Stick chhodne par 1500 nahi aata | Calibration purani | BTN1 hold karke boot, dobara calibrate |
| Value hilti rehti hai (jitter) | ADC noise | 100 nF wiper-GND, `DEADBAND_US` badhao, `EMA_ALPHA` kam karo |
| Ek axis ulta | Pot ulta laga | `config.h` me `REV_xxx = true` |
| Do axis aapas me badle hue | Wiper galat pin par | Taar swap karo (THR 34, YAW 35, PIT 32, ROL 33) |
| OLED kaala | Address/driver | T04 chalao, SH1106 vs SSD1306 setting |
| ESP32 baar-baar reset (brownout) | Supply kamzor | Boost 5.0V, battery charge, mota taar |
| Receiver `bad` count badh raha | protocol.h alag-alag | Dono folders me exact same `protocol.h` |
| Hamesha "NOT SAFE" | ARM switch ulta laga, ya throttle cal galat | T02 se ARM check, dobara calibrate |

---

## 16. Safety rules

1. **Testing ke time propellers hamesha utaar ke rakho.** Sirf test stand par ya dhaage se baandh ke propeller lagao.
2. Remote pehle ON, drone baad me. Band karte waqt drone pehle, remote baad me.
3. Startup safety kabhi disable mat karna (ARM OFF + throttle down check).
4. Har flight se pehle T07 failsafe test 10 second me kar lo: remote band karo, motor ruk jaane chahiye.
5. LQ 70% se kam ho to wapas aao.
6. Li-ion cell ko 3.3 V se neeche mat jaane do aur charging ke time paas raho.
7. Bharat me Digital Sky airspace map ke hisaab se red zone me udaana mana hai aur yellow zone me bina permission nahi. Udaane se pehle zone map check karo.

---

## 17. Aage kya (FC integration)

Receiver test ka code seedha flight controller me `rx_nrf24.cpp` ban jayega:

```mermaid
flowchart LR
    A["rx_nrf24.cpp<br/>packet read + failsafe"] --> B["rcData[8]<br/>(MultiWii order)"]
    B --> C["ARM logic<br/>AUX1 > 1500 + throttle < 1100"]
    B --> D["Mode select<br/>AUX2: Acro / Angle / Horizon"]
    B --> E["PID setpoints<br/>roll, pitch, yaw rate"]
    E --> F["Mixer (QUAD-X)"]
    C --> F
    F --> G["4x ESC"]
    A -. "ACK telemetry" .-> H["Drone battery, armed, failsafe"]
```

MultiWii me channels aise map honge:

| Our channel | MultiWii `rcData[]` | Use |
|---|---|---|
| `ch[0]` ROLL | `ROLL` | Roll setpoint |
| `ch[1]` PITCH | `PITCH` | Pitch setpoint |
| `ch[2]` YAW | `YAW` | Yaw rate setpoint |
| `ch[3]` THROTTLE | `THROTTLE` | Collective |
| `ch[4]` AUX1 | `AUX1` | ARM |
| `ch[5]` AUX2 | `AUX2` | Flight mode |
| `ch[6]` AUX3 | `AUX3` | Spare (beeper / calibration) |
| `ch[7]` AUX4 | `AUX4` | Spare |

**Next steps:**

1. Drone ka ESP32: IMU (ICM-20948 SPI, backup MPU6050) padhna aur angle nikalna.
2. Receiver code ko FC ke andar task ke roop me lagana.
3. ESC calibration aur motor output (LEDC / DShot).
4. PID + mixer test stand par.
5. Pehli hover.

---

*Version 1.1 — ESP32 DIY Transmitter. Sab code Arduino IDE (ESP32 core 3.x) ke liye.*
