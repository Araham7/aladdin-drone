#include "imu_mpu6050.h"
#include <Arduino.h>
#include "../hal/hal_i2c.h"

static uint8_t s_who = 0;

bool mpuInit() {
  if (!i2cProbe(MPU_ADDR)) return false;
  uint8_t who = 0;
  if (!i2cReadRegs(MPU_ADDR, 0x75, &who, 1)) return false;
  s_who = who;
  // 0x68 = MPU6050. Kuch clone 0x70/0x72/0x98 bhi dete hain.
  if (who != 0x68 && who != 0x70 && who != 0x72 && who != 0x98) return false;

  i2cWriteReg(MPU_ADDR, 0x6B, 0x80);   // PWR_MGMT_1: reset
  delay(100);
  i2cWriteReg(MPU_ADDR, 0x6B, 0x01);   // clock = PLL gyro X
  delay(10);
  i2cWriteReg(MPU_ADDR, 0x19, 0x00);   // SMPLRT_DIV: 1 kHz
  i2cWriteReg(MPU_ADDR, 0x1A, 0x03);   // CONFIG: DLPF 42 Hz
  i2cWriteReg(MPU_ADDR, 0x1B, 0x18);   // GYRO_CONFIG: +-2000 dps
  i2cWriteReg(MPU_ADDR, 0x1C, 0x10);   // ACCEL_CONFIG: +-8 g
  i2cWriteReg(MPU_ADDR, 0x37, 0x02);   // INT_PIN_CFG: I2C bypass (aux compass ke liye)
  delay(10);
  return true;
}

bool mpuRead(int16_t acc[3], int16_t gyro[3]) {
  uint8_t b[14];
  if (!i2cReadRegs(MPU_ADDR, 0x3B, b, 14)) return false;
  for (int i = 0; i < 3; i++) {
    acc[i]  = (int16_t)((b[i * 2] << 8) | b[i * 2 + 1]);
    gyro[i] = (int16_t)((b[8 + i * 2] << 8) | b[8 + i * 2 + 1]);
  }
  return true;
}

uint8_t mpuWhoAmI() { return s_who; }
