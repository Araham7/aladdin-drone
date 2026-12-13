#pragma once
#include <stdint.h>
// =====================================================================
//  ICM-20948 (SparkFun 9DoF Qwiic breakout) - SIRF accel + gyro, SPI par
//  Gyro +-2000 dps (16.4 LSB/dps), Acc +-8 g (4096 LSB/g), DLPF ~51 Hz
//  -> MPU6050 jaisa hi scale, isliye gyro.cpp / acc.cpp / PID kuch nahi badla.
//
//  Magnetometer (AK09916) jaan-boojh kar BAND hai:
//    I2C_MST_EN = 0, BYPASS_EN = 0 -> AK09916 kabhi padha nahi jata.
//  Compass Holybro M8N GPS module ke IST8310 se aata hai (mag.cpp),
//  kyunki wo mast par FC se upar, motor/ESC ke magnetic field se door rahega.
// =====================================================================
#define ICM_WHO_AM_I_VAL   0xEA
#define ICM_GYRO_LSB_DPS   16.4f
#define ICM_ACC_LSB_G      4096.0f

bool    icmInit();                                  // false = nahi mila / wiring galat
bool    icmRead(int16_t acc[3], int16_t gyro[3]);  // raw, sensor frame (A/G axes)
uint8_t icmWhoAmI();
