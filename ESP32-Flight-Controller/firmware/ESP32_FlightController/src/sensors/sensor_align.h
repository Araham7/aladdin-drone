#pragma once
#include <stdint.h>
// Sensor board ka rotation (upar se dekho). Output frame: X aage, Y left, Z upar.
// CW90 = board ka X arrow drone ke RIGHT ki taraf. FLIP = chip neeche (ulta laga).
#define ALIGN_CW0        0
#define ALIGN_CW90       1
#define ALIGN_CW180      2
#define ALIGN_CW270      3
#define ALIGN_CW0_FLIP   4
#define ALIGN_CW90_FLIP  5
#define ALIGN_CW180_FLIP 6
#define ALIGN_CW270_FLIP 7

static inline void alignApply(uint8_t align, const int16_t in[3], int16_t out[3]) {
  int32_t x = in[0], y = in[1], z = in[2];
  if (align >= 4) { y = -y; z = -z; }          // flip: X axis ke around 180
  int32_t ox, oy;
  switch (align & 3) {
    case 1:  ox =  y; oy = -x; break;          // CW90
    case 2:  ox = -x; oy = -y; break;          // CW180
    case 3:  ox = -y; oy =  x; break;          // CW270
    default: ox =  x; oy =  y; break;          // CW0
  }
  auto clamp16 = [](int32_t v) -> int16_t { return (int16_t)(v > 32767 ? 32767 : (v < -32768 ? -32768 : v)); };
  out[0] = clamp16(ox); out[1] = clamp16(oy); out[2] = clamp16(z);
}
