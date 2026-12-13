// =====================================================================
//  ESP32 Flight Controller (MultiWii logic ka ESP32 port)
//  Based on MultiWii (Alexandre Dubus and contributors) - GPL v3
// =====================================================================
#include <Arduino.h>
#include "core/scheduler.h"

void setup() {
  schedulerStart();          // init + saare FreeRTOS tasks
}

void loop() {
  vTaskDelete(nullptr);      // Arduino loop ki zarurat nahi (sab tasks me hai)
}
