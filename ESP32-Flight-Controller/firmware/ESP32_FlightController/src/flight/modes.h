#pragma once
#include <stdint.h>
#include "../core/types.h"
#include "../settings/settings.h"
// AUX switch positions se kaunse boxes ON hain (bitmask, bit = Box)
uint32_t modesCompute(const uint16_t rc[RC_CHANS], const uint16_t activate[CHECKBOXITEMS]);
static inline bool boxOn(uint32_t mask, Box b) { return (mask >> b) & 1u; }
