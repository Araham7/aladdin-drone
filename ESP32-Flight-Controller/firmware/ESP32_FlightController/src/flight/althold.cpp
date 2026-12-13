#include "althold.h"
#include "../core/types.h"

void altHoldStart(AltHold& h, float altCm, int16_t hoverThr, int16_t stickRc) {
  h.targetCm = altCm;
  h.iTerm = 0;
  h.hoverThr = hoverThr;
  h.stickRef = stickRc;
  h.active = true;
}

int16_t altHoldUpdate(AltHold& h, float alt, float vario, int16_t stick, bool adjust,
                      const Settings& s, float dt) {
  if (adjust) {
    int16_t d = stick - h.stickRef;
    if (d > 80)  h.targetCm += (d - 80) * 0.3f * dt;     // max ~120 cm/s
    if (d < -80) h.targetCm += (d + 80) * 0.3f * dt;
  }
  float kpAlt = s.pid[PIDALT][0] * 0.02f;   // 64 -> 1.28 (cm/s per cm)
  float kiVel = s.pid[PIDALT][1] * 0.01f;   // 25 -> 0.25
  float kpVel = s.pid[PIDALT][2] * 0.03f;   // 24 -> 0.72 (us per cm/s)
  float velSet = fconstrain((h.targetCm - alt) * kpAlt, -150.0f, 150.0f);
  float velErr = velSet - vario;
  h.iTerm = fconstrain(h.iTerm + kiVel * velErr * dt, -200.0f, 200.0f);
  float thr = h.hoverThr + kpVel * velErr + h.iTerm;
  return (int16_t)fconstrain(thr, s.minThrottle, s.maxThrottle - 100);
}
