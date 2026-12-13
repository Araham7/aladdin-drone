#pragma once
#include <stdint.h>
#include <stddef.h>
bool linkBtInit();
int  linkBtRead(uint8_t* buf, int max);
void linkBtWrite(const uint8_t* d, size_t n);
bool linkBtConnected();
