#pragma once
#include <stdint.h>
// I2C bus (GPIO21/22). Iska maalik sirf flightTask hai (koi mutex nahi chahiye).
bool     i2cInit();
bool     i2cProbe(uint8_t addr);
bool     i2cWriteReg(uint8_t addr, uint8_t reg, uint8_t val);
bool     i2cReadRegs(uint8_t addr, uint8_t reg, uint8_t* buf, uint8_t len);
uint16_t i2cErrorCount();
