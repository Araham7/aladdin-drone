/*
 * T01 - MPU6050 raw read
 * SDA 21, SCL 22, VCC 3.3V. Serial 115200.
 * PASS: drone sthir -> gyro ~0 (+-30 raw), acc Z ~ +4096 (1 g), X/Y ~ 0
 *       right side neeche jhukao -> acc Y badhe (+). Nose neeche -> acc X ghate (-)
 */
#include <Wire.h>
#define MPU 0x68

void wr(uint8_t r, uint8_t v) { Wire.beginTransmission(MPU); Wire.write(r); Wire.write(v); Wire.endTransmission(); }

void setup() {
  Serial.begin(115200);
  delay(300);
  Wire.begin(21, 22, 400000);
  Wire.beginTransmission(MPU);
  if (Wire.endTransmission() != 0) {
    Serial.println("FAIL: MPU6050 0x68 par nahi mila. SDA/SCL/VCC/GND check karo (AD0 = GND).");
    while (true) delay(1000);
  }
  Wire.beginTransmission(MPU); Wire.write(0x75); Wire.endTransmission(false);
  Wire.requestFrom(MPU, 1);
  Serial.printf("WHO_AM_I = 0x%02X (0x68 = asli MPU6050)\n", Wire.read());
  wr(0x6B, 0x80); delay(100);
  wr(0x6B, 0x01); wr(0x1A, 0x03); wr(0x1B, 0x18); wr(0x1C, 0x10);
  Serial.println("accX accY accZ | gyroX gyroY gyroZ  (raw)");
}

void loop() {
  Wire.beginTransmission(MPU); Wire.write(0x3B); Wire.endTransmission(false);
  Wire.requestFrom(MPU, 14);
  int16_t v[7];
  for (int i = 0; i < 7; i++) v[i] = (Wire.read() << 8) | Wire.read();
  Serial.printf("%6d %6d %6d | %6d %6d %6d   (acc g: %.2f %.2f %.2f)\n",
                v[0], v[1], v[2], v[4], v[5], v[6], v[0] / 4096.0, v[1] / 4096.0, v[2] / 4096.0);
  delay(100);
}
