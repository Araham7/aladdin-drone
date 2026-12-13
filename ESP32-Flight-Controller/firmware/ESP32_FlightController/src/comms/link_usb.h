#pragma once
#include <stdint.h>
#include <stddef.h>
void linkUsbInit();
int  linkUsbRead(uint8_t* buf, int max);
void linkUsbWrite(const uint8_t* d, size_t n);
