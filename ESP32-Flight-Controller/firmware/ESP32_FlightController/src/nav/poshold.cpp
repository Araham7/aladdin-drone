#include "poshold.h"
#include <math.h>
#include "geo_math.h"
#include "../core/types.h"

static const float MAX_TILT_DEG = 20.0f;

void posHoldStart(PosHold& p, int32_t lat, int32_t lon) {
  p.tLat = lat; p.tLon = lon; p.iN = p.iE = 0; p.active = true;
}

void posHoldUpdate(PosHold& p, int32_t lat, int32_t lon, int32_t velN, int32_t velE,
                   float heading, const Settings& s, float dt, float maxSpd, float out[2]) {
  float errN, errE;                                   // meters, drone -> target
  geoOffsetNE(lat, lon, p.tLat, p.tLon, errN, errE);
  float posP  = s.pid[PIDPOS][0]  / 10.0f;           // 11 -> 1.1 (m/s per m)
  float rateP = s.pid[PIDPOSR][0] / 10.0f;           // 20 -> 2.0 (deg per m/s)
  float rateI = s.pid[PIDPOSR][1] / 100.0f;          // 8  -> 0.08
  float maxV  = maxSpd / 100.0f;
  float vSetN = fconstrain(errN * posP, -maxV, maxV);
  float vSetE = fconstrain(errE * posP, -maxV, maxV);
  float eN = vSetN - velN / 100.0f, eE = vSetE - velE / 100.0f;
  p.iN = fconstrain(p.iN + rateI * eN * dt, -5.0f, 5.0f);
  p.iE = fconstrain(p.iE + rateI * eE * dt, -5.0f, 5.0f);
  float tN = fconstrain(rateP * eN + p.iN, -MAX_TILT_DEG, MAX_TILT_DEG);  // north ki taraf jhukna
  float tE = fconstrain(rateP * eE + p.iE, -MAX_TILT_DEG, MAX_TILT_DEG);
  float h = heading * DEG2RAD;
  float fwd   =  tN * cosf(h) + tE * sinf(h);
  float right = -tN * sinf(h) + tE * cosf(h);
  out[PITCH] = fconstrain(fwd, -MAX_TILT_DEG, MAX_TILT_DEG);     // nose neeche = aage
  out[ROLL]  = fconstrain(right, -MAX_TILT_DEG, MAX_TILT_DEG);   // right wing neeche = right
}
