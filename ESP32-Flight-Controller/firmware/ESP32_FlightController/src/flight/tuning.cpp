#include "tuning.h"

static uint8_t step(uint8_t p, bool up) {
  int d = p / 20;                 // ~5%
  if (d < 1) d = 1;
  int v = up ? p + d : p - d;
  if (v < 1) v = 1;
  if (v > 200) v = 200;
  return (uint8_t)v;
}

TuneEvent tuningUpdate(Tuning& t, const uint16_t rc[RC_CHANS], bool disarmed,
                       Settings& s, uint32_t nowMs) {
  bool b1 = rc[AUX3_CH] > 1700, b2 = rc[AUX4_CH] > 1700;
  TuneEvent ev = TuneEvent::NONE;
  if (!disarmed) {                       // udte hue kuch nahi badlega
    if (t.active) { t.active = false; settingsRequestSave(); ev = TuneEvent::EXIT; }
    t.prev1 = b1; t.prev2 = b2; t.bothSince = 0;
    return ev;
  }
  if (b1 && b2) {
    if (!t.bothSince) { t.bothSince = nowMs ? nowMs : 1; t.bothFired = false; }
    if (!t.bothFired && nowMs - t.bothSince >= 2000) {
      t.bothFired = true;
      t.active = !t.active;
      if (!t.active) settingsRequestSave();
      ev = t.active ? TuneEvent::ENTER : TuneEvent::EXIT;
    }
  } else {
    t.bothSince = 0;
    if (t.active) {
      // button chhodne par (falling edge) step, taaki "dono" combo se galti na ho
      if (t.prev1 && !b1 && !b2 && !t.bothFired) {
        s.pid[PIDROLL][0] = step(s.pid[PIDROLL][0], true);
        s.pid[PIDPITCH][0] = step(s.pid[PIDPITCH][0], true);
        ev = TuneEvent::UP;
      } else if (t.prev2 && !b2 && !b1 && !t.bothFired) {
        s.pid[PIDROLL][0] = step(s.pid[PIDROLL][0], false);
        s.pid[PIDPITCH][0] = step(s.pid[PIDPITCH][0], false);
        ev = TuneEvent::DOWN;
      }
    }
    if (!b1 && !b2) t.bothFired = false;
  }
  t.prev1 = b1; t.prev2 = b2;
  return ev;
}
