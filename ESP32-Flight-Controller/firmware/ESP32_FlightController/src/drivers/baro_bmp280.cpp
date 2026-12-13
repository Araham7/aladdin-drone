#include "baro_bmp280.h"
#include <Arduino.h>
#include "../hal/hal_i2c.h"

static uint16_t dig_T1, dig_P1;
static int16_t  dig_T2, dig_T3, dig_P2, dig_P3, dig_P4, dig_P5, dig_P6, dig_P7, dig_P8, dig_P9;

bool bmpInit() {
  if (!i2cProbe(BMP_ADDR)) return false;
  uint8_t id = 0;
  i2cReadRegs(BMP_ADDR, 0xD0, &id, 1);
  if (id != 0x58 && id != 0x60) return false;     // BMP280 / BME280
  uint8_t c[24];
  if (!i2cReadRegs(BMP_ADDR, 0x88, c, 24)) return false;
  dig_T1 = (uint16_t)(c[0] | (c[1] << 8));
  dig_T2 = (int16_t)(c[2] | (c[3] << 8));
  dig_T3 = (int16_t)(c[4] | (c[5] << 8));
  dig_P1 = (uint16_t)(c[6] | (c[7] << 8));
  dig_P2 = (int16_t)(c[8] | (c[9] << 8));
  dig_P3 = (int16_t)(c[10] | (c[11] << 8));
  dig_P4 = (int16_t)(c[12] | (c[13] << 8));
  dig_P5 = (int16_t)(c[14] | (c[15] << 8));
  dig_P6 = (int16_t)(c[16] | (c[17] << 8));
  dig_P7 = (int16_t)(c[18] | (c[19] << 8));
  dig_P8 = (int16_t)(c[20] | (c[21] << 8));
  dig_P9 = (int16_t)(c[22] | (c[23] << 8));
  i2cWriteReg(BMP_ADDR, 0xF5, 0x10);   // t_sb 0.5 ms, IIR x16
  i2cWriteReg(BMP_ADDR, 0xF4, 0x57);   // temp x2, press x16, normal mode
  delay(10);
  return true;
}

bool bmpRead(float& pressurePa, float& tempC) {
  uint8_t b[6];
  if (!i2cReadRegs(BMP_ADDR, 0xF7, b, 6)) return false;
  int32_t adcP = ((int32_t)b[0] << 12) | ((int32_t)b[1] << 4) | (b[2] >> 4);
  int32_t adcT = ((int32_t)b[3] << 12) | ((int32_t)b[4] << 4) | (b[5] >> 4);

  // Datasheet compensation (integer)
  int32_t v1 = ((((adcT >> 3) - ((int32_t)dig_T1 << 1))) * ((int32_t)dig_T2)) >> 11;
  int32_t v2 = (((((adcT >> 4) - ((int32_t)dig_T1)) * ((adcT >> 4) - ((int32_t)dig_T1))) >> 12) * ((int32_t)dig_T3)) >> 14;
  int32_t tFine = v1 + v2;
  tempC = ((tFine * 5 + 128) >> 8) / 100.0f;

  int64_t a = ((int64_t)tFine) - 128000;
  int64_t c = a * a * (int64_t)dig_P6;
  c = c + ((a * (int64_t)dig_P5) << 17);
  c = c + (((int64_t)dig_P4) << 35);
  a = ((a * a * (int64_t)dig_P3) >> 8) + ((a * (int64_t)dig_P2) << 12);
  a = (((((int64_t)1) << 47) + a)) * ((int64_t)dig_P1) >> 33;
  if (a == 0) return false;
  int64_t p = 1048576 - adcP;
  p = (((p << 31) - c) * 3125) / a;
  a = (((int64_t)dig_P9) * (p >> 13) * (p >> 13)) >> 25;
  c = (((int64_t)dig_P8) * p) >> 19;
  p = ((p + a + c) >> 8) + (((int64_t)dig_P7) << 4);
  pressurePa = (float)p / 256.0f;
  return true;
}
