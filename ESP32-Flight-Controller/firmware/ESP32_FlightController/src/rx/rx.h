#pragma once
// RC processing (hardware-free): rcData -> rcCommand (MultiWii expo / throttle curve)
#include <stdint.h>
#include "../core/types.h"
#include "../settings/settings.h"

// rcCommand[ROLL/PITCH/YAW] = -500..500 (expo + rcRate), rcCommand[THROTTLE] = minThrottle..maxThrottle
void    rcCompute(const uint16_t rc[RC_CHANS], const Settings& s, int16_t rcCommand[4]);
uint8_t auxPosition(uint16_t v);          // 0 low (<1300), 1 mid, 2 high (>1700)
