#include "modes.h"
#include "../rx/rx.h"

uint32_t modesCompute(const uint16_t rc[RC_CHANS], const uint16_t act[CHECKBOXITEMS]) {
  uint16_t auxBits = 0;
  for (int a = 0; a < 4; a++)
    auxBits |= (uint16_t)(1u << (a * 3 + auxPosition(rc[AUX1_CH + a])));
  uint32_t mask = 0;
  for (int b = 0; b < CHECKBOXITEMS; b++)
    if (act[b] & auxBits) mask |= (1u << b);
  return mask;
}
