#pragma once
#include <stdint.h>
// Signal lost ke baad kya karna hai (hardware-free state machine)
enum class FsAction : uint8_t { NONE, LAND, RTH, DISARM };

struct Failsafe {
  bool     active = false;
  uint32_t startMs = 0;
  FsAction action = FsAction::NONE;
};

// rxLost: 500 ms se packet nahi. onGround: throttle stick < MINCHECK tha (lost se pehle)
FsAction failsafeUpdate(Failsafe& f, bool rxLost, bool armed, bool onGround,
                        bool rthPossible, bool rthDone, uint32_t nowMs, uint32_t landMs);
