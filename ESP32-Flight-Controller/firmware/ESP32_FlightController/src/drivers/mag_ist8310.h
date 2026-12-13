#pragma once
#include <stdint.h>
// IST8310 compass (Holybro M8N / M9N GPS, Pixhawk GPS modules). Address 0x0E
#define IST_ADDR 0x0E
bool istInit();
bool istRead(int16_t m[3]);   // X, Y, Z (chip frame). Har read agla measurement start karta hai
