#include "rc_commands.h"
#include "../config.h"

static StickCmd s_pending = StickCmd::NONE;
static uint32_t s_since = 0;
static bool     s_fired = false;

StickCmd rcStickCommand(const uint16_t rc[RC_CHANS], uint32_t nowMs) {
  StickCmd c = StickCmd::NONE;
  bool yawLeft  = rc[YAW] < MINCHECK;
  bool pitchLow = rc[PITCH] < MINCHECK;
  if (yawLeft && pitchLow) {
    if (rc[THROTTLE] < MINCHECK)      c = StickCmd::GYRO_CAL;   // THR low + YAW left + PITCH down
    else if (rc[THROTTLE] > MAXCHECK) c = StickCmd::ACC_CAL;    // THR high + YAW left + PITCH down
  }
  if (c != s_pending) { s_pending = c; s_since = nowMs; s_fired = false; return StickCmd::NONE; }
  if (c != StickCmd::NONE && !s_fired && nowMs - s_since >= 2000) { s_fired = true; return c; }
  return StickCmd::NONE;
}
