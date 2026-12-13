#include "gyro.h"
#include "../core/types.h"
#include "../drivers/imu_dev.h"

static const int   CAL_SAMPLES   = 750;   // 1.5 s @ 500 Hz
static const int   CAL_MAX_SPAN  = 60;    // raw LSB (~3.7 dps). Isse zyada = hila
static const float GYRO_LPF_HZ   = 90.0f;

static bool    s_calibrated = false;
static bool    s_calibrating = false;
static volatile bool s_retry = false;
static int     s_count = 0;
static int32_t s_sum[3];
static int16_t s_min[3], s_max[3];
static float   s_bias[3];
static float   s_rate[3];
static int16_t s_adc[3];
static Pt1     s_lpf[3];

void gyroInit() { gyroStartCalibration(); }

void gyroStartCalibration() {
  s_count = 0;
  for (int i = 0; i < 3; i++) { s_sum[i] = 0; s_min[i] = 32767; s_max[i] = -32768; }
  s_calibrating = true;
}

bool gyroIsCalibrated()  { return s_calibrated; }
bool gyroCalibrating()   { return s_calibrating; }
bool gyroTakeRetryEvent() { bool r = s_retry; s_retry = false; return r; }

void gyroUpdate(const int16_t r[3], float dt) {
  if (s_calibrating) {
    for (int i = 0; i < 3; i++) {
      s_sum[i] += r[i];
      if (r[i] < s_min[i]) s_min[i] = r[i];
      if (r[i] > s_max[i]) s_max[i] = r[i];
    }
    if (++s_count >= CAL_SAMPLES) {
      bool moved = false;
      for (int i = 0; i < 3; i++) if (s_max[i] - s_min[i] > CAL_MAX_SPAN) moved = true;
      if (moved) {
        s_retry = true;
        gyroStartCalibration();            // dobara
      } else {
        for (int i = 0; i < 3; i++) s_bias[i] = (float)s_sum[i] / CAL_SAMPLES;
        s_calibrating = false;
        s_calibrated = true;
        for (int i = 0; i < 3; i++) s_lpf[i].init = false;
      }
    }
    for (int i = 0; i < 3; i++) { s_rate[i] = 0; s_adc[i] = 0; }
    return;
  }
  float x = (r[0] - s_bias[0]) / IMU_GYRO_LSB_DPS;   // about X (aage) -> ROLL
  float y = (r[1] - s_bias[1]) / IMU_GYRO_LSB_DPS;   // about Y (left) -> PITCH (nose down +)
  float z = (r[2] - s_bias[2]) / IMU_GYRO_LSB_DPS;   // about Z (upar) -> nose left +
  s_rate[ROLL]  = pt1Apply(s_lpf[0],  x, GYRO_LPF_HZ, dt);
  s_rate[PITCH] = pt1Apply(s_lpf[1],  y, GYRO_LPF_HZ, dt);
  s_rate[YAW]   = pt1Apply(s_lpf[2], -z, GYRO_LPF_HZ, dt);   // nose right +
  for (int i = 0; i < 3; i++) s_adc[i] = (int16_t)fconstrain(s_rate[i] * 4.1f, -32000, 32000);
}

const float* gyroRateDps() { return s_rate; }
int16_t gyroAdc(int a) { return (a >= 0 && a < 3) ? s_adc[a] : 0; }
