#pragma once
#include <stdint.h>
void     halAdcInit(uint8_t pin);
uint32_t halAdcReadMv(uint8_t pin);   // calibrated millivolts
