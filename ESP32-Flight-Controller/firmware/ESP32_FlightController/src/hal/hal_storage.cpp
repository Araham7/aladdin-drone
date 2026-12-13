#include "hal_storage.h"
#include <Arduino.h>
#include <Preferences.h>

bool halStorageRead(const char* key, void* buf, size_t len) {
  Preferences p;
  if (!p.begin("fc", true)) return false;
  size_t n = p.getBytes(key, buf, len);
  p.end();
  return n == len;
}

bool halStorageWrite(const char* key, const void* buf, size_t len) {
  Preferences p;
  if (!p.begin("fc", false)) return false;
  size_t n = p.putBytes(key, buf, len);
  p.end();
  return n == len;
}
