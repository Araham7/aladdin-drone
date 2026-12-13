#include "hal_uart.h"
#include <Arduino.h>
#include "../config.h"

void halGpsUartBegin(uint32_t baud) {
  Serial2.end();
  Serial2.setRxBufferSize(1024);
  Serial2.begin(baud, SERIAL_8N1, PIN_GPS_RX, PIN_GPS_TX);
}
int    halGpsUartAvailable() { return Serial2.available(); }
int    halGpsUartRead()      { return Serial2.read(); }
size_t halGpsUartWrite(const uint8_t* d, size_t n) { return Serial2.write(d, n); }
void   halGpsUartFlush()     { Serial2.flush(); }
