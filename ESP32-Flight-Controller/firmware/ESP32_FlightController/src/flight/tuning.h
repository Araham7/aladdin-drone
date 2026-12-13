#pragma once
#include <stdint.h>
#include "../core/types.h"
#include "../settings/settings.h"
// Remote se PID tuning (sirf DISARMED):
//   BTN1 + BTN2 dono 2 s  -> tune mode ON / OFF (OFF par save)
//   tune mode me BTN1 = ROLL/PITCH P +5%, BTN2 = -5%
enum class TuneEvent : uint8_t { NONE, ENTER, UP, DOWN, EXIT };

struct Tuning {
  bool     active = false;
  uint32_t bothSince = 0;
  bool     bothFired = false;
  bool     prev1 = false, prev2 = false;
};
TuneEvent tuningUpdate(Tuning& t, const uint16_t rc[RC_CHANS], bool disarmed,
                       Settings& s, uint32_t nowMs);
