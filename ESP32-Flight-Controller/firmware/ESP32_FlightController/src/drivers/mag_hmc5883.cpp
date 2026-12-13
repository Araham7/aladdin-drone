#include "mag_hmc5883.h"
#include <Arduino.h>
#include "../hal/hal_i2c.h"

bool hmcInit() {
  if (!i2cProbe(HMC_ADDR)) return false;
  uint8_t id[3] = {0, 0, 0};
  i2cReadRegs(HMC_ADDR, 0x0A, id, 3);
  if (id[0] != 'H' || id[1] != '4' || id[2] != '3') return false;
  i2cWriteReg(HMC_ADDR, 0x00, 0x78);   // 8 avg, 75 Hz
  i2cWriteReg(HMC_ADDR, 0x01, 0x20);   // +-1.3 Ga
  i2cWriteReg(HMC_ADDR, 0x02, 0x00);   // continuous
  delay(10);
  return true;
}

bool hmcRead(int16_t m[3]) {
  uint8_t b[6];
  if (!i2cReadRegs(HMC_ADDR, 0x03, b, 6)) return false;
  // register order: X, Z, Y (big-endian)
  m[0] = (int16_t)((b[0] << 8) | b[1]);
  m[2] = (int16_t)((b[2] << 8) | b[3]);
  m[1] = (int16_t)((b[4] << 8) | b[5]);
  return true;
}
