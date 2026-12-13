#include "mag.h"
#include "../config.h"
#include "sensor_align.h"
#include "../settings/settings.h"
#ifndef HOST_TEST
#include "../drivers/mag_qmc5883.h"
#include "../drivers/mag_hmc5883.h"
#include "../drivers/mag_ist8310.h"
#endif

enum { MAG_NONE, MAG_QMC, MAG_HMC, MAG_IST };
static uint8_t  s_type = MAG_NONE;
static bool     s_cal = false;
static volatile bool s_done = false;
static uint32_t s_calEnd = 0;
static int16_t  s_min[3], s_max[3];
static int16_t  s_raw[3];
static float    s_vec[3];
static bool     s_have = false;

bool magInit() {
#if USE_MAG && !defined(HOST_TEST)
  if (istInit()) s_type = MAG_IST;          // Holybro M8N / M9N GPS
  else if (qmcInit()) s_type = MAG_QMC;     // BN-880, GY-271 (naya)
  else if (hmcInit()) s_type = MAG_HMC;     // GY-271 (purana)
#endif
  return s_type != MAG_NONE;
}
bool magAvailable() { return s_type != MAG_NONE; }

void magStartCalibration(uint32_t nowMs) {
  for (int i = 0; i < 3; i++) { s_min[i] = 32767; s_max[i] = -32768; }
  s_cal = true;
  s_calEnd = nowMs + 30000;
}
bool magCalibrating()   { return s_cal; }
bool magTakeDoneEvent() { bool d = s_done; s_done = false; return d; }
bool magValid()         { return s_type != MAG_NONE && g_settings.magCalibrated && s_have; }

void magRead(uint32_t nowMs) {
  int16_t m[3];
  bool ok = false;
#ifndef HOST_TEST
  if (s_type == MAG_QMC) ok = qmcRead(m);
  else if (s_type == MAG_HMC) ok = hmcRead(m);
  else if (s_type == MAG_IST) ok = istRead(m);
#endif
  if (!ok) return;
  alignApply(MAG_ALIGN, m, s_raw);
  if (s_cal) {
    for (int i = 0; i < 3; i++) {
      if (s_raw[i] < s_min[i]) s_min[i] = s_raw[i];
      if (s_raw[i] > s_max[i]) s_max[i] = s_raw[i];
    }
    if ((int32_t)(nowMs - s_calEnd) >= 0) {
      for (int i = 0; i < 3; i++) g_settings.magZero[i] = (int16_t)(((int32_t)s_min[i] + s_max[i]) / 2);
      g_settings.magCalibrated = 1;
      settingsRequestSave();
      s_cal = false;
      s_done = true;
    }
  }
  for (int i = 0; i < 3; i++) s_vec[i] = (float)(s_raw[i] - g_settings.magZero[i]);
  s_have = true;
}

const float* magVec() { return s_vec; }
int16_t magAdc(int a) { return (a >= 0 && a < 3) ? (int16_t)s_vec[a] : 0; }
