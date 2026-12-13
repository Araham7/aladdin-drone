#pragma once
#include <stdint.h>
#include "../shared/protocol.h"
bool nrfInit();
// true = ek packet padha (valid/invalid baad me check). wrongSize = size galat tha
bool nrfRead(RcPacket& pkt, bool& wrongSize);
void nrfSetAck(const Telemetry& t);
