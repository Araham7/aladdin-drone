#pragma once
#include <stdint.h>

// Ek baar bajne wale patterns
enum class Beep : uint8_t {
  NONE = 0, BOOT, GYRO_OK, ARM, DISARM, ARM_FAIL, SAVED, DEFAULTS,
  TUNE_ENTER, TUNE_UP, TUNE_DOWN, TUNE_EXIT, CAL_DONE, HOME_SET, GYRO_RETRY,
  COUNT
};
// Lagatar alarm (sabse zaroori wala jeetta hai)
enum class Alarm : uint8_t { NONE = 0, BEEPER, BAT_LOW, BAT_CRIT, FAILSAFE };

void buzzerInit();
void buzzerPlay(Beep b);          // kisi bhi task se (atomic request)
void buzzerSetAlarm(Alarm a);
void buzzerUpdate(uint32_t nowMs);   // housekeepingTask, ~50 Hz
