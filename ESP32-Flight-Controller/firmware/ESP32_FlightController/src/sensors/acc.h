#pragma once
#include <stdint.h>
// Output: g units, aligned frame (X aage, Y left, Z upar). Level par ~ (0, 0, 1)
void         accUpdate(const int16_t rawAligned[3]);
void         accStartCalibration();     // drone LEVEL par, disarmed
bool         accCalibrating();
bool         accTakeDoneEvent();
const float* accG();
int16_t      accAdc(int axis);          // MSP_RAW_IMU (1 g = 512, MultiWii jaisa)
