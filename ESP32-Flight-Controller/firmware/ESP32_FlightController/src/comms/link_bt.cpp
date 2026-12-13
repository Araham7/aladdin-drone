#include "link_bt.h"
#include <Arduino.h>
#include "../config.h"

#if USE_BLUETOOTH
#include <BluetoothSerial.h>
#if !defined(CONFIG_BT_ENABLED) || !defined(CONFIG_BLUEDROID_ENABLED)
#error "Bluetooth Classic is board par enable nahi hai (ESP32-WROOM-32 chahiye)"
#endif
static BluetoothSerial s_bt;
static bool s_ok = false;

bool linkBtInit() { s_ok = s_bt.begin(BT_NAME); return s_ok; }

int linkBtRead(uint8_t* buf, int max) {
  if (!s_ok) return 0;
  int n = 0;
  while (n < max && s_bt.available() > 0) buf[n++] = (uint8_t)s_bt.read();
  return n;
}

void linkBtWrite(const uint8_t* d, size_t n) {
  if (s_ok && s_bt.hasClient()) s_bt.write(d, n);
}
bool linkBtConnected() { return s_ok && s_bt.hasClient(); }
#else
bool linkBtInit() { return false; }
int  linkBtRead(uint8_t*, int) { return 0; }
void linkBtWrite(const uint8_t*, size_t) {}
bool linkBtConnected() { return false; }
#endif
