#include "mixer.h"
#include "../config.h"
#include "../core/types.h"
#ifndef HOST_TEST
#include <esp_arduino_version.h>
#include "../drivers/esc_pwm.h"
#include "../drivers/esc_dshot.h"
#if ESC_PROTOCOL == ESC_DSHOT600 && ESP_ARDUINO_VERSION_MAJOR < 3
#error "DShot ke liye ESP32 Arduino core 3.x chahiye. Core 2.x par ESC_PROTOCOL = ESC_PWM rakho."
#endif
#endif

//                               ROLL PITCH YAW
const int8_t MIX_QUADX[4][3] = {
  /* M1 Rear-Right  CW  */      { -1,  +1,  -1 },
  /* M2 Front-Right CCW */      { -1,  -1,  +1 },
  /* M3 Rear-Left   CCW */      { +1,  +1,  +1 },
  /* M4 Front-Left  CW  */      { +1,  -1,  -1 },
};

bool mixerCompute(int16_t thr, const float axis[3], int8_t yawDir,
                  uint16_t minThr, uint16_t maxThr, uint16_t out[4]) {
  float m[4];
  float mx = -1e9f;
  for (int i = 0; i < 4; i++) {
    m[i] = thr + axis[0] * MIX_QUADX[i][0] + axis[1] * MIX_QUADX[i][1]
               + yawDir * axis[2] * MIX_QUADX[i][2];
    if (m[i] > mx) mx = m[i];
  }
  bool sat = false;
  if (mx > maxThr) {                         // sab motor se barabar ghatao
    float over = mx - maxThr;
    for (int i = 0; i < 4; i++) m[i] -= over;
    sat = true;
  }
  for (int i = 0; i < 4; i++) {
    if (m[i] < minThr) sat = true;
    out[i] = (uint16_t)(fconstrain(m[i], minThr, maxThr) + 0.5f);
  }
  return sat;
}

#ifndef HOST_TEST
bool motorsInit() {
#if ESC_PROTOCOL == ESC_DSHOT600
  return escDshotInit();
#else
  return escPwmInit();
#endif
}

void motorsWrite(const uint16_t us[4]) {
#if ESC_PROTOCOL == ESC_DSHOT600
  escDshotWrite(us);
#else
  escPwmWrite(us);
#endif
}

void motorsEmergencyStop() {
  const uint16_t stop[4] = {MINCOMMAND, MINCOMMAND, MINCOMMAND, MINCOMMAND};
  motorsWrite(stop);
}
#endif
