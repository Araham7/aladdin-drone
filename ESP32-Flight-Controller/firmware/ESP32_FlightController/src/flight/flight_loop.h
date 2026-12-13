#pragma once
#include <stdint.h>
// Har 2 ms (500 Hz) flightTask se: sensors -> IMU -> RC -> state -> PID -> mixer -> motors
void flightInit(bool imuOk);
void flightStep(float dt, uint32_t nowUs);
