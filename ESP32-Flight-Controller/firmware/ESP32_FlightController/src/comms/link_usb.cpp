#include "link_usb.h"
#include <Arduino.h>
#include "../config.h"

void linkUsbInit() { /* Serial.begin scheduler me hota hai */ }

int linkUsbRead(uint8_t* buf, int max) {
  int n = 0;
  while (n < max && Serial.available() > 0) buf[n++] = (uint8_t)Serial.read();
  return n;
}

void linkUsbWrite(const uint8_t* d, size_t n) {
  if (Serial.availableForWrite() >= (int)n) Serial.write(d, n);   // kabhi block nahi
}
