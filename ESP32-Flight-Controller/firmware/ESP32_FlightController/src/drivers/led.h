#pragma once
#include <stdint.h>
enum class LedMode : uint8_t { OFF, CALIBRATING, DISARMED, ARMED, FAILSAFE, ERROR };
void ledInit();
void ledSet(LedMode m);
void ledUpdate(uint32_t nowMs);
