#pragma once
// Altitude hold (baro). Experimental (v2). Hardware-free.
#include <stdint.h>
#include "../settings/settings.h"

struct AltHold {
  float   targetCm = 0;
  float   iTerm = 0;
  int16_t hoverThr = 1400;
  int16_t stickRef = 1500;   // activate karte waqt throttle stick kahan tha
  bool    active = false;
};

void    altHoldStart(AltHold& h, float altCm, int16_t hoverThr, int16_t stickRc);
// stickRc = rcData[THROTTLE]. Stick ref se +-80 bahar = upar/neeche (max ~1.2 m/s)
int16_t altHoldUpdate(AltHold& h, float altCm, float varioCms, int16_t stickRc,
                      bool stickAdjust, const Settings& s, float dt);
