#pragma once
#include <stdint.h>
bool         magInit();               // IST8310 / QMC5883 / HMC5883 auto-detect
bool         magAvailable();
void         magRead(uint32_t nowMs); // flightTask ke I2C slot me
void         magStartCalibration(uint32_t nowMs);   // 30 s, har direction me ghumao
bool         magCalibrating();
bool         magTakeDoneEvent();
bool         magValid();              // available + calibrated + data aaya
const float* magVec();                // zero-corrected, aligned frame
int16_t      magAdc(int axis);
