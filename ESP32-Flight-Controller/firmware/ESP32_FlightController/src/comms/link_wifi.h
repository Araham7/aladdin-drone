#pragma once
#include <stdint.h>
#include <stddef.h>
bool linkWifiInit();          // AP "ESP32_FC", TCP 23, IP 192.168.4.1
int  linkWifiRead(uint8_t* buf, int max);
void linkWifiWrite(const uint8_t* d, size_t n);
bool linkWifiConnected();
