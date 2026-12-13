#pragma once
#include <stdint.h>
#include "../shared/protocol.h"
// nRF ACK payload (remote ki OLED par): drone battery + armed/failsafe
void telemetryBuild(Telemetry& t, uint8_t lastSeq);
