#include "rx.h"
#include "../config.h"

uint8_t auxPosition(uint16_t v) { return v < 1300 ? 0 : (v > 1700 ? 2 : 1); }

void rcCompute(const uint16_t rc[RC_CHANS], const Settings& s, int16_t out[4]) {
  // --- Roll / Pitch / Yaw: MultiWii lookup table (expo + rate) ---
  int32_t lut[6];
  for (int i = 0; i < 6; i++)
    lut[i] = (2500 + (int32_t)s.rcExpo8 * (i * i - 25)) * i * (int32_t)s.rcRate8 / 2500;
  for (int axis = 0; axis < 3; axis++) {
    int32_t d = (int32_t)rc[axis] - 1500;
    int32_t a = d < 0 ? -d : d;
    if (a > 500) a = 500;
    if (a < 5) a = 0;                                 // deadband
    int32_t idx = a / 100;
    int32_t v = (idx >= 5) ? lut[5] : lut[idx] + (a - idx * 100) * (lut[idx + 1] - lut[idx]) / 100;
    out[axis] = (int16_t)(d < 0 ? -v : v);
  }
  // --- Throttle: MultiWii throttle curve (mid + expo) ---
  int32_t tl[11];
  int32_t mid = s.thrMid8, ex = s.thrExpo8;
  for (int i = 0; i < 11; i++) {
    int32_t tmp = 10 * i - mid;
    int32_t y = (tmp > 0) ? (100 - mid) : (tmp < 0 ? mid : 1);
    if (y == 0) y = 1;
    tl[i] = 10 * mid + tmp * (100 - ex + ex * (tmp * tmp) / (y * y)) / 10;
    tl[i] = s.minThrottle + (int32_t)(s.maxThrottle - s.minThrottle) * tl[i] / 1000;
  }
  int32_t t = iconstrain(rc[THROTTLE], MINCHECK, 2000);
  t = (t - MINCHECK) * 1000 / (2000 - MINCHECK);     // 0..1000
  int32_t ti = t / 100;
  int32_t thr = (ti >= 10) ? tl[10] : tl[ti] + (t - ti * 100) * (tl[ti + 1] - tl[ti]) / 100;
  out[THROTTLE] = (int16_t)thr;
}
