#include "hal_rmt.h"
#include <Arduino.h>
#include <esp_arduino_version.h>

#if ESP_ARDUINO_VERSION_MAJOR >= 3
// 40 MHz resolution -> 25 ns tick. DShot600 bit = 1.667 us = 67 ticks
static const uint32_t RMT_HZ   = 40000000;
static const uint16_t T_BIT    = 67;
static const uint16_t T1_HIGH  = 50;   // "1": 1.25 us HIGH
static const uint16_t T0_HIGH  = 25;   // "0": 0.625 us HIGH
static uint8_t s_pins[4];
static bool    s_ok = false;

bool halRmtDshotInit(const uint8_t pins[4]) {
  s_ok = true;
  for (int i = 0; i < 4; i++) {
    s_pins[i] = pins[i];
    s_ok &= rmtInit(pins[i], RMT_TX_MODE, RMT_MEM_NUM_BLOCKS_1, RMT_HZ);
  }
  return s_ok;
}

void halRmtDshotSend(uint8_t idx, uint16_t packet) {
  if (!s_ok || idx > 3) return;
  rmt_data_t sym[16];
  for (int b = 0; b < 16; b++) {
    bool one = packet & (0x8000 >> b);
    uint16_t hi = one ? T1_HIGH : T0_HIGH;
    sym[b].level0 = 1;  sym[b].duration0 = hi;
    sym[b].level1 = 0;  sym[b].duration1 = T_BIT - hi;
  }
  rmtWriteAsync(s_pins[idx], sym, 16);
}
#else
bool halRmtDshotInit(const uint8_t pins[4]) { (void)pins; return false; }
void halRmtDshotSend(uint8_t idx, uint16_t packet) { (void)idx; (void)packet; }
#endif
