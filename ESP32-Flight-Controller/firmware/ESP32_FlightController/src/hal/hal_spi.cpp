#include "hal_spi.h"
#include <Arduino.h>
#include <SPI.h>
#include "../config.h"

void halSpiInit() {
  SPI.begin(18, 19, 23, PIN_NRF_CSN);
}
