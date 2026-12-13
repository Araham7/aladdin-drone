#include "mag_ist8310.h"
#include <Arduino.h>
#include "../hal/hal_i2c.h"

// Registers
#define IST_WAI      0x00   // = 0x10
#define IST_STAT1    0x02   // bit0 = data ready
#define IST_DATA     0x03   // XL XH YL YH ZL ZH
#define IST_CNTL1    0x0A   // 0x01 = single measurement
#define IST_CNTL2    0x0B   // 0x01 = soft reset
#define IST_AVGCNTL  0x41   // averaging
#define IST_PDCNTL   0x42   // pulse duration

bool istInit() {
  if (!i2cProbe(IST_ADDR)) return false;
  uint8_t id = 0;
  if (!i2cReadRegs(IST_ADDR, IST_WAI, &id, 1) || id != 0x10) return false;
  i2cWriteReg(IST_ADDR, IST_CNTL2, 0x01);     // reset
  delay(50);
  i2cWriteReg(IST_ADDR, IST_AVGCNTL, 0x24);   // 16x average (X/Z aur Y)
  i2cWriteReg(IST_ADDR, IST_PDCNTL, 0xC0);    // normal pulse duration
  i2cWriteReg(IST_ADDR, IST_CNTL1, 0x01);     // pehla measurement
  delay(10);
  return true;
}

bool istRead(int16_t m[3]) {
  uint8_t st = 0;
  if (!i2cReadRegs(IST_ADDR, IST_STAT1, &st, 1)) return false;
  if (!(st & 0x01)) return false;
  uint8_t b[6];
  bool ok = i2cReadRegs(IST_ADDR, IST_DATA, b, 6);
  i2cWriteReg(IST_ADDR, IST_CNTL1, 0x01);     // agla measurement (~6 ms)
  if (!ok) return false;
  m[0] = (int16_t)(b[0] | (b[1] << 8));
  m[1] = (int16_t)(b[2] | (b[3] << 8));
  m[2] = (int16_t)(b[4] | (b[5] << 8));
  return true;
}
