#pragma once
#include <stdint.h>
// Input: aligned raw (X aage, Y left, Z upar). Output: ROLL/PITCH/YAW deg/s (types.h convention)
void         gyroInit();
void         gyroStartCalibration();
bool         gyroIsCalibrated();
bool         gyroCalibrating();
bool         gyroTakeRetryEvent();     // drone hila tha -> dobara (beep ke liye)
void         gyroUpdate(const int16_t rawAligned[3], float dt);
const float* gyroRateDps();
int16_t      gyroAdc(int axis);        // MSP_RAW_IMU (MultiWii scale ~4.1 LSB/dps)
