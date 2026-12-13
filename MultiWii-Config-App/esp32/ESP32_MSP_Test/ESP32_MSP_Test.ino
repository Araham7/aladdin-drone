/*
  ESP32_MSP_Test: MultiWiiConf app ke liye test firmware

  Ek hi ESP32 par teeno raaste se MSP (MultiWii Serial Protocol v1) bolta hai:
    1. USB      : Serial (115200)
    2. Bluetooth: Classic SPP, naam "ESP32_FC"  (sirf original ESP32 / ESP32-WROOM mein;
                  ESP32-S2/S3/C3/C6 mein Classic Bluetooth nahi hota)
    3. WiFi     : ESP32 hotspot "ESP32_FC" (password 12345678), TCP server 192.168.4.1:23

  Ye nakli data bhejta hai (hilta hua attitude, RC, motors), aur PID / RC tuning / AUX
  settings RAM mein save karta hai, taaki app ke READ/WRITE test ho sakein.
  Apne asli flight controller code mein bas mspFeed() ko har port ke bytes do aur
  evaluateCommand() mein apne asli variables bhejo.

  Board: Arduino IDE -> ESP32 Dev Module (esp32 core 2.x ya 3.x)
*/

#include <WiFi.h>
#include "soc/soc_caps.h"

#if SOC_BT_CLASSIC_SUPPORTED
#include "BluetoothSerial.h"
BluetoothSerial SerialBT;
#endif

const char *AP_SSID = "ESP32_FC";
const char *AP_PASS = "12345678";  // kam se kam 8 characters
const uint16_t TCP_PORT = 23;

WiFiServer tcpServer(TCP_PORT);
WiFiClient tcpClient;

// ---------------------------------------------------------------- MSP command IDs
enum {
  MSP_IDENT = 100, MSP_STATUS = 101, MSP_RAW_IMU = 102, MSP_SERVO = 103, MSP_MOTOR = 104,
  MSP_RC = 105, MSP_RAW_GPS = 106, MSP_COMP_GPS = 107, MSP_ATTITUDE = 108, MSP_ALTITUDE = 109,
  MSP_ANALOG = 110, MSP_RC_TUNING = 111, MSP_PID = 112, MSP_BOX = 113, MSP_MISC = 114,
  MSP_BOXNAMES = 116, MSP_PIDNAMES = 117,
  MSP_SET_PID = 202, MSP_SET_BOX = 203, MSP_SET_RC_TUNING = 204, MSP_ACC_CALIBRATION = 205,
  MSP_MAG_CALIBRATION = 206, MSP_SET_MISC = 207, MSP_RESET_CONF = 208, MSP_SELECT_SETTING = 210,
  MSP_EEPROM_WRITE = 250, MSP_DEBUG = 254
};

// ---------------------------------------------------------------- settings (RAM mein)
const uint8_t PIDITEMS = 10;
uint8_t pidv[PIDITEMS][3];
uint8_t rcTuning[7];
const char BOXNAMES[] = "ARM;ANGLE;HORIZON;BARO;MAG;";
const uint8_t BOXITEMS = 5;
uint16_t boxActivation[BOXITEMS];
uint8_t misc[22];
uint8_t currentSet = 0;

void loadDefaults() {
  const uint8_t d[PIDITEMS][3] = {
    {33, 30, 23}, {33, 30, 23}, {68, 45, 0}, {64, 25, 24}, {11, 0, 0},
    {20, 8, 45}, {14, 20, 80}, {90, 10, 100}, {40, 0, 0}, {0, 0, 0}
  };
  memcpy(pidv, d, sizeof(pidv));
  const uint8_t r[7] = {90, 65, 0, 0, 0, 50, 0};
  memcpy(rcTuning, r, sizeof(rcTuning));
  memset(boxActivation, 0, sizeof(boxActivation));
  boxActivation[0] = 4;      // ARM   : AUX1 HIGH
  boxActivation[1] = 2 | 4;  // ANGLE : AUX1 MID + HIGH
  // MISC: powerTrigger, minthrottle, maxthrottle, mincommand, failsafe, armCount, lifetime(u32), magDecl, vbat x4
  uint16_t m16[6] = {0, 1150, 1850, 1000, 1200, 0};
  for (int i = 0; i < 6; i++) { misc[i * 2] = m16[i] & 0xFF; misc[i * 2 + 1] = m16[i] >> 8; }
  memset(misc + 12, 0, 4);   // lifetime
  misc[16] = 0; misc[17] = 0;  // mag declination
  misc[18] = 131; misc[19] = 107; misc[20] = 99; misc[21] = 93;
}

// ---------------------------------------------------------------- fake flight data
int16_t angRoll, angPitch, heading, rc[8], motor[8];
int32_t altCm;
uint32_t modeFlags;

void updateFakeData() {
  float t = millis() / 1000.0f;
  angRoll  = (int16_t)(250 * sinf(t * 0.9f));          // 0.1 degree units
  angPitch = (int16_t)(180 * sinf(t * 0.63f + 1.0f));
  heading  = (int16_t)((int)(t * 15) % 360) - 180;
  altCm    = (int32_t)(300 + 120 * sinf(t * 0.2f));
  rc[0] = 1500 + (int)(180 * sinf(t * 0.9f));
  rc[1] = 1500 + (int)(140 * sinf(t * 0.63f + 1));
  rc[2] = 1500;
  rc[3] = 1450 + (int)(120 * sinf(t * 0.21f));
  rc[4] = ((int)(t / 8) % 3 == 0) ? 1000 : (((int)(t / 8) % 3 == 1) ? 1500 : 2000);
  rc[5] = rc[6] = rc[7] = 1500;

  // AUX switch positions se active modes nikalo (MultiWii jaisa)
  uint16_t auxState = 0;
  for (int i = 0; i < 4; i++) {
    uint16_t v = rc[4 + i];
    auxState |= (v < 1300 ? 1 : (v <= 1700 ? 2 : 4)) << (3 * i);
  }
  modeFlags = 0;
  for (int i = 0; i < BOXITEMS; i++) if (boxActivation[i] & auxState) modeFlags |= (1UL << i);
  bool armed = modeFlags & 1;

  // QUADX mix (MultiWii PIDMIX jaisa)
  int R = angRoll / 3, P = -angPitch / 3, Y = 0, T = rc[3];
  int mix[4][3] = {{-1, 1, -1}, {-1, -1, 1}, {1, 1, 1}, {1, -1, -1}};
  for (int i = 0; i < 8; i++) motor[i] = 0;
  for (int i = 0; i < 4; i++) {
    int v = armed ? T + R * mix[i][0] + P * mix[i][1] + Y * mix[i][2] : 1000;
    motor[i] = armed ? constrain(v, 1150, 1850) : 1000;
  }
}

// ---------------------------------------------------------------- MSP reply builder
uint8_t txBuf[200];
uint8_t txLen, txCs;

void head(uint8_t cmd, uint8_t size, bool err = false) {
  txLen = 0;
  txBuf[txLen++] = '$'; txBuf[txLen++] = 'M'; txBuf[txLen++] = err ? '!' : '>';
  txBuf[txLen++] = size; txBuf[txLen++] = cmd;
  txCs = size ^ cmd;
}
void put8(uint8_t v) { txBuf[txLen++] = v; txCs ^= v; }
void put16(int16_t v) { put8(v & 0xFF); put8((v >> 8) & 0xFF); }
void put32(int32_t v) { put16(v & 0xFFFF); put16((v >> 16) & 0xFFFF); }
void tail(Stream *s) { txBuf[txLen++] = txCs; s->write(txBuf, txLen); }

// ---------------------------------------------------------------- MSP parser (har port ka apna)
struct MspPort {
  Stream *s;
  uint8_t state, size, cmd, cs, idx;
  uint8_t buf[64];
};
MspPort portUsb, portBt, portTcp;

void evaluateCommand(MspPort &p) {
  Stream *s = p.s;
  uint8_t *d = p.buf;
  switch (p.cmd) {
    case MSP_IDENT: head(p.cmd, 7); put8(241); put8(3); put8(0); put32(0); break;
    case MSP_STATUS: head(p.cmd, 11); put16(2800); put16(0); put16(1 | 2 | 4); put32(modeFlags); put8(currentSet); break;
    case MSP_RAW_IMU:
      head(p.cmd, 18);
      put16(angRoll / 2); put16(angPitch / 2); put16(512);
      put16(angRoll / 4); put16(angPitch / 4); put16(0);
      put16(200); put16(-100); put16(-400);
      break;
    case MSP_SERVO: head(p.cmd, 16); for (int i = 0; i < 8; i++) put16(1500); break;
    case MSP_MOTOR: head(p.cmd, 16); for (int i = 0; i < 8; i++) put16(motor[i]); break;
    case MSP_RC: head(p.cmd, 16); for (int i = 0; i < 8; i++) put16(rc[i]); break;
    case MSP_RAW_GPS: head(p.cmd, 16); put8(0); put8(0); put32(0); put32(0); put16(0); put16(0); put16(0); break;
    case MSP_COMP_GPS: head(p.cmd, 5); put16(0); put16(0); put8(0); break;
    case MSP_ATTITUDE: head(p.cmd, 6); put16(angRoll); put16(angPitch); put16(heading); break;
    case MSP_ALTITUDE: head(p.cmd, 6); put32(altCm); put16(0); break;
    case MSP_ANALOG: head(p.cmd, 7); put8(118); put16(0); put16(0); put16(0); break;
    case MSP_DEBUG: head(p.cmd, 8); put16(millis() / 1000); put16(0); put16(0); put16(0); break;
    case MSP_RC_TUNING: head(p.cmd, 7); for (int i = 0; i < 7; i++) put8(rcTuning[i]); break;
    case MSP_PID: head(p.cmd, PIDITEMS * 3); for (int i = 0; i < PIDITEMS; i++) for (int k = 0; k < 3; k++) put8(pidv[i][k]); break;
    case MSP_BOX: head(p.cmd, BOXITEMS * 2); for (int i = 0; i < BOXITEMS; i++) put16(boxActivation[i]); break;
    case MSP_BOXNAMES: head(p.cmd, strlen(BOXNAMES)); for (const char *c = BOXNAMES; *c; c++) put8(*c); break;
    case MSP_PIDNAMES: {
      const char *n = "ROLL;PITCH;YAW;ALT;Pos;PosR;NavR;LEVEL;MAG;VEL;";
      head(p.cmd, strlen(n)); for (const char *c = n; *c; c++) put8(*c); break;
    }
    case MSP_MISC: head(p.cmd, 22); for (int i = 0; i < 22; i++) put8(misc[i]); break;

    case MSP_SET_PID:
      for (int i = 0; i < PIDITEMS && (i * 3 + 2) < p.size; i++) for (int k = 0; k < 3; k++) pidv[i][k] = d[i * 3 + k];
      head(p.cmd, 0); break;
    case MSP_SET_RC_TUNING: for (int i = 0; i < 7 && i < p.size; i++) rcTuning[i] = d[i]; head(p.cmd, 0); break;
    case MSP_SET_BOX: for (int i = 0; i < BOXITEMS && (i * 2 + 1) < p.size; i++) boxActivation[i] = d[i * 2] | (d[i * 2 + 1] << 8); head(p.cmd, 0); break;
    case MSP_SET_MISC: if (p.size >= 22) memcpy(misc, d, 22); head(p.cmd, 0); break;
    case MSP_SELECT_SETTING: if (p.size) currentSet = d[0] > 2 ? 0 : d[0]; head(p.cmd, 0); break;
    case MSP_RESET_CONF: loadDefaults(); head(p.cmd, 0); break;
    case MSP_ACC_CALIBRATION:
    case MSP_MAG_CALIBRATION:
    case MSP_EEPROM_WRITE: head(p.cmd, 0); break;  // test firmware: bas "ho gaya" bol do
    default: head(p.cmd, 0, true); break;           // anjaan command: $M! error
  }
  tail(s);
}

// MultiWii ke Protocol.cpp jaisi state machine: $ M < size cmd payload checksum
void mspFeed(MspPort &p, uint8_t c) {
  switch (p.state) {
    case 0: if (c == '$') p.state = 1; break;
    case 1: p.state = (c == 'M') ? 2 : 0; break;
    case 2: p.state = (c == '<') ? 3 : 0; break;
    case 3:
      if (c > sizeof(p.buf)) { p.state = 0; break; }
      p.size = c; p.cs = c; p.idx = 0; p.state = 4; break;
    case 4: p.cmd = c; p.cs ^= c; p.state = p.size ? 5 : 6; break;
    case 5: p.buf[p.idx++] = c; p.cs ^= c; if (p.idx >= p.size) p.state = 6; break;
    case 6: if (c == p.cs) evaluateCommand(p); p.state = 0; break;
  }
}

void pump(MspPort &p) {
  if (!p.s) return;
  int n = 0;
  while (p.s->available() && n++ < 256) mspFeed(p, (uint8_t)p.s->read());
}

// ---------------------------------------------------------------- setup / loop
void setup() {
  Serial.begin(115200);
  loadDefaults();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(AP_SSID, AP_PASS);
  tcpServer.begin();
  tcpServer.setNoDelay(true);

#if SOC_BT_CLASSIC_SUPPORTED
  SerialBT.begin("ESP32_FC");
  portBt.s = &SerialBT;
#endif
  portUsb.s = &Serial;
  portTcp.s = nullptr;
}

uint32_t lastFake = 0;

void loop() {
  if (millis() - lastFake >= 10) { lastFake = millis(); updateFakeData(); }

  // naya WiFi client aaya to purana chhod do
  if (tcpServer.hasClient()) {
    if (tcpClient) tcpClient.stop();
    tcpClient = tcpServer.available();
    tcpClient.setNoDelay(true);
    portTcp.state = 0;
  }
  portTcp.s = (tcpClient && tcpClient.connected()) ? (Stream *)&tcpClient : nullptr;

  pump(portUsb);
  pump(portBt);
  pump(portTcp);
}
