#pragma once
#include <stdint.h>
#define BMP_ADDR 0x76
bool bmpInit();
bool bmpRead(float& pressurePa, float& tempC);
