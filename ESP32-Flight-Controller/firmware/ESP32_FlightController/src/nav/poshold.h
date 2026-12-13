#pragma once
// Position hold (GPS). Experimental (v3). Hardware-free.
#include <stdint.h>
#include "../settings/settings.h"

struct PosHold {
  int32_t tLat = 0, tLon = 0;
  float   iN = 0, iE = 0;
  bool    active = false;
};

void posHoldStart(PosHold& p, int32_t lat, int32_t lon);
// angleOut: [ROLL, PITCH] deg. velN/velE: cm/s. maxSpeedCms: RTH me 300
void posHoldUpdate(PosHold& p, int32_t lat, int32_t lon, int32_t velN, int32_t velE,
                   float headingDeg, const Settings& s, float dt, float maxSpeedCms,
                   float angleOut[2]);
