/*
 * =====================================================================
 *  ESP32 DIY Drone Transmitter  v1.1
 *  ESP32-WROOM-32 DevKit + nRF24L01 PA+LNA + 2 pot gimbals + OLED
 * =====================================================================
 *  Left stick  : Throttle (GPIO34) + Yaw  (GPIO35)      -> Mode 2
 *  Right stick : Pitch    (GPIO32) + Roll (GPIO33)
 *
 *  Core 1 (Arduino loop) : sticks -> packet -> radio, 50 Hz  (time critical)
 *  Core 0 (displayTask)  : OLED draw, 6-7 Hz (slow I2C, radio ko nahi rokta)
 *
 *  Libraries (Library Manager):
 *    - "RF24"  by TMRh20
 *    - "U8g2"  by olikraus
 *
 *  CALIBRATION: BTN1 dabaye rakh ke power ON  (pehli baar apne aap)
 *    Step 1: sticks center, throttle poora NEECHE  -> BTN1
 *    Step 2: dono sticks chaaro taraf poora ghumao  -> BTN1
 * =====================================================================
 */

#include <SPI.h>
#include <RF24.h>
#include <Preferences.h>
#include "config.h"
#include "protocol.h"

#if HAS_OLED
  #include <Wire.h>
  #include <U8g2lib.h>
  #if OLED_SH1106
    U8G2_SH1106_128X64_NONAME_F_HW_I2C  u8g2(U8G2_R0, U8X8_PIN_NONE);
  #else
    U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
  #endif
#endif

// ---------------- Axis tables (index = CH_ROLL..CH_THR) ----------------
const uint8_t AXIS_PIN[4]  = { PIN_ROLL, PIN_PITCH, PIN_YAW, PIN_THR };
const char*   AXIS_NAME[4] = { "ROL", "PIT", "YAW", "THR" };
const bool    AXIS_REV[4]  = { REV_ROLL, REV_PITCH, REV_YAW, REV_THR };

// ---------------- Calibration storage ----------------
struct Calib {
  uint32_t magic;
  uint16_t mn[4], ct[4], mx[4];
};
const uint32_t CAL_MAGIC = 0xCA1B0001;

// ---------------- UI state shared with display task ----------------
enum UiState : uint8_t { UI_BOOT, UI_CAL1, UI_CAL2, UI_CAL_FAIL, UI_UNSAFE, UI_NO_RADIO, UI_RUN };

struct UiData {
  UiState  state;
  uint16_t ch[CH_COUNT];
  uint8_t  linkPct;
  bool     linkOk;
  float    txV;
  uint16_t droneMv;
  uint8_t  droneStatus;
  bool     txLow;
};

RF24          radio(PIN_CE, PIN_CSN);
Preferences   prefs;
Calib         cal;
RcPacket      pkt;
Telemetry     tel;
UiData        ui;
portMUX_TYPE  uiMux = portMUX_INITIALIZER_UNLOCKED;

const uint8_t RF_ADDR[6] = RF_ADDRESS;
float    filt[4];
uint32_t lastTx = 0, lastAck = 0, lastPrint = 0, lastSec = 0;
uint16_t txOk = 0, txTotal = 0;
uint8_t  linkPct = 0;
float    txVbat = 0;
bool     txBattLow = false;

// =====================================================================
//  Helpers
// =====================================================================
int readRaw(uint8_t pin, int samples = 4) {
  long s = 0;
  for (int i = 0; i < samples; i++) s += analogRead(pin);
  return s / samples;
}

bool pressed(uint8_t pin) { return digitalRead(pin) == LOW; }

void beep(int times, int onMs = 80, int offMs = 80) {
  for (int i = 0; i < times; i++) {
    digitalWrite(PIN_BUZZ, HIGH); delay(onMs);
    digitalWrite(PIN_BUZZ, LOW);  delay(offMs);
  }
}

void waitButtonClick(uint8_t pin) {
  while (!pressed(pin)) delay(5);
  delay(30);
  while (pressed(pin)) delay(5);
  delay(30);
  beep(1, 40);
}

void setUiState(UiState s) {
  portENTER_CRITICAL(&uiMux);
  ui.state = s;
  portEXIT_CRITICAL(&uiMux);
}

void publishUi() {
  portENTER_CRITICAL(&uiMux);
  memcpy(ui.ch, pkt.ch, sizeof(ui.ch));
  ui.linkPct     = linkPct;
  ui.linkOk      = (millis() - lastAck) < 300;
  ui.txV         = txVbat;
  ui.droneMv     = tel.vbat_mV;
  ui.droneStatus = tel.status;
  ui.txLow       = txBattLow;
  portEXIT_CRITICAL(&uiMux);
}

// =====================================================================
//  OLED (runs on core 0)
// =====================================================================
#if HAS_OLED
void drawStick(int x0, int y0, int sz, uint16_t xv, uint16_t yv) {
  u8g2.drawFrame(x0, y0, sz, sz);
  u8g2.drawPixel(x0 + sz / 2, y0 + sz / 2);
  int px = x0 + 1 + (long)(xv - 1000) * (sz - 3) / 1000;
  int py = y0 + sz - 2 - (long)(yv - 1000) * (sz - 3) / 1000;
  u8g2.drawDisc(px, py, 2);
}

void drawCentered(int y, const char* s) {
  u8g2.drawStr((128 - u8g2.getStrWidth(s)) / 2, y, s);
}

void displayTask(void*) {
  Wire.begin(21, 22);
  u8g2.setBusClock(400000);
  u8g2.begin();
  char buf[24];

  for (;;) {
    UiData d;
    portENTER_CRITICAL(&uiMux);
    d = ui;
    portEXIT_CRITICAL(&uiMux);

    u8g2.clearBuffer();
    u8g2.setFont(u8g2_font_6x10_tf);

    switch (d.state) {
      case UI_BOOT:
        drawCentered(28, "DIY TRANSMITTER");
        drawCentered(42, "starting...");
        break;
      case UI_CAL1:
        drawCentered(12, "CALIBRATION 1/2");
        drawCentered(30, "Sticks CENTER");
        drawCentered(42, "Throttle DOWN");
        drawCentered(58, "press BTN1");
        break;
      case UI_CAL2:
        drawCentered(12, "CALIBRATION 2/2");
        drawCentered(30, "Move sticks to");
        drawCentered(42, "all corners");
        drawCentered(58, "press BTN1");
        break;
      case UI_CAL_FAIL:
        drawCentered(28, "CAL FAILED!");
        drawCentered(42, "check wiring");
        break;
      case UI_UNSAFE:
        drawCentered(14, "!! NOT SAFE !!");
        drawCentered(32, "ARM switch OFF");
        drawCentered(44, "Throttle DOWN");
        break;
      case UI_NO_RADIO:
        drawCentered(28, "nRF24 NOT FOUND");
        drawCentered(42, "check wiring/3.3V");
        break;
      case UI_RUN: {
        bool armed = d.ch[CH_AUX1] > 1500;
        // Top bar
        if (armed) {
          u8g2.drawBox(0, 0, 42, 11);
          u8g2.setDrawColor(0); u8g2.drawStr(3, 9, "ARMED"); u8g2.setDrawColor(1);
        } else {
          u8g2.drawFrame(0, 0, 42, 11);
          u8g2.drawStr(6, 9, "SAFE");
        }
        int mode = d.ch[CH_AUX2] < 1250 ? 1 : (d.ch[CH_AUX2] > 1750 ? 3 : 2);
        snprintf(buf, sizeof(buf), "M%d", mode);
        u8g2.drawStr(48, 9, buf);
        if (d.linkOk) snprintf(buf, sizeof(buf), "LQ %3u%%", d.linkPct);
        else          snprintf(buf, sizeof(buf), "NO LINK");
        u8g2.drawStr(128 - u8g2.getStrWidth(buf), 9, buf);

        // Stick boxes: left = yaw/throttle, right = roll/pitch
        drawStick(2, 14, 36, d.ch[CH_YAW], d.ch[CH_THR]);
        drawStick(90, 14, 36, d.ch[CH_ROLL], d.ch[CH_PITCH]);

        // Middle numbers
        u8g2.setFont(u8g2_font_5x7_tf);
        snprintf(buf, sizeof(buf), "T %4u", d.ch[CH_THR]);   u8g2.drawStr(46, 21, buf);
        snprintf(buf, sizeof(buf), "Y %4u", d.ch[CH_YAW]);   u8g2.drawStr(46, 30, buf);
        snprintf(buf, sizeof(buf), "P %4u", d.ch[CH_PITCH]); u8g2.drawStr(46, 39, buf);
        snprintf(buf, sizeof(buf), "R %4u", d.ch[CH_ROLL]);  u8g2.drawStr(46, 48, buf);

        // Bottom: batteries
        u8g2.setFont(u8g2_font_6x10_tf);
        if (HAS_VBAT) snprintf(buf, sizeof(buf), "TX%.2fV%s", d.txV, d.txLow ? "!" : "");
        else          snprintf(buf, sizeof(buf), "TX --");
        u8g2.drawStr(0, 63, buf);
        if (d.linkOk && d.droneMv) snprintf(buf, sizeof(buf), "DR%.2fV", d.droneMv / 1000.0f);
        else                       snprintf(buf, sizeof(buf), "DR --");
        u8g2.drawStr(128 - u8g2.getStrWidth(buf), 63, buf);
        break;
      }
    }
    u8g2.sendBuffer();
    vTaskDelay(pdMS_TO_TICKS(150));
  }
}
#endif

// =====================================================================
//  Calibration
// =====================================================================
bool loadCalib() {
  prefs.begin("tx", true);
  size_t n = prefs.getBytes("cal", &cal, sizeof(cal));
  prefs.end();
  return n == sizeof(cal) && cal.magic == CAL_MAGIC;
}

void saveCalib() {
  cal.magic = CAL_MAGIC;
  prefs.begin("tx", false);
  prefs.putBytes("cal", &cal, sizeof(cal));
  prefs.end();
}

void runCalibration() {
  while (true) {
    setUiState(UI_CAL1);
    beep(3, 60, 60);
    Serial.println("\n=== CALIBRATION ===");
    Serial.println("1) Sticks center me chhodo, THROTTLE poora NEECHE. Phir BTN1 dabao.");
    waitButtonClick(PIN_BTN1);

    for (int i = 0; i < 4; i++) {
      cal.ct[i] = readRaw(AXIS_PIN[i], 64);
      cal.mn[i] = cal.mx[i] = cal.ct[i];
    }

    setUiState(UI_CAL2);
    Serial.println("2) Dono sticks chaaro taraf POORA ghumao (2-3 baar). Phir BTN1 dabao.");
    while (!pressed(PIN_BTN1)) {
      for (int i = 0; i < 4; i++) {
        int r = readRaw(AXIS_PIN[i]);
        if (r < cal.mn[i]) cal.mn[i] = r;
        if (r > cal.mx[i]) cal.mx[i] = r;
      }
      delay(5);
    }
    delay(30); while (pressed(PIN_BTN1)) delay(5);

    // Throttle me spring center nahi hota -> range ka beech
    cal.ct[CH_THR] = (cal.mn[CH_THR] + cal.mx[CH_THR]) / 2;

    bool ok = true;
    for (int i = 0; i < 4; i++) {
      Serial.printf("  %s  min:%4d  center:%4d  max:%4d\n",
                    AXIS_NAME[i], cal.mn[i], cal.ct[i], cal.mx[i]);
      if (cal.mx[i] - cal.mn[i] < 1000) ok = false;
    }
    if (ok) {
      saveCalib();
      Serial.println("Calibration SAVED.");
      beep(1, 400);
      return;
    }
    setUiState(UI_CAL_FAIL);
    Serial.println("Range bahut kam hai (wiring/pot check karo). Dobara...");
    beep(6, 40, 40);
    delay(1500);
  }
}

// =====================================================================
//  Sticks & switches
// =====================================================================
uint16_t mapAxis(int i, float raw) {
  float out;
  if (i == CH_THR) {
    out = 1000.0f + 1000.0f * (raw - cal.mn[i]) / max(1, cal.mx[i] - cal.mn[i]);
  } else if (raw >= cal.ct[i]) {
    out = 1500.0f + 500.0f * (raw - cal.ct[i]) / max(1, cal.mx[i] - cal.ct[i]);
  } else {
    out = 1500.0f - 500.0f * (cal.ct[i] - raw) / max(1, cal.ct[i] - cal.mn[i]);
  }
  out = constrain(out, 1000.0f, 2000.0f);
  if (AXIS_REV[i]) out = 3000.0f - out;
  if (i != CH_THR && fabsf(out - 1500.0f) < DEADBAND_US) out = 1500.0f;
  return (uint16_t)(out + 0.5f);
}

void readSticks() {
  for (int i = 0; i < 4; i++) {
    filt[i] += (readRaw(AXIS_PIN[i]) - filt[i]) * EMA_ALPHA;
    pkt.ch[i] = mapAxis(i, filt[i]);
  }
}

void readSwitches() {
  bool arm = pressed(PIN_ARM);
  pkt.ch[CH_AUX1] = arm ? 2000 : 1000;

  if (pressed(PIN_MODE_A))      pkt.ch[CH_AUX2] = 1000;
  else if (pressed(PIN_MODE_B)) pkt.ch[CH_AUX2] = 2000;
  else                          pkt.ch[CH_AUX2] = 1500;

  pkt.ch[CH_AUX3] = pressed(PIN_BTN1) ? 2000 : 1000;
  pkt.ch[CH_AUX4] = pressed(PIN_BTN2) ? 2000 : 1000;

  pkt.flags = (arm ? FLAG_ARM : 0) | (txBattLow ? FLAG_TX_LOW : 0);
}

void checkBattery() {
#if HAS_VBAT
  txVbat = analogReadMilliVolts(PIN_VBAT) * VBAT_DIVIDER / 1000.0f;
  txBattLow = txVbat > 2.5f && txVbat < VBAT_LOW_V;   // < 2.5 V = divider nahi laga
#endif
}

// Startup safety: ARM OFF + throttle DOWN hone tak kuch nahi bhejna
void waitSafeStart() {
  for (int i = 0; i < 4; i++) filt[i] = readRaw(AXIS_PIN[i], 16);
  while (true) {
    readSticks();
    bool armOn   = pressed(PIN_ARM);
    bool thrHigh = pkt.ch[CH_THR] > 1050;
    if (!armOn && !thrHigh) break;
    setUiState(UI_UNSAFE);
    Serial.printf("UNSAFE: %s%s\n", armOn ? "ARM switch OFF karo. " : "",
                  thrHigh ? "Throttle NEECHE karo." : "");
    beep(2, 50, 50);
    delay(400);
  }
}

// =====================================================================
//  Setup
// =====================================================================
void setup() {
  Serial.begin(115200);
  delay(200);

  pinMode(PIN_ARM, INPUT_PULLUP);
  pinMode(PIN_MODE_A, INPUT_PULLUP);
  pinMode(PIN_MODE_B, INPUT_PULLUP);
  pinMode(PIN_BTN1, INPUT_PULLUP);
  pinMode(PIN_BTN2, INPUT_PULLUP);
  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  ui.state = UI_BOOT;
#if HAS_OLED
  xTaskCreatePinnedToCore(displayTask, "oled", 4096, nullptr, 1, nullptr, 0);
#endif

  if (pressed(PIN_BTN1) || !loadCalib()) {
    while (pressed(PIN_BTN1)) delay(5);
    runCalibration();
  }

  if (!radio.begin() || !radio.isChipConnected()) {
    setUiState(UI_NO_RADIO);
    Serial.println("nRF24 NOT FOUND! Wiring / 3.3V supply / capacitor check karo.");
    while (true) beep(1, 500, 500);
  }
  radio.setChannel(RF_CHANNEL);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF_PA_LEVEL);
  radio.setCRCLength(RF24_CRC_16);
  radio.setAutoAck(true);
  radio.enableDynamicPayloads();
  radio.enableAckPayload();
  radio.setRetries(2, 3);          // chhote retries -> 50 Hz bana rahe
  radio.openWritingPipe(RF_ADDR);
  radio.stopListening();

  checkBattery();
  waitSafeStart();

  setUiState(UI_RUN);
  beep(2, 60, 60);
  Serial.println("TX READY.");
}

// =====================================================================
//  Loop (core 1)
// =====================================================================
void loop() {
  uint32_t now = millis();

  // ---- 50 Hz: read -> pack -> send ----
  if (now - lastTx >= TX_PERIOD_MS) {
    lastTx = now;
    readSticks();
    readSwitches();
    pkt.seq++;
    pkt.crc = xorCrc((uint8_t*)&pkt, sizeof(pkt) - 1);

    txTotal++;
    if (radio.write(&pkt, sizeof(pkt))) {
      txOk++;
      lastAck = now;
      while (radio.available()) {
        if (radio.getDynamicPayloadSize() == sizeof(tel)) radio.read(&tel, sizeof(tel));
        else radio.flush_rx();
      }
    }
    publishUi();
  }

  // ---- 1 Hz: link quality + battery ----
  if (now - lastSec >= 1000) {
    lastSec = now;
    linkPct = txTotal ? (100UL * txOk / txTotal) : 0;
    txOk = txTotal = 0;
    checkBattery();
  }

  // ---- LED: solid = link OK, fast blink = link lost ----
  bool linkOk = (now - lastAck) < 300;
  digitalWrite(PIN_LED, linkOk ? HIGH : ((now / 100) % 2));

  // ---- Buzzer: armed + link lost, ya TX battery low ----
  bool alarm = (!linkOk && pkt.ch[CH_AUX1] > 1500) || txBattLow;
  digitalWrite(PIN_BUZZ, (alarm && (now / 250) % 4 == 0) ? HIGH : LOW);

  // ---- Debug 5 Hz ----
  if (now - lastPrint >= 200) {
    lastPrint = now;
    Serial.printf("R:%4u P:%4u Y:%4u T:%4u | ARM:%4u MODE:%4u B1:%4u B2:%4u | LQ:%3u%% ",
                  pkt.ch[0], pkt.ch[1], pkt.ch[2], pkt.ch[3],
                  pkt.ch[4], pkt.ch[5], pkt.ch[6], pkt.ch[7], linkPct);
    if (HAS_VBAT) Serial.printf("TX:%.2fV ", txVbat);
    Serial.printf("DR:%.2fV\n", tel.vbat_mV / 1000.0f);
  }
}
