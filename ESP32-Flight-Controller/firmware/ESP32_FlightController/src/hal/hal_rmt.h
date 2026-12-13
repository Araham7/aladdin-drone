#pragma once
#include <stdint.h>
// RMT: DShot600 frames (sirf ESP32 Arduino core 3.x par).
// SimonK ESC par DShot nahi chalta -> ESC_PROTOCOL = ESC_PWM rakho.
bool halRmtDshotInit(const uint8_t pins[4]);
void halRmtDshotSend(uint8_t idx, uint16_t packet);   // 16-bit DShot packet
