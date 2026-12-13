#include "geo_math.h"
#include <math.h>

static const float M_PER_DEG = 111319.5f;   // 1 deg latitude

// point1 se point2 tak (north, east) meters
void geoOffsetNE(int32_t lat1, int32_t lon1, int32_t lat2, int32_t lon2, float& n, float& e) {
  float latRad = (lat1 / 1e7f) * 0.017453292f;
  n = (float)(lat2 - lat1) * 1e-7f * M_PER_DEG;
  e = (float)(lon2 - lon1) * 1e-7f * M_PER_DEG * cosf(latRad);
}

void geoDistBearing(int32_t lat1, int32_t lon1, int32_t lat2, int32_t lon2, float& d, float& b) {
  float n, e;
  geoOffsetNE(lat1, lon1, lat2, lon2, n, e);
  d = sqrtf(n * n + e * e);
  b = atan2f(e, n) * 57.2957795f;            // 0 = north, 90 = east
  if (b < 0) b += 360.0f;
}
