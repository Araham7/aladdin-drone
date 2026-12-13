#pragma once
#include <stdint.h>
void     timingRecord(uint32_t cycleUs, uint32_t nowMs);   // flightTask
uint16_t timingCycleUs();      // last
uint16_t timingCycleMaxUs();   // pichhle 1 s ka max
uint16_t timingWorkUs();       // loop ka asli kaam (busy time)
void     timingRecordWork(uint32_t workUs);
