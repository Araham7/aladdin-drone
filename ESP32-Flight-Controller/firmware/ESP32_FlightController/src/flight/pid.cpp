#include "pid.h"
#include "../core/types.h"

PidGains pidGainsFromBytes(const uint8_t p[3]) {
  PidGains g;
  g.kp = p[0] * PID_P_SCALE;
  g.ki = p[1] * PID_I_SCALE;
  g.kd = p[2] * PID_D_SCALE;
  return g;
}

void pidReset(PidAxis& a) { a.iTerm = 0; a.init = false; a.dFilt = 0; }

float pidStep(PidAxis& a, const PidGains& g, float sp, float meas, float dt,
              bool resetI, bool freezeI, float outLimit) {
  float err = sp - meas;
  float p = g.kp * err;

  if (resetI) a.iTerm = 0;
  else if (!freezeI) a.iTerm = fconstrain(a.iTerm + g.ki * err * dt, -PID_I_LIMIT, PID_I_LIMIT);

  // D measurement par (stick jhatke se D jhatka nahi deta), PT1 filter
  float d = 0;
  if (a.init && dt > 0) {
    float raw = -(meas - a.lastMeas) / dt;
    float rc = 1.0f / (2.0f * 3.14159265f * PID_DTERM_LPF_HZ);
    a.dFilt += (dt / (rc + dt)) * (raw - a.dFilt);
    d = g.kd * a.dFilt;
  }
  a.lastMeas = meas;
  a.init = true;
  return fconstrain(p + a.iTerm + d, -outLimit, outLimit);
}
