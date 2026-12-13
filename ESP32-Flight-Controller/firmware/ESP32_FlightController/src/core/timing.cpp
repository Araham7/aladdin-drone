#include "timing.h"

static volatile uint16_t s_cycle = 0, s_max = 0, s_work = 0;
static uint16_t s_maxAcc = 0;
static uint32_t s_winStart = 0;

void timingRecord(uint32_t c, uint32_t nowMs) {
  uint16_t v = c > 65535 ? 65535 : (uint16_t)c;
  s_cycle = v;
  if (v > s_maxAcc) s_maxAcc = v;
  if (nowMs - s_winStart >= 1000) { s_max = s_maxAcc; s_maxAcc = 0; s_winStart = nowMs; }
}
void     timingRecordWork(uint32_t w) { s_work = w > 65535 ? 65535 : (uint16_t)w; }
uint16_t timingCycleUs()    { return s_cycle; }
uint16_t timingCycleMaxUs() { return s_max; }
uint16_t timingWorkUs()     { return s_work; }
