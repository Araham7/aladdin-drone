#include "gps.h"
#include <Arduino.h>
#include "../config.h"
#include "geo_math.h"

static portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;
static NavData s_nav;
static bool    s_enabled = false;

void gpsInit() {
  memset(&s_nav, 0, sizeof(s_nav));
#if USE_GPS
  gpsDrvInit();
  s_enabled = true;
#endif
}

void gpsPoll(uint32_t nowMs) {
  if (!s_enabled) return;
  GpsData g;
  portENTER_CRITICAL(&s_mux);
  g = s_nav.gps;
  portEXIT_CRITICAL(&s_mux);
  bool got = gpsDrvPoll(g);
  portENTER_CRITICAL(&s_mux);
  if (got) {
    s_nav.gps = g;
    if (s_nav.homeSet)
      geoDistBearing(g.lat, g.lon, s_nav.homeLat, s_nav.homeLon, s_nav.homeDistM, s_nav.homeBearingDeg);
  }
  s_nav.fresh = s_nav.gps.updates > 0 && (nowMs - s_nav.gps.lastUpdateMs) < 1000;
  portEXIT_CRITICAL(&s_mux);
}

bool navGet(NavData& out) {
  portENTER_CRITICAL(&s_mux);
  out = s_nav;
  portEXIT_CRITICAL(&s_mux);
  return s_enabled;
}

bool navFixGood(const NavData& n) {
  return n.fresh && n.gps.fix >= 3 && n.gps.numSat >= 6 && n.gps.pdop < 250;
}

bool navSetHome() {
  if (!s_enabled) return false;
  bool ok = false;
  portENTER_CRITICAL(&s_mux);
  if (navFixGood(s_nav)) {
    s_nav.homeLat = s_nav.gps.lat;
    s_nav.homeLon = s_nav.gps.lon;
    s_nav.homeSet = true;
    s_nav.homeDistM = 0;
    s_nav.homeBearingDeg = 0;
    ok = true;
  }
  portEXIT_CRITICAL(&s_mux);
  return ok;
}
