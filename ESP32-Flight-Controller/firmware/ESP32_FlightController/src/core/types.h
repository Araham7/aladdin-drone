#pragma once
// Common types aur chhote helpers (hardware-free, host tests me bhi compile hote hain)
#include <stdint.h>
#include <math.h>

enum { ROLL = 0, PITCH = 1, YAW = 2, THROTTLE = 3 };

#define RC_CHANS   8
#define AUX1_CH    4   // ARM switch
#define AUX2_CH    5   // MODE (3-pos)
#define AUX3_CH    6   // BTN1
#define AUX4_CH    7   // BTN2

#ifndef DEG2RAD
#define DEG2RAD 0.017453292519943295f
#endif
#ifndef RAD2DEG
#define RAD2DEG 57.29577951308232f
#endif

// Axis convention (poore firmware me yahi):
//   ROLL  +  = right wing neeche
//   PITCH +  = nose neeche  (stick aage = +)
//   YAW   +  = nose right (upar se dekho to clockwise)
// Isi convention se mixer ka +output, measured rate ko + karta hai.

static inline float fconstrain(float v, float lo, float hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}
static inline int32_t iconstrain(int32_t v, int32_t lo, int32_t hi) {
  return v < lo ? lo : (v > hi ? hi : v);
}

// First-order low pass (PT1)
struct Pt1 {
  float y = 0.0f;
  bool init = false;
};
static inline float pt1Apply(Pt1& f, float x, float cutoffHz, float dt) {
  if (!f.init || cutoffHz <= 0.0f) { f.y = x; f.init = true; return x; }
  float rc = 1.0f / (2.0f * 3.14159265f * cutoffHz);
  float a = dt / (rc + dt);
  f.y += a * (x - f.y);
  return f.y;
}

// -180..180
static inline float wrap180(float a) {
  while (a > 180.0f) a -= 360.0f;
  while (a < -180.0f) a += 360.0f;
  return a;
}
