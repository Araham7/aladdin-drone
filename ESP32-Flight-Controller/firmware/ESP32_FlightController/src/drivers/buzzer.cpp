#include "buzzer.h"
#include <Arduino.h>
#include "../config.h"

// Pattern: ON/OFF durations, 50 ms units, 0 = end
static const uint8_t P_BOOT[]       = {2, 0};
static const uint8_t P_GYRO_OK[]    = {2, 2, 2, 0};
static const uint8_t P_ARM[]        = {8, 0};
static const uint8_t P_DISARM[]     = {2, 2, 2, 0};
static const uint8_t P_ARM_FAIL[]   = {1, 1, 1, 1, 1, 0};
static const uint8_t P_SAVED[]      = {1, 0};
static const uint8_t P_DEFAULTS[]   = {8, 4, 8, 4, 8, 0};
static const uint8_t P_TUNE_ENTER[] = {2, 2, 2, 2, 2, 0};
static const uint8_t P_TUNE_UP[]    = {1, 0};
static const uint8_t P_TUNE_DOWN[]  = {3, 0};
static const uint8_t P_TUNE_EXIT[]  = {6, 0};
static const uint8_t P_CAL_DONE[]   = {1, 1, 1, 1, 4, 0};
static const uint8_t P_HOME_SET[]   = {1, 1, 4, 0};
static const uint8_t P_GYRO_RETRY[] = {4, 0};

static const uint8_t* const PATTERNS[(int)Beep::COUNT] = {
  nullptr, P_BOOT, P_GYRO_OK, P_ARM, P_DISARM, P_ARM_FAIL, P_SAVED, P_DEFAULTS,
  P_TUNE_ENTER, P_TUNE_UP, P_TUNE_DOWN, P_TUNE_EXIT, P_CAL_DONE, P_HOME_SET, P_GYRO_RETRY
};

static volatile uint8_t s_req = 0;
static volatile uint8_t s_alarm = 0;
static const uint8_t* s_pat = nullptr;
static uint8_t  s_step = 0;
static uint32_t s_stepEnd = 0;

void buzzerInit() {
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_BUZZER, LOW);
}

void buzzerPlay(Beep b)       { s_req = (uint8_t)b; }
void buzzerSetAlarm(Alarm a)  { s_alarm = (uint8_t)a; }

void buzzerUpdate(uint32_t nowMs) {
  uint8_t r = s_req;
  if (r) {
    s_req = 0;
    if (r < (uint8_t)Beep::COUNT && PATTERNS[r]) {
      s_pat = PATTERNS[r]; s_step = 0;
      s_stepEnd = nowMs + s_pat[0] * 50u;
    }
  }
  if (s_pat) {                                   // one-shot pattern chal raha hai
    if ((int32_t)(nowMs - s_stepEnd) >= 0) {
      s_step++;
      if (s_pat[s_step] == 0) { s_pat = nullptr; }
      else s_stepEnd = nowMs + s_pat[s_step] * 50u;
    }
    digitalWrite(PIN_BUZZER, (s_pat && (s_step % 2 == 0)) ? HIGH : LOW);
    return;
  }
  bool on = false;
  switch ((Alarm)s_alarm) {
    case Alarm::FAILSAFE: on = (nowMs / 100) % 2;        break;   // tez
    case Alarm::BAT_CRIT: on = (nowMs / 150) % 3 != 2;   break;
    case Alarm::BAT_LOW:  on = (nowMs % 2000) < 150;     break;   // har 2 s
    case Alarm::BEEPER:   on = (nowMs / 200) % 2;        break;
    default: break;
  }
  digitalWrite(PIN_BUZZER, on ? HIGH : LOW);
}
