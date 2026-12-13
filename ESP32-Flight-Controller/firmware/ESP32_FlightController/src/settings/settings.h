#pragma once
// =====================================================================
//  Settings: NVS (flash) me save hoti hain. Version + CRC se check.
//  PID aur rates MultiWii ke byte format me (taaki app bina badlav chale).
// =====================================================================
#include <stdint.h>
#include <stddef.h>

// MultiWii PID order (MSP_PID / MSP_PIDNAMES isi order me)
enum PidIndex : uint8_t {
  PIDROLL = 0, PIDPITCH, PIDYAW, PIDALT, PIDPOS, PIDPOSR, PIDNAVR, PIDLEVEL, PIDMAG, PIDVEL,
  PIDITEMS
};

// Modes / boxes (MSP_BOX / MSP_BOXNAMES isi order me)
enum Box : uint8_t {
  BOXARM = 0, BOXANGLE, BOXHORIZON, BOXBARO, BOXMAG, BOXGPSHOME, BOXGPSHOLD, BOXBEEPER,
  CHECKBOXITEMS
};

struct Settings {                      // packed NAHI: ESP32 par unaligned access crash karta hai
  uint16_t version;
  uint8_t  pid[PIDITEMS][3];          // P8, I8, D8
  uint8_t  rcRate8, rcExpo8, rollPitchRate, yawRate, dynThrPID, thrMid8, thrExpo8;
  uint16_t activate[CHECKBOXITEMS];   // 3 bit (low/mid/high) x AUX1..AUX4
  int16_t  accZero[3];
  int16_t  magZero[3];
  uint8_t  accCalibrated, magCalibrated;
  uint16_t minThrottle, maxThrottle, minCommand;
  uint16_t failsafeThrottle;          // hover ka andaza (seekhne se pehle)
  uint16_t failsafeLandMs;            // land karte hue kitni der baad disarm
  uint8_t  rthEnabled;                // failsafe me RTH (GPS ho tab)
  uint8_t  rthAltM;                   // RTH height (m)
  int16_t  magDeclination;            // deg * 10 (Durgapur ~ -0.5 deg)
  float    vbatDivider;
  uint8_t  vbatWarn1, vbatWarn2, vbatCrit;   // pack voltage, 0.1 V
  uint32_t armCount;
  uint16_t crc;                       // sabse aakhir me
};

extern Settings g_settings;

void     settingsDefaults(Settings& s);
uint16_t settingsCrc(const Settings& s);
bool     settingsLoad();                       // false = defaults lagaye
void     settingsRequestSave();
bool     settingsSaveRequested();
bool     settingsSaveIfRequested(bool disarmed);  // sirf housekeepingTask
