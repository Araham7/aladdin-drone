#pragma once
#include <stdint.h>
#include "../core/types.h"
#include "../shared/protocol.h"

struct RxStats {
  uint16_t pps;            // packets / second
  uint16_t lostPerSec;
  uint16_t badPerSec;
  uint16_t failsafeCount;
  uint8_t  linkQuality;    // 0..100 (pps / 50)
};

bool    rxInit();                                  // nRF24 init
void    rxPoll(uint32_t nowMs);                    // rxTask: packets padho + ACK
void    rxGet(uint16_t rc[RC_CHANS], bool& failsafe, bool& everReceived);  // thread-safe copy
RxStats rxStats();
