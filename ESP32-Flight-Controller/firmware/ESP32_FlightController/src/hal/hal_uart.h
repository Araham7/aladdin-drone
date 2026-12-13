#pragma once
#include <stdint.h>
#include <stddef.h>
// UART2 = GPS (RX 16, TX 17)
void   halGpsUartBegin(uint32_t baud);
int    halGpsUartAvailable();
int    halGpsUartRead();
size_t halGpsUartWrite(const uint8_t* data, size_t len);
void   halGpsUartFlush();
