#pragma once
#include <stdint.h>
#include "types.h"

enum class FcState : uint8_t { BOOT = 0, CALIBRATING, DISARMED, ARMED, FAILSAFE };
enum class FsPhase : uint8_t { NONE = 0, LAND, RTH };

// Arm kyun nahi ho raha (bitmask) -> MSP_STATUS / custom + beep
enum ArmBlock : uint16_t {
  ARMBLK_SWITCH_RESET = 1 << 0,   // boot ke baad ARM switch OFF nahi dekha
  ARMBLK_THROTTLE     = 1 << 1,
  ARMBLK_ANGLE        = 1 << 2,
  ARMBLK_GYRO_CAL     = 1 << 3,
  ARMBLK_ACC_CAL      = 1 << 4,
  ARMBLK_RX           = 1 << 5,
  ARMBLK_BATTERY      = 1 << 6,
  ARMBLK_MOTOR_TEST   = 1 << 7,   // motor test / ESC calibration chal raha
  ARMBLK_LOOP_TIME    = 1 << 8,
  ARMBLK_CALIBRATING  = 1 << 9,   // ACC / MAG calibration chal rahi
  ARMBLK_TUNING       = 1 << 10,
  ARMBLK_NO_IMU       = 1 << 11,
};

// flightTask har loop me ye copy publish karta hai; baaki tasks padhte hain
struct Snapshot {
  float    angle[2];          // ROLL, PITCH (deg)
  float    heading;           // -180..180
  float    rate[3];           // deg/s
  int16_t  accAdc[3], gyroAdc[3], magAdc[3];
  uint16_t motor[4];
  uint16_t rc[RC_CHANS];
  int16_t  rcCommand[4];
  int32_t  altCm;
  int16_t  varioCms;
  uint16_t cycleUs, cycleMaxUs;
  uint16_t i2cErrors;
  uint16_t sensors;           // bit0 ACC, bit1 BARO, bit2 MAG, bit3 GPS
  uint32_t boxActive;         // jo modes chal rahe hain (bit = Box)
  FcState  state;
  FsPhase  fsPhase;
  uint16_t armBlock;
  uint8_t  rxFailsafe;
  uint8_t  tuneActive;
  uint8_t  escCalStep;
  uint32_t loopCount;
  int16_t  debug[4];
};

void        snapshotPublish(const Snapshot& s);
void        snapshotGet(Snapshot& out);
const char* stateName(FcState s);

// Flight loop zinda hai? (software watchdog)
extern volatile uint32_t g_flightLoopCount;
