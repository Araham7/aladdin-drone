#pragma once
// Attitude estimation (hardware-free).
// MultiWii jaisa: gravity vector ko gyro se ghumao, acc se dheere-dheere sudhaaro.
#include <stdint.h>

struct ImuOut {
  float roll;      // deg, + = right wing neeche
  float pitch;     // deg, + = nose neeche
  float heading;   // deg, -180..180, + = clockwise (north = 0)
};

void   imuReset();
// rate: ROLL/PITCH/YAW deg/s, acc: g (X aage, Y left, Z upar), mag: nullptr = nahi
void   imuUpdate(const float rate[3], const float acc[3], const float* mag,
                 float declinationDeg, float dt);
ImuOut imuGet();
