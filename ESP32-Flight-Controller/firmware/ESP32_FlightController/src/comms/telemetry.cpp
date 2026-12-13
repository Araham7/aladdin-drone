#include "telemetry.h"
#include "../core/state.h"
#include "../sensors/battery.h"

static bool    s_fsHappened = false;
static FcState s_prev = FcState::BOOT;

void telemetryBuild(Telemetry& t, uint8_t lastSeq) {
  Snapshot s;
  snapshotGet(s);
  if (s.state == FcState::FAILSAFE) s_fsHappened = true;
  if (s.state == FcState::ARMED && s_prev == FcState::DISARMED) s_fsHappened = false;  // naya arm
  s_prev = s.state;
  t.lastSeq = lastSeq;
  t.vbat_mV = (uint16_t)(batteryCentiVolt() * 10);
  t.status = ((s.state == FcState::ARMED || s.state == FcState::FAILSAFE) ? TEL_ARMED : 0) |
             (s_fsHappened ? TEL_FAILSAFE : 0);
}
