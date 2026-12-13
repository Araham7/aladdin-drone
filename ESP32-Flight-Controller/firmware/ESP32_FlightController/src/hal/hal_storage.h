#pragma once
#include <stddef.h>
// NVS (Preferences), namespace "fc". Flight task se kabhi call mat karo.
bool halStorageRead(const char* key, void* buf, size_t len);
bool halStorageWrite(const char* key, const void* buf, size_t len);
