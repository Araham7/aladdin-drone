#include "esc_dshot.h"
#include "../config.h"
#include "../hal/hal_rmt.h"

bool escDshotInit() {
  const uint8_t pins[4] = {PIN_MOTOR1, PIN_MOTOR2, PIN_MOTOR3, PIN_MOTOR4};
  return halRmtDshotInit(pins);
}

void escDshotWrite(const uint16_t us[4]) {
  for (int i = 0; i < 4; i++) halRmtDshotSend(i, dshotPacket(dshotValueFromUs(us[i]), false));
}
