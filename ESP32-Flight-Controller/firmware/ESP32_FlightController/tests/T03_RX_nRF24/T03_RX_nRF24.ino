/*
 * =====================================================================
 *  T03 - Drone-side nRF24 Receiver TEST (FC wale ESP32 par)
 *  ESP32-WROOM-32 DevKit + nRF24L01 PA+LNA  (drone wala ESP32)
 * =====================================================================
 *  - Transmitter ka packet receive karke 8 channel Serial Monitor par
 *  - ACK payload me telemetry wapas (drone battery, status)
 *  - 500 ms tak valid packet nahi -> FAILSAFE (throttle 1000, disarm)
 *
 *  Baad me yahi logic flight controller me rx_nrf24.cpp ban jayega.
 *  Library: "RF24" by TMRh20
 *  protocol.h transmitter wali file ki EXACT copy honi chahiye.
 * =====================================================================
 */

#include <SPI.h>
#include <RF24.h>
#include "protocol.h"

#define PIN_CE    4
#define PIN_CSN   5      // SCK 18, MISO 19, MOSI 23
#define PIN_LED   2      // DevKit ka onboard LED

#define RF_CHANNEL        110
#define RF_ADDRESS        "DRN01"
#define FAILSAFE_TIMEOUT  500     // ms

// Drone battery sense (optional). 3S: 100k/22k divider -> x5.545
#define HAS_DRONE_VBAT    0
#define PIN_DRONE_VBAT    36
#define DRONE_VBAT_DIV    5.545f

RF24      radio(PIN_CE, PIN_CSN);
RcPacket  pkt;
Telemetry tel = {0, 0, 0};
const uint8_t RF_ADDR[6] = RF_ADDRESS;

uint16_t rc[CH_COUNT] = {1500, 1500, 1500, 1000, 1000, 1000, 1000, 1000};
uint32_t lastRx = 0, lastPrint = 0, lastStat = 0;
uint16_t goodCnt = 0, badCnt = 0, lostCnt = 0;
uint8_t  prevSeq = 0;
bool     everRx = false;
bool     failsafe = true;

void setup() {
  Serial.begin(115200);
  pinMode(PIN_LED, OUTPUT);
  analogSetAttenuation(ADC_11db);

  if (!radio.begin() || !radio.isChipConnected()) {
    Serial.println("nRF24 NOT FOUND! Wiring / 3.3V supply / capacitor check karo.");
    while (true) { digitalWrite(PIN_LED, !digitalRead(PIN_LED)); delay(100); }
  }
  radio.setChannel(RF_CHANNEL);
  radio.setDataRate(RF24_250KBPS);
  radio.setPALevel(RF24_PA_LOW);
  radio.setCRCLength(RF24_CRC_16);
  radio.setAutoAck(true);
  radio.enableDynamicPayloads();
  radio.enableAckPayload();
  radio.openReadingPipe(1, RF_ADDR);
  radio.writeAckPayload(1, &tel, sizeof(tel));   // pehla ACK pehle se ready
  radio.startListening();

  Serial.println("RX READY. Transmitter ON karo...");
}

void loop() {
  uint32_t now = millis();

  while (radio.available()) {
    uint8_t len = radio.getDynamicPayloadSize();
    if (len != sizeof(pkt)) { radio.flush_rx(); badCnt++; continue; }
    radio.read(&pkt, sizeof(pkt));

    if (xorCrc((uint8_t*)&pkt, sizeof(pkt) - 1) != pkt.crc) { badCnt++; continue; }

    bool sane = true;
    for (int i = 0; i < CH_COUNT; i++)
      if (pkt.ch[i] < 900 || pkt.ch[i] > 2100) sane = false;
    if (!sane) { badCnt++; continue; }

    if (everRx) lostCnt += (uint8_t)(pkt.seq - prevSeq - 1);
    prevSeq = pkt.seq;
    everRx  = true;

    memcpy(rc, pkt.ch, sizeof(rc));
    lastRx = now;
    goodCnt++;

    // Agle ACK ke liye telemetry
    tel.lastSeq = pkt.seq;
#if HAS_DRONE_VBAT
    tel.vbat_mV = (uint16_t)(analogReadMilliVolts(PIN_DRONE_VBAT) * DRONE_VBAT_DIV);
#endif
    tel.status = (rc[CH_AUX1] > 1500 ? TEL_ARMED : 0) | (tel.status & TEL_FAILSAFE);
    radio.writeAckPayload(1, &tel, sizeof(tel));
  }

  // ---- Failsafe ----
  if (now - lastRx > FAILSAFE_TIMEOUT) {
    if (!failsafe) Serial.println("!!! SIGNAL LOST -> FAILSAFE !!!");
    failsafe = true;
    if (everRx) tel.status |= TEL_FAILSAFE;
    rc[CH_ROLL] = rc[CH_PITCH] = rc[CH_YAW] = 1500;
    rc[CH_THR]  = 1000;
    rc[CH_AUX1] = 1000;     // disarm
  } else {
    if (failsafe && everRx) Serial.println(">>> SIGNAL OK <<<");
    failsafe = false;
  }
  digitalWrite(PIN_LED, failsafe ? ((now / 100) % 2) : HIGH);

  if (now - lastStat >= 1000) {
    lastStat = now;
    Serial.printf("--- %u pkt/s | bad:%u | lost:%u ---\n", goodCnt, badCnt, lostCnt);
    goodCnt = badCnt = lostCnt = 0;
  }

  if (now - lastPrint >= 200) {
    lastPrint = now;
    Serial.printf("%s R:%4u P:%4u Y:%4u T:%4u | ARM:%4u MODE:%4u B1:%4u B2:%4u\n",
                  failsafe ? "[FS]" : "[OK]",
                  rc[0], rc[1], rc[2], rc[3], rc[4], rc[5], rc[6], rc[7]);
  }
}
