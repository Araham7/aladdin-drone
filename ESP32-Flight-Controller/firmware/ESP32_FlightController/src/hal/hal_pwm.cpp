#include "hal_pwm.h"
#include <Arduino.h>
#include <esp_arduino_version.h>

static uint8_t  s_pins[4];
static uint32_t s_periodUs = 2500;
static uint8_t  s_res = 16;

bool halPwmInit(const uint8_t pins[4], uint32_t freqHz, uint8_t resBits) {
  s_periodUs = 1000000UL / freqHz;
  s_res = resBits;
  bool ok = true;
  for (int i = 0; i < 4; i++) {
    s_pins[i] = pins[i];
#if ESP_ARDUINO_VERSION_MAJOR >= 3
    ok &= ledcAttach(pins[i], freqHz, resBits);
#else
    ledcSetup(i, freqHz, resBits);
    ledcAttachPin(pins[i], i);
#endif
  }
  return ok;
}

void halPwmWriteUs(uint8_t idx, uint16_t us) {
  if (idx > 3) return;
  uint32_t duty = ((uint32_t)us << s_res) / s_periodUs;
  uint32_t maxDuty = (1UL << s_res) - 1;
  if (duty > maxDuty) duty = maxDuty;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(s_pins[idx], duty);
#else
  ledcWrite(idx, duty);
#endif
}
