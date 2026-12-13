#pragma once
#include <stdint.h>
// MPU6050: gyro +-2000 dps (16.4 LSB/dps), acc +-8 g (4096 LSB/g), DLPF 42 Hz
#define MPU_ADDR          0x68
#define MPU_GYRO_LSB_DPS  16.4f
#define MPU_ACC_LSB_G     4096.0f

bool    mpuInit();                                  // false = nahi mila
bool    mpuRead(int16_t acc[3], int16_t gyro[3]);  // raw, sensor frame
uint8_t mpuWhoAmI();
