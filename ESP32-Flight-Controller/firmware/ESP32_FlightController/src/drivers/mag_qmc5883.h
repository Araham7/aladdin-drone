#pragma once
#include <stdint.h>
#define QMC_ADDR 0x0D
bool qmcInit();
bool qmcRead(int16_t m[3]);   // X, Y, Z (chip frame)
