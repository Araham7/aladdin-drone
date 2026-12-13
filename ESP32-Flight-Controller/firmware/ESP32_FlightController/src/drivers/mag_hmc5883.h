#pragma once
#include <stdint.h>
#define HMC_ADDR 0x1E
bool hmcInit();
bool hmcRead(int16_t m[3]);   // X, Y, Z (chip frame)
