/*
 * T11 - Compass check + MAG_ALIGN chunna
 * Supported: IST8310 (0x0E, Holybro M8N/M9N GPS), QMC5883L (0x0D, BN-880), HMC5883L (0x1E)
 * I2C: SDA 21, SCL 22.
 *
 * 1) Pehle 30 s: GPS/compass ko HAR direction me ghumao (ulta-seedha bhi) -> zero offsets
 * 2) Phir module ko drone par jaise lagega waise LEVEL rakho, arrow drone ke FRONT ki taraf.
 *    Har line me 8 alignment ke heading dikhte hain (A0..A7 = config.h ke ALIGN_*):
 *      A0 CW0   A1 CW90   A2 CW180   A3 CW270   A4 CW0_FLIP   A5 CW90_FLIP   A6 CW180_FLIP   A7 CW270_FLIP
 * 3) Drone ki nose NORTH karo (phone compass se) -> jis A* me ~0 aaye, note karo
 *    Nose EAST karo -> usi A* me ~90 aana chahiye. Wahi MAG_ALIGN hai.
 *    (Dono sahi ho tabhi. Sirf ek match ho to galat hai.)
 */
#include <Wire.h>
uint8_t addr = 0;
int16_t mn[3] = {32767, 32767, 32767}, mx[3] = {-32768, -32768, -32768};

void wr(uint8_t r, uint8_t v) { Wire.beginTransmission(addr); Wire.write(r); Wire.write(v); Wire.endTransmission(); }
bool probe(uint8_t a) { Wire.beginTransmission(a); return Wire.endTransmission() == 0; }
uint8_t rd8(uint8_t r) { Wire.beginTransmission(addr); Wire.write(r); Wire.endTransmission(false); Wire.requestFrom(addr, (uint8_t)1); return Wire.read(); }

bool readMag(int16_t m[3]) {
  uint8_t b[6], reg;
  if (addr == 0x0E) { if (!(rd8(0x02) & 1)) return false; reg = 0x03; }
  else if (addr == 0x0D) { if (!(rd8(0x06) & 1)) return false; reg = 0x00; }
  else reg = 0x03;
  Wire.beginTransmission(addr); Wire.write(reg); Wire.endTransmission(false);
  if (Wire.requestFrom(addr, (uint8_t)6) != 6) return false;
  for (int i = 0; i < 6; i++) b[i] = Wire.read();
  if (addr == 0x1E) { m[0] = (b[0] << 8) | b[1]; m[2] = (b[2] << 8) | b[3]; m[1] = (b[4] << 8) | b[5]; }
  else { m[0] = b[0] | (b[1] << 8); m[1] = b[2] | (b[3] << 8); m[2] = b[4] | (b[5] << 8); }
  if (addr == 0x0E) wr(0x0A, 0x01);            // IST8310: agla measurement
  return true;
}

// firmware ke sensor_align.h jaisa
void alignApply(uint8_t align, const float in[3], float out[3]) {
  float x = in[0], y = in[1], z = in[2];
  if (align >= 4) { y = -y; z = -z; }
  switch (align & 3) {
    case 1:  out[0] =  y; out[1] = -x; break;
    case 2:  out[0] = -x; out[1] = -y; break;
    case 3:  out[0] = -y; out[1] =  x; break;
    default: out[0] =  x; out[1] =  y; break;
  }
  out[2] = z;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22, 400000);
  if (probe(0x0E) ) { addr = 0x0E; Serial.printf("IST8310 mila (WAI 0x%02X, 0x10 hona chahiye)\n", rd8(0x00));
                      wr(0x0B, 0x01); delay(50); wr(0x41, 0x24); wr(0x42, 0xC0); wr(0x0A, 0x01); }
  else if (probe(0x0D)) { addr = 0x0D; wr(0x0B, 0x01); wr(0x09, 0x1D); Serial.println("QMC5883L mila"); }
  else if (probe(0x1E)) { addr = 0x1E; wr(0x00, 0x78); wr(0x01, 0x20); wr(0x02, 0x00); Serial.println("HMC5883L mila"); }
  else { Serial.println("FAIL: compass nahi mila (0x0E / 0x0D / 0x1E). SDA/SCL/5V/GND check karo"); while (true) delay(1000); }
  delay(20);
  Serial.println("30 s: har direction me ghumao...");
  uint32_t t0 = millis();
  while (millis() - t0 < 30000) {
    int16_t m[3];
    if (readMag(m)) for (int i = 0; i < 3; i++) { if (m[i] < mn[i]) mn[i] = m[i]; if (m[i] > mx[i]) mx[i] = m[i]; }
    delay(15);
  }
  Serial.printf("Zero: %d %d %d  (range %d %d %d, teeno ~ ek jaise hone chahiye)\n",
                (mn[0] + mx[0]) / 2, (mn[1] + mx[1]) / 2, (mn[2] + mx[2]) / 2,
                mx[0] - mn[0], mx[1] - mn[1], mx[2] - mn[2]);
}

void loop() {
  int16_t m[3];
  if (!readMag(m)) { delay(10); return; }
  float v[3];
  for (int i = 0; i < 3; i++) v[i] = m[i] - (mn[i] + mx[i]) / 2.0f;
  Serial.print("heading: ");
  for (int a = 0; a < 8; a++) {
    float o[3];
    alignApply(a, v, o);
    // Level par (X aage, Y left, Z upar): heading = atan2(y, x)  (firmware IMU level par yahi deta hai)
    float h = atan2f(o[1], o[0]) * 57.2958f;
    if (h < 0) h += 360;
    Serial.printf("A%d %3.0f  ", a, h);
  }
  Serial.println();
  delay(250);
}
