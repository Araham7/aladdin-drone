#pragma once
#include <stdint.h>
#include "../core/types.h"
// Stick commands (sirf DISARMED). 2 second pakad ke rakho.
enum class StickCmd : uint8_t { NONE, GYRO_CAL, ACC_CAL };
StickCmd rcStickCommand(const uint16_t rc[RC_CHANS], uint32_t nowMs);
