#include "battery.h"
#include "../config.h"
#include "../settings/settings.h"
#include "../hal/hal_adc.h"

static float    s_v = 0;
static volatile uint16_t s_cv = 0;
static volatile uint8_t  s_state = (uint8_t)BatState::NOT_PRESENT;
static uint32_t s_lowSince = 0, s_critSince = 0;

void batteryInit() { halAdcInit(PIN_VBAT); }

void batteryUpdate(uint32_t nowMs) {
  float v = halAdcReadMv(PIN_VBAT) * g_settings.vbatDivider / 1000.0f;
  s_v = (s_v == 0) ? v : s_v + 0.05f * (v - s_v);      // ~1 s average @ 50 Hz
  s_cv = (uint16_t)(s_v * 100.0f);
  float warn = g_settings.vbatWarn1 / 10.0f;
  float crit = g_settings.vbatCrit / 10.0f;
  BatState st;
  if (s_v < 3.0f) { st = BatState::NOT_PRESENT; s_lowSince = s_critSince = 0; }
  else {
    // 2 s tak lagatar neeche ho tabhi alarm (motor jhatke se dip ignore)
    if (s_v < crit) { if (!s_critSince) s_critSince = nowMs; } else s_critSince = 0;
    if (s_v < warn) { if (!s_lowSince)  s_lowSince  = nowMs; } else s_lowSince = 0;
    if (s_critSince && nowMs - s_critSince > 2000) st = BatState::CRITICAL;
    else if (s_lowSince && nowMs - s_lowSince > 2000) st = BatState::WARN;
    else st = BatState::OK;
  }
  s_state = (uint8_t)st;
}

uint16_t batteryCentiVolt() { return s_cv; }
uint8_t  batteryDeciVolt()  { uint16_t d = s_cv / 10; return d > 255 ? 255 : (uint8_t)d; }
BatState batteryState()     { return (BatState)s_state; }
