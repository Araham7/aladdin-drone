#pragma once
#include <stdint.h>
bool  baroInit();
bool  baroAvailable();
void  baroRead(float dt);      // flightTask ke I2C slot me (~50 Hz)
void  baroSetGround();         // arm karte waqt: abhi ki height = 0
float baroAltCm();             // ground se
float baroVarioCms();
