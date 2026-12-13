#pragma once
// PID (hardware-free). Gains MultiWii byte values (P8/I8/D8) se banti hain.
#include <stdint.h>

// Scaling: P8 x 0.02  -> us per (deg/s)
//          I8 x 0.10  -> us per deg  (error ka integral)
//          D8 x 0.0005-> us per (deg/s^2)
// Default ROLL 33/30/23 -> Kp 0.66, Ki 3.0, Kd 0.0115 (safe shuruaat, tune karo)
#define PID_P_SCALE      0.02f
#define PID_I_SCALE      0.10f
#define PID_D_SCALE      0.0005f
#define LEVEL_P_SCALE    0.05f     // LEVEL P8 90 -> 4.5 (deg/s per deg)
#define PID_I_LIMIT      150.0f
#define PID_OUT_LIMIT    400.0f
#define PID_DTERM_LPF_HZ 40.0f

struct PidGains { float kp, ki, kd; };

struct PidAxis {
  float iTerm = 0;
  float lastMeas = 0;
  float dFilt = 0;
  bool  init = false;
};

PidGains pidGainsFromBytes(const uint8_t pid3[3]);
void     pidReset(PidAxis& a);
// setpoint aur measured: deg/s. Output: us (+-outLimit)
float    pidStep(PidAxis& a, const PidGains& g, float setpoint, float measured, float dt,
                 bool resetI, bool freezeI, float outLimit);
