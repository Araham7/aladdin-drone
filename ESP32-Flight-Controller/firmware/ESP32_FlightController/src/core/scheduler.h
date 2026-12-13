#pragma once
#include <stdint.h>

// Dusre tasks (app / MSP) se flightTask ko commands (FreeRTOS queue)
enum class CmdType : uint8_t { ACC_CAL, MAG_CAL, GYRO_CAL, MOTOR_TEST, ESC_CAL };
struct FcCommand {
  CmdType  type;
  uint16_t v[4];
};
bool fcCommandSend(const FcCommand& c);      // kisi bhi task se (non-blocking)
bool fcCommandReceive(FcCommand& c);         // sirf flightTask

// Sab init + saare tasks start (setup() se)
void schedulerStart();
