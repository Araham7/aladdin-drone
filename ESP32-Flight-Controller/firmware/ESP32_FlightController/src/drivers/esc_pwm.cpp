#include "esc_pwm.h"
#include "../config.h"
#include "../hal/hal_pwm.h"

bool escPwmInit() {
  const uint8_t pins[4] = {PIN_MOTOR1, PIN_MOTOR2, PIN_MOTOR3, PIN_MOTOR4};
  bool ok = halPwmInit(pins, ESC_PWM_HZ, 16);
  for (int i = 0; i < 4; i++) halPwmWriteUs(i, MINCOMMAND);
  return ok;
}

void escPwmWrite(const uint16_t us[4]) {
  for (int i = 0; i < 4; i++) halPwmWriteUs(i, us[i]);
}
