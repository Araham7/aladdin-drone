#include "imu.h"
#include <math.h>
#include "../core/types.h"

static const float ACC_CMPF = 600.0f;   // MultiWii GYR_CMPF_FACTOR (500 Hz par ~1.2 s)
static const float MAG_CMPF = 250.0f;

static float s_g[3] = {0, 0, 1};
static float s_m[3] = {1, 0, 0};
static bool  s_init = false, s_mInit = false;
static float s_heading = 0;
static ImuOut s_out = {0, 0, 0};

void imuReset() { s_init = false; s_mInit = false; s_heading = 0; }

// Body frame me fixed-in-world vector ka badlav: v' = v - (w x v) dt
static void rotate(float v[3], float wx, float wy, float wz) {
  float x = v[0], y = v[1], z = v[2];
  v[0] = x - (wy * z - wz * y);
  v[1] = y - (wz * x - wx * z);
  v[2] = z - (wx * y - wy * x);
}

void imuUpdate(const float rate[3], const float acc[3], const float* mag, float decl, float dt) {
  if (!s_init) {
    for (int i = 0; i < 3; i++) s_g[i] = acc[i];
    s_init = true;
  }
  // Sensor frame rates (rad): X = roll, Y = pitch (nose down +), Z = upar (nose left +)
  float wx =  rate[0] * DEG2RAD * dt;
  float wy =  rate[1] * DEG2RAD * dt;
  float wz = -rate[2] * DEG2RAD * dt;
  rotate(s_g, wx, wy, wz);

  float a2 = acc[0] * acc[0] + acc[1] * acc[1] + acc[2] * acc[2];
  if (a2 > 0.72f && a2 < 1.32f) {            // 0.85 g .. 1.15 g: tabhi acc par bharosa
    for (int i = 0; i < 3; i++) s_g[i] = (s_g[i] * ACC_CMPF + acc[i]) / (ACC_CMPF + 1.0f);
  }
  s_out.roll  = atan2f(s_g[1], s_g[2]) * RAD2DEG;
  s_out.pitch = atan2f(-s_g[0], sqrtf(s_g[1] * s_g[1] + s_g[2] * s_g[2])) * RAD2DEG;

  if (mag) {
    if (!s_mInit) { for (int i = 0; i < 3; i++) s_m[i] = mag[i]; s_mInit = true; }
    rotate(s_m, wx, wy, wz);
    for (int i = 0; i < 3; i++) s_m[i] = (s_m[i] * MAG_CMPF + mag[i]) / (MAG_CMPF + 1.0f);
    // east = m x up, north = up x east; heading = atan2(fwd.east, fwd.north), fwd = X
    float ux = s_g[0], uy = s_g[1], uz = s_g[2];
    float ex = s_m[1] * uz - s_m[2] * uy;
    float ey = s_m[2] * ux - s_m[0] * uz;
    float ez = s_m[0] * uy - s_m[1] * ux;
    float nx = uy * ez - uz * ey;
    s_heading = wrap180(atan2f(ex, nx) * RAD2DEG + decl);
    (void)ey;
  } else {
    s_mInit = false;
    s_heading = wrap180(s_heading + rate[2] * dt);   // sirf gyro (dheere bahakta hai)
  }
  s_out.heading = s_heading;
}

ImuOut imuGet() { return s_out; }
