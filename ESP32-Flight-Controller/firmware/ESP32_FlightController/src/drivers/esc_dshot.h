#pragma once
#include <stdint.h>
// 1000..2000 us -> DShot 48..2047 (1000 = motor stop)
static inline uint16_t dshotValueFromUs(uint16_t us) {
  if (us <= 1000) return 0;
  if (us >= 2000) return 2047;
  return (uint16_t)(48 + ((uint32_t)(us - 1000) * 1999u) / 1000u);
}
// 11-bit value + telemetry bit + 4-bit CRC
static inline uint16_t dshotPacket(uint16_t value, bool telemetry) {
  uint16_t f = (uint16_t)((value << 1) | (telemetry ? 1 : 0));
  uint16_t crc = (f ^ (f >> 4) ^ (f >> 8)) & 0x0F;
  return (uint16_t)((f << 4) | crc);
}
bool escDshotInit();
void escDshotWrite(const uint16_t us[4]);
