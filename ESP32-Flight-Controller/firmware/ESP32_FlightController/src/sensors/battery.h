#pragma once
#include <stdint.h>
enum class BatState : uint8_t { NOT_PRESENT, OK, WARN, CRITICAL };   // (LOW naam Arduino macro hai)
void     batteryInit();
void     batteryUpdate(uint32_t nowMs);   // housekeepingTask
uint16_t batteryCentiVolt();               // 0.01 V
uint8_t  batteryDeciVolt();                // 0.1 V (MSP_ANALOG)
BatState batteryState();
