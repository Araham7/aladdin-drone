/*
 * T12 - BMP280 altitude (I2C 0x76, SDA 21 / SCL 22, VCC 3.3V)
 * Shuru ki height = 0. Module ko 1 m upar uthao.
 * PASS: ~100 cm badle, sthir par +-20 cm ke andar.
 */
#include <Wire.h>
#define BMP 0x76
uint16_t dT1, dP1; int16_t dT2, dT3, dP2, dP3, dP4, dP5, dP6, dP7, dP8, dP9;
float ground = 0, filt = 0;

void wr(uint8_t r, uint8_t v) { Wire.beginTransmission(BMP); Wire.write(r); Wire.write(v); Wire.endTransmission(); }
void rd(uint8_t r, uint8_t* b, int n) { Wire.beginTransmission(BMP); Wire.write(r); Wire.endTransmission(false); Wire.requestFrom(BMP, n); for (int i = 0; i < n; i++) b[i] = Wire.read(); }

float readPa() {
  uint8_t b[6]; rd(0xF7, b, 6);
  int32_t aP = ((int32_t)b[0] << 12) | ((int32_t)b[1] << 4) | (b[2] >> 4);
  int32_t aT = ((int32_t)b[3] << 12) | ((int32_t)b[4] << 4) | (b[5] >> 4);
  int32_t v1 = ((((aT >> 3) - ((int32_t)dT1 << 1))) * ((int32_t)dT2)) >> 11;
  int32_t v2 = (((((aT >> 4) - ((int32_t)dT1)) * ((aT >> 4) - ((int32_t)dT1))) >> 12) * ((int32_t)dT3)) >> 14;
  int32_t tf = v1 + v2;
  int64_t a = (int64_t)tf - 128000, c = a * a * (int64_t)dP6;
  c += (a * (int64_t)dP5) << 17; c += ((int64_t)dP4) << 35;
  a = ((a * a * (int64_t)dP3) >> 8) + ((a * (int64_t)dP2) << 12);
  a = ((((int64_t)1) << 47) + a) * ((int64_t)dP1) >> 33;
  if (a == 0) return 0;
  int64_t p = 1048576 - aP;
  p = (((p << 31) - c) * 3125) / a;
  a = (((int64_t)dP9) * (p >> 13) * (p >> 13)) >> 25;
  c = (((int64_t)dP8) * p) >> 19;
  p = ((p + a + c) >> 8) + (((int64_t)dP7) << 4);
  return p / 256.0f;
}

void setup() {
  Serial.begin(115200);
  Wire.begin(21, 22, 400000);
  uint8_t id; rd(0xD0, &id, 1);
  Serial.printf("chip id 0x%02X (0x58 = BMP280)\n", id);
  uint8_t c[24]; rd(0x88, c, 24);
  dT1 = c[0] | (c[1] << 8); dT2 = c[2] | (c[3] << 8); dT3 = c[4] | (c[5] << 8);
  dP1 = c[6] | (c[7] << 8); dP2 = c[8] | (c[9] << 8); dP3 = c[10] | (c[11] << 8); dP4 = c[12] | (c[13] << 8);
  dP5 = c[14] | (c[15] << 8); dP6 = c[16] | (c[17] << 8); dP7 = c[18] | (c[19] << 8);
  dP8 = c[20] | (c[21] << 8); dP9 = c[22] | (c[23] << 8);
  wr(0xF5, 0x10); wr(0xF4, 0x57); delay(100);
  for (int i = 0; i < 50; i++) { float alt = 4433000.0f * (1 - powf(readPa() / 101325.0f, 0.190295f)); filt = i ? filt + 0.1f * (alt - filt) : alt; delay(20); }
  ground = filt;
}

void loop() {
  float pa = readPa();
  float alt = 4433000.0f * (1 - powf(pa / 101325.0f, 0.190295f));
  filt += 0.1f * (alt - filt);
  Serial.printf("pressure %.1f Pa | height %+.0f cm\n", pa, filt - ground);
  delay(50);
}
