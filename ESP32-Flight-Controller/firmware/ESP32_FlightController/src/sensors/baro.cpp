#include "baro.h"
#include <math.h>
#include "../config.h"
#include "../core/types.h"
#ifndef HOST_TEST
#include "../drivers/baro_bmp280.h"
#endif

static bool  s_ok = false;
static bool  s_init = false;
static float s_absAlt = 0, s_ground = 0, s_alt = 0, s_lastAlt = 0, s_vario = 0;
static Pt1   s_altLpf, s_varLpf;
static int   s_groundCount = 0;

bool baroInit() {
#if USE_BARO && !defined(HOST_TEST)
  s_ok = bmpInit();
#endif
  return s_ok;
}
bool baroAvailable() { return s_ok; }

void baroRead(float dt) {
#ifndef HOST_TEST
  float p, t;
  if (!s_ok || !bmpRead(p, t)) return;
  float alt = 4433000.0f * (1.0f - powf(p / 101325.0f, 0.190295f));   // cm
  s_absAlt = pt1Apply(s_altLpf, alt, 4.0f, dt);
  if (s_groundCount < 50) {           // pehle 50 readings = ground
    s_ground = s_absAlt;
    s_groundCount++;
  }
  s_alt = s_absAlt - s_ground;
  if (s_init && dt > 0) {
    float v = (s_alt - s_lastAlt) / dt;
    s_vario = pt1Apply(s_varLpf, fconstrain(v, -1000, 1000), 2.0f, dt);
  }
  s_lastAlt = s_alt;
  s_init = true;
#else
  (void)dt;
#endif
}

void  baroSetGround()  { s_ground = s_absAlt; s_lastAlt = 0; s_alt = 0; }
float baroAltCm()      { return s_alt; }
float baroVarioCms()   { return s_vario; }
