#include "hal_adc.h"
#include <Arduino.h>

void halAdcInit(uint8_t pin) {
  analogReadResolution(12);
  analogSetPinAttenuation(pin, ADC_11db);
}
uint32_t halAdcReadMv(uint8_t pin) { return analogReadMilliVolts(pin); }
