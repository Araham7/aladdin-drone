#include "mag_qmc5883.h"
#include <Arduino.h>
#include "../hal/hal_i2c.h"

bool qmcInit() {
  if (!i2cProbe(QMC_ADDR)) return false;
  uint8_t id = 0;
  i2cReadRegs(QMC_ADDR, 0x0D, &id, 1);       // chip id = 0xFF
  if (id != 0xFF) return false;
  i2cWriteReg(QMC_ADDR, 0x0B, 0x01);         // SET/RESET period
  i2cWriteReg(QMC_ADDR, 0x09, 0x1D);         // OSR 512, 8 G, 200 Hz, continuous
  delay(10);
  return true;
}

bool qmcRead(int16_t m[3]) {
  uint8_t st = 0;
  if (!i2cReadRegs(QMC_ADDR, 0x06, &st, 1)) return false;
  if (!(st & 0x01)) return false;            // DRDY nahi
  uint8_t b[6];
  if (!i2cReadRegs(QMC_ADDR, 0x00, b, 6)) return false;
  m[0] = (int16_t)(b[0] | (b[1] << 8));
  m[1] = (int16_t)(b[2] | (b[3] << 8));
  m[2] = (int16_t)(b[4] | (b[5] << 8));
  return true;
}
