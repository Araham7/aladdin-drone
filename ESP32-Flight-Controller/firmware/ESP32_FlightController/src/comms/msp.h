#pragma once
#include <stdint.h>
#include "msp_frame.h"
// Ek request ka jawab reply me likho (mspTask se)
void mspHandle(uint8_t cmd, const uint8_t* payload, uint8_t len, MspReply& reply);
