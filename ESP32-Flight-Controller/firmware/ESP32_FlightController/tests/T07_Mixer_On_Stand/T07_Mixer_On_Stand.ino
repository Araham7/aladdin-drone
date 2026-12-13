/*
 * T07 - Mixer direction check (motor BILKUL nahi chalenge, sirf Serial par values)
 * ANGLE mode jaisa: drone ko jhukao, dekho kaunse motor ki value badhti hai.
 * PASS (throttle 1400 maana hai):
 *   Right side NEECHE jhukao  -> M1 (RR) aur M2 (FR) ki value BADHE  (right side uthana chahta hai)
 *   Nose NEECHE jhukao        -> M2 (FR) aur M4 (FL) ki value BADHE
 *   Drone ko upar se CLOCKWISE ghumao -> CW motors M1, M4 BADHE (virodh)
 * Ulta ho -> IMU_ALIGN / YAW_DIRECTION galat. Isko theek kiye bina propeller mat lagana.
 */
#include <Wire.h>
#define MPU 0x68
const int8_t MIX[4][3] = { {-1, +1, -1}, {-1, -1, +1}, {+1, +1, +1}, {+1, -1, -1} };
const char* NAMES[4] = {"M1 RR", "M2 FR", "M3 RL", "M4 FL"};
float g[3] = {0, 0, 1}, bias[3];

void wr(uint8_t r, uint8_t v) { Wire.beginTransmission(MPU); Wire.write(r); Wire.write(v); Wire.endTransmission(); }
void readImu(int16_t a[3], int16_t gy[3]) {
  Wire.beginTransmission(MPU); Wire.write(0x3B); Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14);
  int16_t v[7];
  for (int i = 0; i < 7; i++) v[i] = (Wire.read() << 8) | Wire.read();
  for (int i = 0; i < 3; i++) { a[i] = v[i]; gy[i] = v[4 + i]; }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22, 400000);
  wr(0x6B, 0x80); delay(100); wr(0x6B, 0x01); wr(0x1A, 0x03); wr(0x1B, 0x18); wr(0x1C, 0x10);
  delay(200);
  long s[3] = {0};
  for (int n = 0; n < 500; n++) { int16_t a[3], gy[3]; readImu(a, gy); for (int i = 0; i < 3; i++) s[i] += gy[i]; delay(2); }
  for (int i = 0; i < 3; i++) bias[i] = s[i] / 500.0f;
  Serial.println("T07 mixer check (motor nahi chalenge)");
}

void loop() {
  static uint32_t last = micros(), lp = 0;
  int16_t a[3], gy[3];
  readImu(a, gy);
  uint32_t now = micros(); float dt = (now - last) * 1e-6f; last = now;
  float rate[3] = {(gy[0] - bias[0]) / 16.4f, (gy[1] - bias[1]) / 16.4f, -(gy[2] - bias[2]) / 16.4f};
  float ax = a[0] / 4096.0f, ay = a[1] / 4096.0f, az = a[2] / 4096.0f;
  float wx = rate[0] * 0.0174533f * dt, wy = rate[1] * 0.0174533f * dt, wz = -rate[2] * 0.0174533f * dt;
  float x = g[0], y = g[1], z = g[2];
  g[0] = x - (wy * z - wz * y); g[1] = y - (wz * x - wx * z); g[2] = z - (wx * y - wy * x);
  float m2 = ax * ax + ay * ay + az * az;
  if (m2 > 0.72f && m2 < 1.32f) { g[0] = (g[0] * 600 + ax) / 601; g[1] = (g[1] * 600 + ay) / 601; g[2] = (g[2] * 600 + az) / 601; }
  float roll = atan2f(g[1], g[2]) * 57.2958f;
  float pitch = atan2f(-g[0], sqrtf(g[1] * g[1] + g[2] * g[2])) * 57.2958f;

  // Firmware jaisa: angle error -> rate setpoint -> P only
  float outR = 0.66f * (4.5f * (0 - roll) - rate[0]);
  float outP = 0.66f * (4.5f * (0 - pitch) - rate[1]);
  float outY = 1.36f * (0 - rate[2]);
  if (millis() - lp > 150) {
    lp = millis();
    Serial.printf("roll %6.1f pitch %6.1f yawRate %6.1f | ", roll, pitch, rate[2]);
    for (int i = 0; i < 4; i++) {
      float m = 1400 + outR * MIX[i][0] + outP * MIX[i][1] + outY * MIX[i][2];
      Serial.printf("%s %4.0f  ", NAMES[i], m);
    }
    Serial.println();
  }
  delayMicroseconds(1500);
}
