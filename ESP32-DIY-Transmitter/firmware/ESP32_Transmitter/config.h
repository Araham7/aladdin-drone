#pragma once
// =====================================================================
//  config.h  -  saare pins aur settings yahan. Sirf yahi file badlo.
// =====================================================================

// ---------------- Joysticks (potentiometer, ADC1 pins) ----------------
#define PIN_THR      34   // Left stick  - up/down
#define PIN_YAW      35   // Left stick  - left/right
#define PIN_PITCH    32   // Right stick - up/down
#define PIN_ROLL     33   // Right stick - left/right

// ---------------- Battery sense ----------------
#define PIN_VBAT     36   // VP, battery(+) -> 100k -> GPIO36 -> 100k -> GND

// ---------------- nRF24L01 PA+LNA (VSPI) ----------------
#define PIN_CE        4
#define PIN_CSN       5
// SCK = 18, MISO = 19, MOSI = 23 (ESP32 default VSPI, code me likhne ki zarurat nahi)

// ---------------- Switches & buttons (other leg -> GND) ----------------
#define PIN_ARM      25   // 2-position toggle
#define PIN_MODE_A   26   // 3-position toggle, end A
#define PIN_MODE_B   27   // 3-position toggle, end B (common -> GND)
#define PIN_BTN1     14   // push button (calibration)
#define PIN_BTN2     13   // push button (spare / AUX4)

// ---------------- Output ----------------
#define PIN_BUZZ     16   // active buzzer via BC547
#define PIN_LED      17   // status LED via 220 ohm

// ---------------- OLED (I2C) ----------------
// SDA = 21, SCL = 22 (ESP32 default Wire pins)
#define HAS_OLED      1   // 0 = display nahi laga
#define OLED_SH1106   1   // 1 = 1.3" SH1106, 0 = 0.96" SSD1306

// ---------------- Radio ----------------
#define RF_CHANNEL    110         // 0..125  (2400 + ch MHz)
#define RF_ADDRESS    "DRN01"     // 5 chars, receiver me bhi same
#define RF_PA_LEVEL   RF24_PA_LOW // bench: LOW, field: RF24_PA_HIGH / RF24_PA_MAX
#define TX_PERIOD_MS  20          // 20 ms = 50 Hz

// ---------------- Sticks ----------------
#define DEADBAND_US   8           // center ke aas-paas +-8 ko 1500 maan lo
#define EMA_ALPHA     0.35f       // smoothing: 1.0 = koi smoothing nahi
#define REV_ROLL      false       // stick ulta chale to true
#define REV_PITCH     false
#define REV_YAW       false
#define REV_THR       false

// ---------------- Battery ----------------
#define HAS_VBAT      1           // 0 = divider nahi laga
#define VBAT_DIVIDER  2.0f        // 100k/100k = 2.0
#define VBAT_LOW_V    3.50f       // 1S cell warning voltage
