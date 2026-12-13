#pragma once
// Return To Home state machine. Experimental (v3). Hardware-free.
#include <stdint.h>
#include "poshold.h"

enum class RthPhase : uint8_t { IDLE = 0, CLIMB, FLY, HOVER, DESCEND, LANDED };

struct Rth {
  RthPhase phase = RthPhase::IDLE;
  uint32_t phaseMs = 0;
  uint32_t lowSince = 0;
  float    altTargetCm = 0;
  PosHold  ph;
};

struct RthOut {
  float angle[2];       // ROLL, PITCH deg
  float altTargetCm;
  bool  done;           // landed -> disarm
};

void rthStart(Rth& r, int32_t lat, int32_t lon, float altCm, uint8_t rthAltM, uint32_t nowMs);
void rthUpdate(Rth& r, int32_t lat, int32_t lon, int32_t velN, int32_t velE,
               int32_t homeLat, int32_t homeLon, float homeDistM,
               float headingDeg, float altCm, float varioCms,
               const Settings& s, uint32_t nowMs, float dt, RthOut& out);
