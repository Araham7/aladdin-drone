#pragma once
// =====================================================================
//  IMU selector: baaki code sirf ye file include karta hai.
//  IMU badalna = config.h me IMU_TYPE badlo. gyro/acc/PID ko fark nahi padta.
// =====================================================================
#include <stdint.h>
#include "../config.h"

#if IMU_TYPE == IMU_ICM20948
  #include "imu_icm20948.h"
  #define IMU_NAME          "ICM-20948 SPI"
  #define IMU_GYRO_LSB_DPS  ICM_GYRO_LSB_DPS
  #define IMU_ACC_LSB_G     ICM_ACC_LSB_G
  inline bool    imuDevInit()                             { return icmInit(); }
  inline bool    imuDevRead(int16_t a[3], int16_t g[3])   { return icmRead(a, g); }
  inline uint8_t imuDevWhoAmI()                           { return icmWhoAmI(); }
#elif IMU_TYPE == IMU_MPU6050
  #include "imu_mpu6050.h"
  #define IMU_NAME          "MPU6050 I2C"
  #define IMU_GYRO_LSB_DPS  MPU_GYRO_LSB_DPS
  #define IMU_ACC_LSB_G     MPU_ACC_LSB_G
  inline bool    imuDevInit()                             { return mpuInit(); }
  inline bool    imuDevRead(int16_t a[3], int16_t g[3])   { return mpuRead(a, g); }
  inline uint8_t imuDevWhoAmI()                           { return mpuWhoAmI(); }
#else
  #error "config.h: IMU_TYPE = IMU_ICM20948 ya IMU_MPU6050"
#endif
