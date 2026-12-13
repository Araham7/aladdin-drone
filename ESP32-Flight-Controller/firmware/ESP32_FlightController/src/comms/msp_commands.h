#pragma once
// MSP v1 command IDs (MultiWii 2.4)
#define MSP_IDENT                100
#define MSP_STATUS               101
#define MSP_RAW_IMU              102
#define MSP_SERVO                103
#define MSP_MOTOR                104
#define MSP_RC                   105
#define MSP_RAW_GPS              106
#define MSP_COMP_GPS             107
#define MSP_ATTITUDE             108
#define MSP_ALTITUDE             109
#define MSP_ANALOG               110
#define MSP_RC_TUNING            111
#define MSP_PID                  112
#define MSP_BOX                  113
#define MSP_MISC                 114
#define MSP_MOTOR_PINS           115
#define MSP_BOXNAMES             116
#define MSP_PIDNAMES             117
#define MSP_BOXIDS               119

#define MSP_SET_RAW_RC           200
#define MSP_SET_PID              202
#define MSP_SET_BOX              203
#define MSP_SET_RC_TUNING        204
#define MSP_ACC_CALIBRATION      205
#define MSP_MAG_CALIBRATION      206
#define MSP_SET_MISC             207
#define MSP_RESET_CONF           208
#define MSP_SELECT_SETTING       210
#define MSP_SET_HEAD             211
#define MSP_SET_MOTOR            214
#define MSP_EEPROM_WRITE         250
#define MSP_DEBUG                254

// Hamare custom commands (50-99)
#define MSP_ESC_CALIBRATE        50   // payload: 0xA5, step (0 exit, 1 HIGH, 2 LOW)
#define MSP_LINK_STATS           51   // nRF link stats
#define MSP_FAILSAFE_CFG         52   // bina payload = get, payload ke saath = set
#define MSP_TUNE_STATE           53   // remote tuning state
#define MSP_ARM_BLOCK            54   // arm kyun nahi ho raha (bitmask)
