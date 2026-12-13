#pragma once
#include <stdint.h>
#include "../core/state.h"

struct ArmInputs {
  bool     switchWasOff;
  uint16_t throttleRc;
  float    roll, pitch;
  bool     imuOk;
  bool     gyroCalibrated;
  bool     accCalibrated;
  bool     rxFailsafe;
  bool     batteryCritical;
  bool     motorTestOrEscCal;
  uint16_t cycleMaxUs;
  bool     sensorCalibrating;
  bool     tuning;
};
uint16_t armingCheck(const ArmInputs& in);    // 0 = arm kar sakte ho

struct CrashDetector { uint32_t since = 0; };
// true = 80 deg se zyada 1 s tak -> disarm
bool crashCheck(CrashDetector& c, float roll, float pitch, uint32_t nowMs);
