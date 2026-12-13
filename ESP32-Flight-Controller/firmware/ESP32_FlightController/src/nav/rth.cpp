#include "rth.h"
#include <math.h>

static void setPhase(Rth& r, RthPhase p, uint32_t now) { r.phase = p; r.phaseMs = now; }

void rthStart(Rth& r, int32_t lat, int32_t lon, float altCm, uint8_t rthAltM, uint32_t now) {
  posHoldStart(r.ph, lat, lon);                      // pehle yahin ruko aur upar jao
  float want = rthAltM * 100.0f;
  r.altTargetCm = altCm > want ? altCm : want;
  r.lowSince = 0;
  setPhase(r, RthPhase::CLIMB, now);
}

void rthUpdate(Rth& r, int32_t lat, int32_t lon, int32_t vN, int32_t vE,
               int32_t hLat, int32_t hLon, float homeDist,
               float heading, float alt, float vario,
               const Settings& s, uint32_t now, float dt, RthOut& o) {
  o.done = false;
  float speed = 0;
  switch (r.phase) {
    case RthPhase::CLIMB:
      if (alt >= r.altTargetCm - 50) { posHoldStart(r.ph, hLat, hLon); setPhase(r, RthPhase::FLY, now); }
      break;
    case RthPhase::FLY:
      speed = 300;                                   // 3 m/s
      if (homeDist < 3.0f) { posHoldStart(r.ph, hLat, hLon); setPhase(r, RthPhase::HOVER, now); }
      break;
    case RthPhase::HOVER:
      if (now - r.phaseMs > 3000) setPhase(r, RthPhase::DESCEND, now);
      break;
    case RthPhase::DESCEND:
      r.altTargetCm -= 50.0f * dt;                   // 0.5 m/s neeche
      if (alt < 50 && fabsf(vario) < 20) {
        if (!r.lowSince) r.lowSince = now ? now : 1;
        if (now - r.lowSince > 2000) setPhase(r, RthPhase::LANDED, now);
      } else r.lowSince = 0;
      break;
    case RthPhase::LANDED:
      o.done = true;
      break;
    default: break;
  }
  posHoldUpdate(r.ph, lat, lon, vN, vE, heading, s, dt, speed > 0 ? speed : 100, o.angle);
  o.altTargetCm = r.altTargetCm;
}
