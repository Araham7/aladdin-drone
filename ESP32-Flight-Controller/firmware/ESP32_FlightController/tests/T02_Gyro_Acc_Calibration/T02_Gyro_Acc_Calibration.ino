/*
 * T02 - Gyro bias + level check + angle (complementary filter, firmware jaisa)
 * Drone ko LEVEL jagah par rakho, reset karo, 3 s mat hilao.
 * PASS: calibration ke baad ROLL/PITCH ~0 (+-1 deg). Right side neeche = ROLL +,
 *       nose neeche = PITCH +. Ghumane par angle sahi badle aur wapas 0 aaye.
 */
#include <Wire.h>
#define MPU 0x68
float bias[3], accZero[3];
float g[3] = {0, 0, 1};

void wr(uint8_t r, uint8_t v) { Wire.beginTransmission(MPU); Wire.write(r); Wire.write(v); Wire.endTransmission(); }
void readRaw(int16_t a[3], int16_t gy[3]) {
  Wire.beginTransmission(MPU); Wire.write(0x3B); Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14);
  int16_t v[7];
  for (int i = 0; i < 7; i++) v[i] = (Wire.read() << 8) | Wire.read();
  for (int i = 0; i < 3; i++) { a[i] = v[i]; gy[i] = v[4 + i]; }
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22, 400000);
  wr(0x6B, 0x80); delay(100);
  wr(0x6B, 0x01); wr(0x1A, 0x03); wr(0x1B, 0x18); wr(0x1C, 0x10);
  delay(200);
  Serial.println("Calibrating... MAT HILAO");
  long sa[3] = {0}, sg[3] = {0};
  int16_t mn[3] = {32767, 32767, 32767}, mx[3] = {-32768, -32768, -32768};
  for (int n = 0; n < 750; n++) {
    int16_t a[3], gy[3];
    readRaw(a, gy);
    for (int i = 0; i < 3; i++) {
      sa[i] += a[i]; sg[i] += gy[i];
      if (gy[i] < mn[i]) mn[i] = gy[i];
      if (gy[i] > mx[i]) mx[i] = gy[i];
    }
    delay(2);
  }
  for (int i = 0; i < 3; i++) { bias[i] = sg[i] / 750.0; accZero[i] = sa[i] / 750.0; }
  accZero[2] -= 4096;
  Serial.printf("Gyro bias: %.1f %.1f %.1f  (spread %d %d %d, 60 se kam = OK)\n",
                bias[0], bias[1], bias[2], mx[0] - mn[0], mx[1] - mn[1], mx[2] - mn[2]);
  Serial.printf("Acc zero : %.0f %.0f %.0f\n", accZero[0], accZero[1], accZero[2]);
}

void loop() {
  static uint32_t last = micros(), lastPrint = 0;
  int16_t a[3], gy[3];
  readRaw(a, gy);
  uint32_t now = micros();
  float dt = (now - last) * 1e-6f; last = now;
  float ax = (a[0] - accZero[0]) / 4096.0f, ay = (a[1] - accZero[1]) / 4096.0f, az = (a[2] - accZero[2]) / 4096.0f;
  float wx = (gy[0] - bias[0]) / 16.4f * 0.0174533f * dt;
  float wy = (gy[1] - bias[1]) / 16.4f * 0.0174533f * dt;
  float wz = (gy[2] - bias[2]) / 16.4f * 0.0174533f * dt;
  float x = g[0], y = g[1], z = g[2];
  g[0] = x - (wy * z - wz * y); g[1] = y - (wz * x - wx * z); g[2] = z - (wx * y - wy * x);
  float m2 = ax * ax + ay * ay + az * az;
  if (m2 > 0.72f && m2 < 1.32f) { g[0] = (g[0] * 600 + ax) / 601; g[1] = (g[1] * 600 + ay) / 601; g[2] = (g[2] * 600 + az) / 601; }
  float roll = atan2f(g[1], g[2]) * 57.2958f;
  float pitch = atan2f(-g[0], sqrtf(g[1] * g[1] + g[2] * g[2])) * 57.2958f;
  if (millis() - lastPrint > 100) {
    lastPrint = millis();
    Serial.printf("ROLL %6.1f  PITCH %6.1f   (+roll = right neeche, +pitch = nose neeche)\n", roll, pitch);
  }
  delayMicroseconds(1500);
}
