#include "hal_i2c.h"
#include <Arduino.h>
#include <Wire.h>
#include "../config.h"

static uint16_t s_errors = 0;

bool i2cInit() {
  bool ok = Wire.begin(PIN_I2C_SDA, PIN_I2C_SCL, (uint32_t)I2C_CLOCK_HZ);
  Wire.setTimeOut(5);   // ms: atka hua sensor loop ko na roke
  return ok;
}

bool i2cProbe(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

bool i2cWriteReg(uint8_t addr, uint8_t reg, uint8_t val) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  Wire.write(val);
  if (Wire.endTransmission() != 0) { s_errors++; return false; }
  return true;
}

bool i2cReadRegs(uint8_t addr, uint8_t reg, uint8_t* buf, uint8_t len) {
  Wire.beginTransmission(addr);
  Wire.write(reg);
  if (Wire.endTransmission(false) != 0) { s_errors++; return false; }
  size_t n = Wire.requestFrom((uint16_t)addr, (size_t)len, true);
  if (n != len) {
    s_errors++;
    while (Wire.available()) Wire.read();
    return false;
  }
  for (uint8_t i = 0; i < len; i++) buf[i] = (uint8_t)Wire.read();
  return true;
}

uint16_t i2cErrorCount() { return s_errors; }
