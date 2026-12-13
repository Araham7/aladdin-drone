#include "settings.h"
#include "defaults.h"
#include "../config.h"
#include "../version.h"
#include <string.h>
#include <stddef.h>

#ifndef HOST_TEST
#include "../hal/hal_storage.h"
#endif

Settings g_settings;
static volatile bool s_saveRequested = false;

void settingsDefaults(Settings& s) {
  memset(&s, 0, sizeof(s));
  s.version = SETTINGS_VERSION;
  memcpy(s.pid, DEFAULT_PID, sizeof(s.pid));
  s.rcRate8 = 90;  s.rcExpo8 = 65;
  s.rollPitchRate = 0;  s.yawRate = 0;  s.dynThrPID = 0;
  s.thrMid8 = 50;  s.thrExpo8 = 0;
  defaultActivation(s.activate);
  s.accCalibrated = 0;  s.magCalibrated = 0;
  s.minThrottle = MINTHROTTLE;
  s.maxThrottle = MAXTHROTTLE;
  s.minCommand  = MINCOMMAND;
  s.failsafeThrottle = 1400;
  s.failsafeLandMs   = 15000;
  s.rthEnabled = 1;
  s.rthAltM    = 20;
  s.magDeclination = -5;            // -0.5 deg (West Bengal, andaza)
  s.vbatDivider = VBAT_DIVIDER;
  s.vbatWarn1 = 111;                // 3S: 11.1 V (3.7 V/cell)
  s.vbatWarn2 = 108;                // 3S: 10.8 V
  s.vbatCrit  = 105;                // 3S: 10.5 V (3.5 V/cell)
  s.armCount = 0;
  s.crc = settingsCrc(s);
}

// CRC-16/CCITT: struct ki shuruaat se crc field tak (crc aur uske baad ki padding chhod ke)
uint16_t settingsCrc(const Settings& s) {
  const uint8_t* p = (const uint8_t*)&s;
  size_t n = offsetof(Settings, crc);
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < n; i++) {
    crc ^= (uint16_t)p[i] << 8;
    for (int b = 0; b < 8; b++)
      crc = (crc & 0x8000) ? (uint16_t)((crc << 1) ^ 0x1021) : (uint16_t)(crc << 1);
  }
  return crc;
}

void settingsRequestSave() { s_saveRequested = true; }
bool settingsSaveRequested() { return s_saveRequested; }

#ifndef HOST_TEST
bool settingsLoad() {
  Settings tmp;
  bool ok = halStorageRead("cfg", &tmp, sizeof(tmp));
  if (ok && tmp.version == SETTINGS_VERSION && tmp.crc == settingsCrc(tmp)) {
    memcpy(&g_settings, &tmp, sizeof(Settings));   // padding bytes bhi (CRC unpar bhi hai)
    return true;
  }
  settingsDefaults(g_settings);
  halStorageWrite("cfg", &g_settings, sizeof(g_settings));
  return false;
}

bool settingsSaveIfRequested(bool disarmed) {
  if (!s_saveRequested || !disarmed) return false;
  s_saveRequested = false;
  Settings copy;
  memcpy(&copy, &g_settings, sizeof(Settings));   // padding bytes bhi copy (CRC consistent)
  copy.crc = settingsCrc(copy);
  g_settings.crc = copy.crc;
  return halStorageWrite("cfg", &copy, sizeof(copy));
}
#else
bool settingsLoad() { settingsDefaults(g_settings); return false; }
bool settingsSaveIfRequested(bool disarmed) {
  if (!s_saveRequested || !disarmed) return false;
  s_saveRequested = false;
  g_settings.crc = settingsCrc(g_settings);
  return true;
}
#endif
