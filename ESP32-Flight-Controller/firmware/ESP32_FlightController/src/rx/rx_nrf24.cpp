#include "rx_nrf24.h"
#include <Arduino.h>
#include "../config.h"
#include "../drivers/nrf24_radio.h"
#include "../comms/telemetry.h"

static portMUX_TYPE s_mux = portMUX_INITIALIZER_UNLOCKED;
static uint16_t s_rc[RC_CHANS] = {1500, 1500, 1500, 1000, 1000, 1000, 1000, 1000};
static uint32_t s_lastRxMs = 0;
static bool     s_ever = false;
static bool     s_fsLatched = true;
static uint8_t  s_prevSeq = 0;
static uint16_t s_good = 0, s_lost = 0, s_bad = 0;
static RxStats  s_stats = {0, 0, 0, 0, 0};
static uint32_t s_statMs = 0;

bool rxInit() { return nrfInit(); }

void rxPoll(uint32_t nowMs) {
  RcPacket p;
  bool wrong;
  int guard = 8;
  while (guard-- > 0 && nrfRead(p, wrong)) {
    if (wrong || !rcPacketValid(p)) { s_bad++; continue; }
    if (s_ever) s_lost += (uint8_t)(p.seq - s_prevSeq - 1);
    s_prevSeq = p.seq;
    portENTER_CRITICAL(&s_mux);
    for (int i = 0; i < RC_CHANS; i++) s_rc[i] = p.ch[i];
    s_lastRxMs = nowMs;
    s_ever = true;
    portEXIT_CRITICAL(&s_mux);
    s_good++;
    Telemetry t;
    telemetryBuild(t, p.seq);
    nrfSetAck(t);
  }
  bool fs = !s_ever || (nowMs - s_lastRxMs) > RX_FAILSAFE_MS;
  if (fs && !s_fsLatched && s_ever) s_stats.failsafeCount++;
  s_fsLatched = fs;

  if (nowMs - s_statMs >= 1000) {
    s_statMs = nowMs;
    s_stats.pps = s_good;
    s_stats.lostPerSec = s_lost;
    s_stats.badPerSec = s_bad;
    uint32_t lq = (uint32_t)s_good * 100 / (1000 / 20);   // 50 pkt/s = 100%
    s_stats.linkQuality = (uint8_t)(lq > 100 ? 100 : lq);
    s_good = s_lost = s_bad = 0;
  }
}

void rxGet(uint16_t rc[RC_CHANS], bool& failsafe, bool& ever) {
  uint32_t now = millis();
  portENTER_CRITICAL(&s_mux);
  for (int i = 0; i < RC_CHANS; i++) rc[i] = s_rc[i];
  uint32_t last = s_lastRxMs;
  ever = s_ever;
  portEXIT_CRITICAL(&s_mux);
  failsafe = !ever || (now - last) > RX_FAILSAFE_MS;
}

RxStats rxStats() { return s_stats; }
