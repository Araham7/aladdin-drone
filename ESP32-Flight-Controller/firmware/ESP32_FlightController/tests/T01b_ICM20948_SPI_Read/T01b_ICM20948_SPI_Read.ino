/*
 * T01b - ICM-20948 raw read (SPI, sirf accel + gyro, magnetometer BAND)
 * SparkFun 9DoF ICM-20948 (Qwiic) -> ESP32 (HSPI, nRF24 wale VSPI se alag):
 *   SCLK -> GPIO14   MOSI -> GPIO15   MISO -> GPIO34   CS -> GPIO27
 *   VIN  -> 3.3V     GND  -> GND      (Qwiic / I2C pins khali chhod do)
 * Serial 115200.
 * PASS: WHO_AM_I = 0xEA
 *       sthir -> gyro ~0 (+-30 raw), acc Z ~ +4096 (1 g), X/Y ~ 0
 *       right side neeche jhukao -> acc Y badhe (+). Nose neeche -> acc X ghate (-)
 *       (board ke "A G" arrows ke hisaab se: X aage, chip upar)
 */
#include <SPI.h>

#define PIN_SCK   14
#define PIN_MOSI  15
#define PIN_MISO  34
#define PIN_CS    27

SPIClass spi(HSPI);
SPISettings slowCfg(1000000, MSBFIRST, SPI_MODE3);
SPISettings fastCfg(7000000, MSBFIRST, SPI_MODE3);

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

void setup() {
  Serial.begin(115200);
  delay(300);
  pinMode(PIN_CS, OUTPUT); digitalWrite(PIN_CS, HIGH);
  spi.begin(PIN_SCK, PIN_MISO, PIN_MOSI, -1);
  delay(10);

  bank(0);
  wr(0x03, 0x10);                 // USER_CTRL: I2C_IF_DIS (sirf SPI)
  uint8_t who = 0; rd(0x00, &who, 1, slowCfg);
  Serial.printf("WHO_AM_I = 0x%02X (0xEA = ICM-20948)\n", who);
  if (who != 0xEA) {
    Serial.println("FAIL: 0x00/0xFF = MISO/CS/VIN/GND check karo. Taar 10 cm se chhote rakho.");
    while (true) delay(1000);
  }
  wr(0x06, 0x80); delay(100);     // reset
  bank(0);
  wr(0x03, 0x10);                 // I2C_IF_DIS dobara, I2C master OFF (mag band)
  wr(0x06, 0x01); delay(30);      // wake, PLL clock
  wr(0x07, 0x00);                 // acc + gyro ON
  wr(0x05, 0x00);                 // low-power OFF
  wr(0x0F, 0x00);                 // bypass OFF (AK09916 nahi chahiye)
  bank(2);
  wr(0x00, 0x00);                 // gyro 1.125 kHz
  wr(0x01, (3 << 3) | (3 << 1) | 1);   // gyro DLPF 51 Hz, +-2000 dps
  wr(0x10, 0x00); wr(0x11, 0x00); // acc 1.125 kHz
  wr(0x14, (3 << 3) | (2 << 1) | 1);   // acc DLPF 50 Hz, +-8 g
  uint8_t g = 0, a = 0;
  rd(0x01, &g, 1, slowCfg); rd(0x14, &a, 1, slowCfg);
  Serial.printf("GYRO_CONFIG_1 = 0x%02X (0x1F chahiye), ACCEL_CONFIG = 0x%02X (0x1D chahiye)\n", g, a);
  bank(0);
  Serial.println("accX accY accZ | gyroX gyroY gyroZ  (raw)");
}

void loop() {
  uint8_t b[12];
  uint32_t t0 = micros();
  rd(0x2D, b, 12, fastCfg);
  uint32_t us = micros() - t0;
  int16_t v[6];
  for (int i = 0; i < 6; i++) v[i] = (int16_t)((b[i * 2] << 8) | b[i * 2 + 1]);
  Serial.printf("%6d %6d %6d | %6d %6d %6d   (acc g: %.2f %.2f %.2f)  read %lu us\n",
                v[0], v[1], v[2], v[3], v[4], v[5], v[0] / 4096.0, v[1] / 4096.0, v[2] / 4096.0, (unsigned long)us);
  delay(100);
}
