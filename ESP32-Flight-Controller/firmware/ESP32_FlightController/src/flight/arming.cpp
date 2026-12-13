#include "arming.h"
#include <math.h>
#include "../config.h"

uint16_t armingCheck(const ArmInputs& in) {
  uint16_t b = 0;
  if (!in.switchWasOff)                       b |= ARMBLK_SWITCH_RESET;
  if (in.throttleRc >= MINCHECK)              b |= ARMBLK_THROTTLE;
  if (fabsf(in.roll) > ARM_MAX_ANGLE || fabsf(in.pitch) > ARM_MAX_ANGLE) b |= ARMBLK_ANGLE;
  if (!in.imuOk)                              b |= ARMBLK_NO_IMU;
  if (!in.gyroCalibrated)                     b |= ARMBLK_GYRO_CAL;
  if (!in.accCalibrated)                      b |= ARMBLK_ACC_CAL;
  if (in.rxFailsafe)                          b |= ARMBLK_RX;
  if (in.batteryCritical)                     b |= ARMBLK_BATTERY;
  if (in.motorTestOrEscCal)                   b |= ARMBLK_MOTOR_TEST;
  if (in.cycleMaxUs > (1000000 / LOOP_HZ) * 5 / 4) b |= ARMBLK_LOOP_TIME;
  if (in.sensorCalibrating)                   b |= ARMBLK_CALIBRATING;
  if (in.tuning)                              b |= ARMBLK_TUNING;
  return b;
}

bool crashCheck(CrashDetector& c, float roll, float pitch, uint32_t nowMs) {
  if (fabsf(roll) > CRASH_ANGLE || fabsf(pitch) > CRASH_ANGLE) {
    if (!c.since) c.since = nowMs ? nowMs : 1;
    return nowMs - c.since >= 1000;
  }
  c.since = 0;
  return false;
}
