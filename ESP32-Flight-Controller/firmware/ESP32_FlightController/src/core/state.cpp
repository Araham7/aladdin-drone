#include "state.h"
#include <Arduino.h>

static portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;
static Snapshot s_snap;
volatile uint32_t g_flightLoopCount = 0;

void snapshotPublish(const Snapshot& s) {
  portENTER_CRITICAL(&s_mux);
  s_snap = s;
  portEXIT_CRITICAL(&s_mux);
}

void snapshotGet(Snapshot& out) {
  portENTER_CRITICAL(&s_mux);
  out = s_snap;
  portEXIT_CRITICAL(&s_mux);
}

const char* stateName(FcState s) {
  switch (s) {
    case FcState::BOOT:        return "BOOT";
    case FcState::CALIBRATING: return "CALIBRATING";
    case FcState::DISARMED:    return "DISARMED";
    case FcState::ARMED:       return "ARMED";
    case FcState::FAILSAFE:    return "FAILSAFE";
  }
  return "?";
}
