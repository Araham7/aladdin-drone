#pragma once
// Factory defaults (MultiWii 2.4 ke default PID / rates)
#include "settings.h"

//                              P8   I8   D8
static const uint8_t DEFAULT_PID[PIDITEMS][3] = {
  /* ROLL  */                 { 33,  30,  23 },
  /* PITCH */                 { 33,  30,  23 },
  /* YAW   */                 { 68,  45,   0 },
  /* ALT   */                 { 64,  25,  24 },
  /* Pos   */                 { 11,   0,   0 },
  /* PosR  */                 { 20,   8,  45 },
  /* NavR  */                 { 14,  20,  80 },
  /* LEVEL */                 { 90,  10, 100 },
  /* MAG   */                 { 40,   0,   0 },
  /* VEL   */                 {  0,   0,   0 },
};

// Box activation bits: AUXn (n = 0..3) ke liye  low = bit 3n, mid = 3n+1, high = 3n+2
#define AUXBIT(aux, pos)  ((uint16_t)1 << ((aux) * 3 + (pos)))
enum { AUX_LOW = 0, AUX_MID = 1, AUX_HIGH = 2 };

static inline void defaultActivation(uint16_t act[CHECKBOXITEMS]) {
  for (int i = 0; i < CHECKBOXITEMS; i++) act[i] = 0;
  act[BOXARM]   = AUXBIT(0, AUX_HIGH);                       // AUX1 upar = ARM
  act[BOXANGLE] = AUXBIT(1, AUX_LOW) | AUXBIT(1, AUX_MID);   // AUX2 upar/beech = ANGLE
  // AUX2 neeche = koi box nahi = ACRO
  // v2/v3 me app se: BARO, HORIZON, GPS HOLD, GPS HOME
}
