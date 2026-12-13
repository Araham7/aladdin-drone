/*
 * T06 - App (MultiWiiConf) connection: USB + Bluetooth + WiFi, asli ICM-20948 attitude ke saath
 *   IMU:  ICM-20948 SPI (sirf acc + gyro, mag BAND)
 *         SCLK GPIO14, MOSI GPIO15, MISO GPIO34, CS GPIO27, VIN 3.3V
 *   USB:  115200
 *   BT:   "ESP32_FC" pair karo
 *   WiFi: AP "ESP32_FC" / 12345678, app me 192.168.4.1 : 23
 * PASS: teeno link se app jude, attitude drone hilane par live badle.
 * Board partition: Huge APP (BT + WiFi).
 */
#include <SPI.h>
#include <WiFi.h>
#include <BluetoothSerial.h>
#include <esp_arduino_version.h>

#define PIN_SCK   14
#define PIN_MOSI  15
#define PIN_MISO  34
#define PIN_CS    27

SPIClass spi(HSPI);
SPISettings slowCfg(1000000, MSBFIRST, SPI_MODE3);
SPISettings fastCfg(7000000, MSBFIRST, SPI_MODE3);
BluetoothSerial bt;
WiFiServer server(23);
WiFiClient client;
float g[3] = {0, 0, 1}, bias[3];
int16_t accRaw[3], gyroRaw[3];
float rollDeg = 0, pitchDeg = 0;
bool imuOk = false;

struct Parser { uint8_t st = 0, size = 0, cmd = 0, chk = 0, idx = 0, buf[64]; };
Parser pUsb, pBt, pWifi;

// ---------------- ICM-20948 (SPI) ----------------
void wr(uint8_t reg, uint8_t val) {
  spi.beginTransaction(slowCfg);
  digitalWrite(PIN_CS, LOW); spi.transfer(reg & 0x7F); spi.transfer(val); digitalWrite(PIN_CS, HIGH);
  spi.endTransaction();
}
void rd(uint8_t reg, uint8_t* b, uint8_t n, SPISettings& cfg) {
  spi.beginTransaction(cfg);
  digitalWrite(PIN_CS, LOW); spi.transfer(reg | 0x80);
  for (uint8_t i = 0; i < n; i++) b[i] = spi.transfer(0);
  digitalWrite(PIN_CS, HIGH);
  spi.endTransaction();
}
void bank(uint8_t b) { wr(0x7F, b << 4); }

bool imuInit() {
  pinMode(PIN_CS, OUTPUT); digitalWrite(PIN_CS, HIGH);
  spi.begin(PIN_SCK, PIN_MISO, PIN_MOSI, -1);
  delay(10);
  bank(0);
  wr(0x03, 0x10);                         // USER_CTRL: I2C_IF_DIS (sirf SPI)
  uint8_t who = 0; rd(0x00, &who, 1, slowCfg);
  if (who != 0xEA) return false;
  wr(0x06, 0x80); delay(100);             // reset
  bank(0);
  wr(0x03, 0x10);                         // I2C master OFF -> AK09916 mag band
  wr(0x06, 0x01); delay(30);              // wake, PLL clock
  wr(0x07, 0x00);                         // acc + gyro ON
  wr(0x05, 0x00);                         // low-power OFF
  wr(0x0F, 0x00);                         // bypass OFF
  bank(2);
  wr(0x00, 0x00);                         // gyro 1.125 kHz
  wr(0x01, (3 << 3) | (3 << 1) | 1);      // gyro DLPF 51 Hz, +-2000 dps (16.4 LSB/dps)
  wr(0x10, 0x00); wr(0x11, 0x00);         // acc 1.125 kHz
  wr(0x14, (3 << 3) | (2 << 1) | 1);      // acc DLPF 50 Hz, +-8 g (4096 LSB/g)
  bank(0);
  delay(50);
  return true;
}

void readImu() {
  uint8_t b[12];
  rd(0x2D, b, 12, fastCfg);               // ACCEL_XOUT_H .. GYRO_ZOUT_L
  for (int i = 0; i < 3; i++) {
    accRaw[i]  = (int16_t)((b[i * 2] << 8) | b[i * 2 + 1]);
    gyroRaw[i] = (int16_t)((b[6 + i * 2] << 8) | b[6 + i * 2 + 1]);
  }
}

// ---------------- MSP ----------------
uint8_t out[160]; int outLen;
void begin(uint8_t cmd) { out[0] = '$'; out[1] = 'M'; out[2] = '>'; out[3] = 0; out[4] = cmd; outLen = 5; }
void w8(uint8_t v) { out[outLen++] = v; }
void w16(uint16_t v) { w8(v & 0xFF); w8(v >> 8); }
void w32(uint32_t v) { w16(v & 0xFFFF); w16(v >> 16); }
void finish() { out[3] = outLen - 5; uint8_t c = out[3] ^ out[4]; for (int i = 5; i < outLen; i++) c ^= out[i]; out[outLen++] = c; }

void reply(uint8_t cmd) {
  static const uint8_t PIDS[30] = {33,30,23, 33,30,23, 68,45,0, 64,25,24, 11,0,0, 20,8,45, 14,20,80, 90,10,100, 40,0,0, 0,0,0};
  begin(cmd);
  switch (cmd) {
    case 100: w8(241); w8(3); w8(0); w32(0); break;                           // IDENT
    case 101: w16(2000); w16(0); w16(imuOk ? 1 : 0); w32(0); w8(0); break;     // STATUS
    case 102: for (int i = 0; i < 3; i++) w16(accRaw[i] >> 3);
              for (int i = 0; i < 3; i++) w16((int16_t)((gyroRaw[i] - bias[i]) / 4));
              for (int i = 0; i < 3; i++) w16(0); break;                       // RAW_IMU
    case 104: for (int i = 0; i < 8; i++) w16(i < 4 ? 1000 : 0); break;       // MOTOR
    case 105: for (int i = 0; i < 8; i++) w16(i == 3 ? 1000 : 1500); break;   // RC
    case 108: w16((int16_t)(rollDeg * 10)); w16((int16_t)(pitchDeg * 10)); w16(0); break;   // ATTITUDE
    case 109: w32(0); w16(0); break;                                           // ALTITUDE
    case 110: w8(0); w16(0); w16(0); w16(0); break;                            // ANALOG
    case 111: w8(90); w8(65); w8(0); w8(0); w8(0); w8(50); w8(0); break;       // RC_TUNING
    case 112: for (int i = 0; i < 30; i++) w8(PIDS[i]); break;                 // PID
    case 113: for (int i = 0; i < 8; i++) w16(0); break;                       // BOX
    case 116: { const char* s = "ARM;ANGLE;HORIZON;BARO;MAG;GPS HOME;GPS HOLD;BEEPER;"; while (*s) w8(*s++); break; }
    case 117: { const char* s = "ROLL;PITCH;YAW;ALT;Pos;PosR;NavR;LEVEL;MAG;VEL;"; while (*s) w8(*s++); break; }
    default: break;                                                            // baaki: khaali OK
  }
  finish();
}

void feed(Parser& p, uint8_t c, int link) {
  switch (p.st) {
    case 0: if (c == '$') p.st = 1; break;
    case 1: p.st = (c == 'M') ? 2 : 0; break;
    case 2: p.st = (c == '<') ? 3 : 0; break;
    case 3: if (c > 64) { p.st = 0; break; } p.size = c; p.chk = c; p.idx = 0; p.st = 4; break;
    case 4: p.cmd = c; p.chk ^= c; p.st = p.size ? 5 : 6; break;
    case 5: p.buf[p.idx++] = c; p.chk ^= c; if (p.idx >= p.size) p.st = 6; break;
    case 6:
      p.st = 0;
      if (c != p.chk) break;
      reply(p.cmd);
      if (link == 0) Serial.write(out, outLen);
      if (link == 1) bt.write(out, outLen);
      if (link == 2 && client) client.write(out, outLen);
      break;
  }
}

void setup() {
  Serial.begin(115200);
  imuOk = imuInit();               // fail hua to bhi app judegi, STATUS me sensor = 0
  if (imuOk) {
    delay(200);
    long s[3] = {0};
    for (int n = 0; n < 500; n++) { readImu(); for (int i = 0; i < 3; i++) s[i] += gyroRaw[i]; delay(2); }
    for (int i = 0; i < 3; i++) bias[i] = s[i] / 500.0f;
  }
  bt.begin("ESP32_FC");
  WiFi.mode(WIFI_AP);
  WiFi.softAP("ESP32_FC", "12345678");
  server.begin();
  server.setNoDelay(true);
}

void loop() {
  static uint32_t last = micros();
  if (imuOk) readImu();
  uint32_t now = micros(); float dt = (now - last) * 1e-6f; last = now;
  float ax = accRaw[0] / 4096.0f, ay = accRaw[1] / 4096.0f, az = accRaw[2] / 4096.0f;
  float wx = (gyroRaw[0] - bias[0]) / 16.4f * 0.0174533f * dt;
  float wy = (gyroRaw[1] - bias[1]) / 16.4f * 0.0174533f * dt;
  float wz = (gyroRaw[2] - bias[2]) / 16.4f * 0.0174533f * dt;
  float x = g[0], y = g[1], z = g[2];
  g[0] = x - (wy * z - wz * y); g[1] = y - (wz * x - wx * z); g[2] = z - (wx * y - wy * x);
  float m2 = ax * ax + ay * ay + az * az;
  if (m2 > 0.72f && m2 < 1.32f) for (int i = 0; i < 3; i++) g[i] = (g[i] * 600 + (i == 0 ? ax : i == 1 ? ay : az)) / 601;
  rollDeg = atan2f(g[1], g[2]) * 57.2958f;
  pitchDeg = atan2f(-g[0], sqrtf(g[1] * g[1] + g[2] * g[2])) * 57.2958f;

  while (Serial.available()) feed(pUsb, Serial.read(), 0);
  while (bt.available()) feed(pBt, bt.read(), 1);
  if (!client || !client.connected()) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    client = server.accept();
#else
    client = server.available();
#endif
  }
  while (client && client.available()) feed(pWifi, client.read(), 2);
  delay(2);
}
