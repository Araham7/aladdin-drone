#include "msp_custom.h"
#include "msp_commands.h"
#include "../core/scheduler.h"
#include "../settings/settings.h"
#include "../rx/rx_nrf24.h"

bool mspCustomHandle(uint8_t cmd, const uint8_t* payload, uint8_t len, MspReply& r, const Snapshot& s) {
  MspReader in(payload, len);
  bool disarmed = s.state == FcState::DISARMED;
  switch (cmd) {
    case MSP_ESC_CALIBRATE: {
      // Props UTAAR KE! Step 1 = sab 2000 (phir battery lagao), 2 = sab 1000, 0 = exit
      if (!disarmed || !in.has(2) || in.r8() != 0xA5) { r.begin(cmd, true); r.end(); return true; }
      uint8_t step = in.r8();
      if (step > 2) { r.begin(cmd, true); r.end(); return true; }
      FcCommand c{CmdType::ESC_CAL, {step, 0, 0, 0}};
      fcCommandSend(c);
      r.begin(cmd); r.w8(step); r.end();
      return true;
    }
    case MSP_LINK_STATS: {
      RxStats st = rxStats();
      r.begin(cmd);
      r.w16(st.pps); r.w16(st.lostPerSec); r.w16(st.badPerSec); r.w16(st.failsafeCount); r.w8(st.linkQuality);
      r.end();
      return true;
    }
    case MSP_FAILSAFE_CFG: {
      if (len >= 6) {
        if (!disarmed) { r.begin(cmd, true); r.end(); return true; }
        uint16_t landMs = in.r16(), thr = in.r16();
        uint8_t rth = in.r8(), alt = in.r8();
        if (landMs >= 3000 && landMs <= 60000) g_settings.failsafeLandMs = landMs;
        if (thr >= 1000 && thr <= 1800) g_settings.failsafeThrottle = thr;
        g_settings.rthEnabled = rth ? 1 : 0;
        if (alt >= 5 && alt <= 120) g_settings.rthAltM = alt;
      }
      r.begin(cmd);
      r.w16(g_settings.failsafeLandMs); r.w16(g_settings.failsafeThrottle);
      r.w8(g_settings.rthEnabled); r.w8(g_settings.rthAltM);
      r.end();
      return true;
    }
    case MSP_TUNE_STATE:
      r.begin(cmd);
      r.w8(s.tuneActive); r.w8(g_settings.pid[PIDROLL][0]); r.w8(g_settings.pid[PIDPITCH][0]);
      r.end();
      return true;
    case MSP_ARM_BLOCK:
      r.begin(cmd); r.w16(s.armBlock); r.w8((uint8_t)s.state); r.end();
      return true;
  }
  return false;
}
