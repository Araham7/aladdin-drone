#include "msp.h"
#include <Arduino.h>
#include "msp_commands.h"
#include "msp_custom.h"
#include "../config.h"
#include "../version.h"
#include "../core/state.h"
#include "../core/scheduler.h"
#include "../core/timing.h"
#include "../settings/settings.h"
#include "../settings/defaults.h"
#include "../sensors/battery.h"
#include "../rx/rx_nrf24.h"
#include "../nav/gps.h"

static const char BOXNAMES[] = "ARM;ANGLE;HORIZON;BARO;MAG;GPS HOME;GPS HOLD;BEEPER;";
static const char PIDNAMES[] = "ROLL;PITCH;YAW;ALT;Pos;PosR;NavR;LEVEL;MAG;VEL;";
static const uint8_t BOXIDS[CHECKBOXITEMS] = {0, 1, 2, 3, 5, 10, 11, 13};   // MultiWii permanent IDs

static bool disarmedNow(const Snapshot& s) {
  return s.state == FcState::DISARMED || s.state == FcState::CALIBRATING || s.state == FcState::BOOT;
}

void mspHandle(uint8_t cmd, const uint8_t* payload, uint8_t len, MspReply& r) {
  Snapshot s;
  snapshotGet(s);
  MspReader in(payload, len);
  Settings& cfg = g_settings;
  bool disarmed = disarmedNow(s);

  // Write commands sirf DISARMED me
  bool isWrite = (cmd >= 200 && cmd != MSP_DEBUG);
  if (isWrite && !disarmed && cmd != MSP_SET_RAW_RC && cmd != MSP_SET_HEAD) {
    r.begin(cmd, true); r.end(); return;
  }
  if (cmd < 100) {                                   // custom 50-99
    if (!mspCustomHandle(cmd, payload, len, r, s)) { r.begin(cmd, true); r.end(); }
    return;
  }

  r.begin(cmd);
  switch (cmd) {
    case MSP_IDENT:
      r.w8(FC_MSP_VERSION); r.w8(FC_MULTITYPE); r.w8(0); r.w32(0);
      break;
    case MSP_STATUS:
      r.w16(timingCycleUs()); r.w16(s.i2cErrors); r.w16(s.sensors);
      r.w32(s.boxActive); r.w8(0);
      break;
    case MSP_RAW_IMU:
      for (int i = 0; i < 3; i++) r.w16((uint16_t)s.accAdc[i]);
      for (int i = 0; i < 3; i++) r.w16((uint16_t)s.gyroAdc[i]);
      for (int i = 0; i < 3; i++) r.w16((uint16_t)s.magAdc[i]);
      break;
    case MSP_SERVO:
      for (int i = 0; i < 8; i++) r.w16(1500);
      break;
    case MSP_MOTOR:
      for (int i = 0; i < 8; i++) r.w16(i < 4 ? s.motor[i] : 0);
      break;
    case MSP_RC:
      for (int i = 0; i < RC_CHANS; i++) r.w16(s.rc[i]);
      break;
    case MSP_RAW_GPS: {
      NavData n; navGet(n);
      r.w8(n.gps.fix >= 2 ? 1 : 0); r.w8(n.gps.numSat);
      r.w32((uint32_t)n.gps.lat); r.w32((uint32_t)n.gps.lon);
      int32_t altM = n.gps.altCm / 100;
      r.w16((uint16_t)(altM < 0 ? 0 : altM));
      r.w16(n.gps.groundSpeed); r.w16((uint16_t)n.gps.groundCourse);
      break;
    }
    case MSP_COMP_GPS: {
      NavData n; navGet(n);
      float dir = n.homeBearingDeg; if (dir > 180) dir -= 360;
      r.w16((uint16_t)n.homeDistM); r.w16((uint16_t)(int16_t)dir); r.w8(n.fresh ? 1 : 0);
      break;
    }
    case MSP_ATTITUDE:
      r.w16((uint16_t)(int16_t)(s.angle[ROLL] * 10));
      r.w16((uint16_t)(int16_t)(s.angle[PITCH] * 10));
      r.w16((uint16_t)(int16_t)s.heading);
      break;
    case MSP_ALTITUDE:
      r.w32((uint32_t)s.altCm); r.w16((uint16_t)s.varioCms);
      break;
    case MSP_ANALOG: {
      RxStats st = rxStats();
      r.w8(batteryDeciVolt()); r.w16(0); r.w16((uint16_t)(st.linkQuality * 1023 / 100)); r.w16(0);
      break;
    }
    case MSP_RC_TUNING:
      r.w8(cfg.rcRate8); r.w8(cfg.rcExpo8); r.w8(cfg.rollPitchRate); r.w8(cfg.yawRate);
      r.w8(cfg.dynThrPID); r.w8(cfg.thrMid8); r.w8(cfg.thrExpo8);
      break;
    case MSP_PID:
      for (int i = 0; i < PIDITEMS; i++) { r.w8(cfg.pid[i][0]); r.w8(cfg.pid[i][1]); r.w8(cfg.pid[i][2]); }
      break;
    case MSP_BOX:
      for (int i = 0; i < CHECKBOXITEMS; i++) r.w16(cfg.activate[i]);
      break;
    case MSP_MISC:
      r.w16(0); r.w16(cfg.minThrottle); r.w16(cfg.maxThrottle); r.w16(cfg.minCommand);
      r.w16(cfg.failsafeThrottle); r.w16((uint16_t)cfg.armCount); r.w32(0);
      r.w16((uint16_t)cfg.magDeclination); r.w8((uint8_t)(cfg.vbatDivider * 10));
      r.w8(cfg.vbatWarn1); r.w8(cfg.vbatWarn2); r.w8(cfg.vbatCrit);
      break;
    case MSP_MOTOR_PINS: {
      const uint8_t pins[8] = {PIN_MOTOR1, PIN_MOTOR2, PIN_MOTOR3, PIN_MOTOR4, 0, 0, 0, 0};
      for (int i = 0; i < 8; i++) r.w8(pins[i]);
      break;
    }
    case MSP_BOXNAMES: r.wstr(BOXNAMES); break;
    case MSP_PIDNAMES: r.wstr(PIDNAMES); break;
    case MSP_BOXIDS:   for (int i = 0; i < CHECKBOXITEMS; i++) r.w8(BOXIDS[i]); break;
    case MSP_DEBUG:    for (int i = 0; i < 4; i++) r.w16((uint16_t)s.debug[i]); break;

    // ---------------- write commands ----------------
    case MSP_SET_PID:
      if (!in.has(3 * PIDITEMS)) { r.begin(cmd, true); break; }
      for (int i = 0; i < PIDITEMS; i++) { cfg.pid[i][0] = in.r8(); cfg.pid[i][1] = in.r8(); cfg.pid[i][2] = in.r8(); }
      break;
    case MSP_SET_BOX:
      if (!in.has(2 * CHECKBOXITEMS)) { r.begin(cmd, true); break; }
      for (int i = 0; i < CHECKBOXITEMS; i++) cfg.activate[i] = in.r16();
      break;
    case MSP_SET_RC_TUNING:
      if (!in.has(7)) { r.begin(cmd, true); break; }
      cfg.rcRate8 = in.r8(); cfg.rcExpo8 = in.r8(); cfg.rollPitchRate = in.r8(); cfg.yawRate = in.r8();
      cfg.dynThrPID = in.r8(); cfg.thrMid8 = in.r8(); cfg.thrExpo8 = in.r8();
      if (cfg.rcRate8 > 250) cfg.rcRate8 = 250;
      if (cfg.rcExpo8 > 100) cfg.rcExpo8 = 100;
      if (cfg.thrMid8 > 100) cfg.thrMid8 = 100;
      if (cfg.thrExpo8 > 100) cfg.thrExpo8 = 100;
      break;
    case MSP_SET_MISC: {
      if (!in.has(22)) { r.begin(cmd, true); break; }
      in.r16();                                     // power trigger (unused)
      uint16_t mn = in.r16(), mx = in.r16(), mc = in.r16(), fs = in.r16();
      in.r16(); in.r32();                           // arm count, lifetime (read-only)
      int16_t decl = (int16_t)in.r16();
      uint8_t vs = in.r8(), w1 = in.r8(), w2 = in.r8(), cr = in.r8();
      if (mn >= 1000 && mn < 1400) cfg.minThrottle = mn;
      if (mx > 1500 && mx <= 2000) cfg.maxThrottle = mx;
      if (mc >= 900 && mc <= 1100) cfg.minCommand = mc;
      if (fs >= 1000 && fs <= 1800) cfg.failsafeThrottle = fs;
      cfg.magDeclination = decl;
      if (vs >= 10) cfg.vbatDivider = vs / 10.0f;
      cfg.vbatWarn1 = w1; cfg.vbatWarn2 = w2; cfg.vbatCrit = cr;
      break;
    }
    case MSP_ACC_CALIBRATION: { FcCommand c{CmdType::ACC_CAL, {0, 0, 0, 0}}; fcCommandSend(c); break; }
    case MSP_MAG_CALIBRATION: { FcCommand c{CmdType::MAG_CAL, {0, 0, 0, 0}}; fcCommandSend(c); break; }
    case MSP_RESET_CONF: {
      Settings d;
      settingsDefaults(d);                           // pehle temp me, phir copy (flight task ko
      memcpy(&cfg, &d, sizeof(Settings));            // aadhi-zero settings na dikhe)
      settingsRequestSave();
      break;
    }
    case MSP_SET_MOTOR: {
      if (!in.has(8)) { r.begin(cmd, true); break; }
      FcCommand c{CmdType::MOTOR_TEST, {0, 0, 0, 0}};
      for (int i = 0; i < 4; i++) c.v[i] = in.r16();
      fcCommandSend(c);
      break;
    }
    case MSP_EEPROM_WRITE:
      settingsRequestSave();
      break;
    case MSP_SET_RAW_RC:      // nRF remote use hota hai; app se RC nahi lete (safety)
    case MSP_SELECT_SETTING:
    case MSP_SET_HEAD:
      break;
    default:
      r.begin(cmd, true);
      break;
  }
  r.end();
}
