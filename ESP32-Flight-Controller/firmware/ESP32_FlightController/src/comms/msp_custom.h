#pragma once
#include <stdint.h>
#include "msp_frame.h"
#include "../core/state.h"
// Custom commands 50-99. true = handle kiya (reply likha)
bool mspCustomHandle(uint8_t cmd, const uint8_t* payload, uint8_t len, MspReply& r, const Snapshot& s);
