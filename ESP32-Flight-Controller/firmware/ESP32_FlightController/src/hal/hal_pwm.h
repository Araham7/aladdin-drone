#pragma once
#include <stdint.h>
// LEDC PWM for ESC (4 outputs)
bool halPwmInit(const uint8_t pins[4], uint32_t freqHz, uint8_t resBits);
void halPwmWriteUs(uint8_t idx, uint16_t us);
