#pragma once
#include <stdint.h>
// lat/lon (deg * 1e7). Chhoti doori ke liye flat-earth (MultiWii jaisa)
void geoOffsetNE(int32_t lat1, int32_t lon1, int32_t lat2, int32_t lon2, float& northM, float& eastM);
void geoDistBearing(int32_t lat1, int32_t lon1, int32_t lat2, int32_t lon2, float& distM, float& bearingDeg);
