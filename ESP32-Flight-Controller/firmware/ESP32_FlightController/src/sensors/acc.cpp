#include "acc.h"
#include "../drivers/imu_dev.h"
#include "../settings/settings.h"

static const int CAL_SAMPLES = 512;
static bool    s_cal = false;
static volatile bool s_done = false;
static int     s_count = 0;
static int32_t s_sum[3];
static float   s_g[3] = {0, 0, 1};
static int16_t s_adc[3];

void accStartCalibration() {
  s_count = 0;
  s_sum[0] = s_sum[1] = s_sum[2] = 0;
  s_cal = true;
}
bool accCalibrating()   { return s_cal; }
bool accTakeDoneEvent() { bool d = s_done; s_done = false; return d; }

void accUpdate(const int16_t r[3]) {
  if (s_cal) {
    for (int i = 0; i < 3; i++) s_sum[i] += r[i];
    if (++s_count >= CAL_SAMPLES) {
      g_settings.accZero[0] = (int16_t)(s_sum[0] / CAL_SAMPLES);
      g_settings.accZero[1] = (int16_t)(s_sum[1] / CAL_SAMPLES);
      g_settings.accZero[2] = (int16_t)(s_sum[2] / CAL_SAMPLES - (int32_t)IMU_ACC_LSB_G);
      g_settings.accCalibrated = 1;
      settingsRequestSave();
      s_cal = false;
      s_done = true;
    }
  }
  for (int i = 0; i < 3; i++) {
    int32_t v = r[i] - g_settings.accZero[i];
    s_g[i] = v / IMU_ACC_LSB_G;
    s_adc[i] = (int16_t)(v >> 3);
  }
}

const float* accG() { return s_g; }
int16_t accAdc(int a) { return (a >= 0 && a < 3) ? s_adc[a] : 0; }
