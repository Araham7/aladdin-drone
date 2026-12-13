#pragma once
#include <stdint.h>
bool escPwmInit();                       // turant 1000 us
void escPwmWrite(const uint16_t us[4]);
