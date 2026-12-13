#pragma once
#include <stdint.h>
#include "../drivers/gps_ublox.h"

struct NavData {
  GpsData gps;
  bool    homeSet;
  int32_t homeLat, homeLon;
  float   homeDistM;
  float   homeBearingDeg;   // drone se home ki direction (0 = north)
  bool    fresh;            // pichhle 1 s me update aaya
};

void gpsInit();                 // USE_GPS = 0 ho to kuch nahi
void gpsPoll(uint32_t nowMs);   // gpsTask
bool navGet(NavData& out);      // thread-safe copy
bool navFixGood(const NavData& n);   // 3D fix, >= 6 sats, pDOP < 2.5, fresh
bool navSetHome();              // arm par (flightTask). true = home set
