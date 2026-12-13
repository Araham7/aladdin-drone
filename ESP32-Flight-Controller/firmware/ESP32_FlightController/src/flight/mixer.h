#pragma once
#include <stdint.h>
// MultiWii QUAD-X mixer
//   motor[i] = throttle + ROLL*x + PITCH*y + YAW_DIRECTION*YAW*z
extern const int8_t MIX_QUADX[4][3];

// true = saturate hua (I-term freeze karne ke liye)
bool mixerCompute(int16_t throttle, const float axis[3], int8_t yawDir,
                  uint16_t minThr, uint16_t maxThr, uint16_t out[4]);

// Hardware
bool motorsInit();                       // sabse pehle call: sab motor 1000
void motorsWrite(const uint16_t us[4]);
void motorsEmergencyStop();              // kisi bhi task se
