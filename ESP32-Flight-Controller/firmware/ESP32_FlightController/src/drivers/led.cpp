#include "led.h"
#include <Arduino.h>
#include "../config.h"

static volatile uint8_t s_mode = (uint8_t)LedMode::OFF;

void ledInit() { pinMode(PIN_LED, OUTPUT); digitalWrite(PIN_LED, LOW); }
void ledSet(LedMode m) { s_mode = (uint8_t)m; }

void ledUpdate(uint32_t t) {
  bool on = false;
  switch ((LedMode)s_mode) {
    case LedMode::CALIBRATING: on = (t / 50) % 2;   break;   // bahut tez
    case LedMode::DISARMED:    on = (t % 1000) < 100; break; // dheere blink
    case LedMode::ARMED:       on = true;           break;   // solid
    case LedMode::FAILSAFE:    on = (t / 100) % 2;  break;   // tez
    case LedMode::ERROR:       on = (t % 600) < 300; break;
    default: break;
  }
  digitalWrite(PIN_LED, on ? HIGH : LOW);
}
