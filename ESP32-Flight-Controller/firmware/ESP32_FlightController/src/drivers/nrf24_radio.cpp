#include "nrf24_radio.h"
#include <Arduino.h>
#include <SPI.h>
#include <RF24.h>
#include "../config.h"

static RF24 s_radio(PIN_NRF_CE, PIN_NRF_CSN);
static const uint8_t s_addr[6] = RF_ADDRESS;
static bool s_ok = false;

bool nrfInit() {
  if (!s_radio.begin() || !s_radio.isChipConnected()) return false;
  static const rf24_pa_dbm_e pa[4] = {RF24_PA_MIN, RF24_PA_LOW, RF24_PA_HIGH, RF24_PA_MAX};
  s_radio.setChannel(RF_CHANNEL);
  s_radio.setDataRate(RF24_250KBPS);
  s_radio.setPALevel(pa[RF_PA & 3]);
  s_radio.setCRCLength(RF24_CRC_16);
  s_radio.setAutoAck(true);
  s_radio.enableDynamicPayloads();
  s_radio.enableAckPayload();
  s_radio.openReadingPipe(1, s_addr);
  Telemetry t = {0, 0, 0};
  s_radio.writeAckPayload(1, &t, sizeof(t));
  s_radio.startListening();
  s_ok = true;
  return true;
}

bool nrfRead(RcPacket& pkt, bool& wrongSize) {
  wrongSize = false;
  if (!s_ok || !s_radio.available()) return false;
  uint8_t len = s_radio.getDynamicPayloadSize();
  if (len != sizeof(RcPacket)) {
    s_radio.flush_rx();
    wrongSize = true;
    return true;
  }
  s_radio.read(&pkt, sizeof(pkt));
  return true;
}

void nrfSetAck(const Telemetry& t) {
  if (s_ok) s_radio.writeAckPayload(1, &t, sizeof(t));
}
