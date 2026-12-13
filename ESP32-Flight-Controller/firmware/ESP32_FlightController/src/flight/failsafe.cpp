#include "failsafe.h"

FsAction failsafeUpdate(Failsafe& f, bool rxLost, bool armed, bool onGround,
                        bool rthPossible, bool rthDone, uint32_t nowMs, uint32_t landMs) {
  if (!rxLost || !armed) {                 // signal wapas / disarmed
    f.active = false;
    f.action = FsAction::NONE;
    return FsAction::NONE;
  }
  if (!f.active) {                         // abhi-abhi signal gaya
    f.active = true;
    f.startMs = nowMs;
    if (onGround)         f.action = FsAction::DISARM;
    else if (rthPossible) f.action = FsAction::RTH;
    else                  f.action = FsAction::LAND;
  }
  if (f.action == FsAction::RTH && rthDone) f.action = FsAction::DISARM;
  if (f.action == FsAction::LAND && nowMs - f.startMs >= landMs) f.action = FsAction::DISARM;
  return f.action;
}
