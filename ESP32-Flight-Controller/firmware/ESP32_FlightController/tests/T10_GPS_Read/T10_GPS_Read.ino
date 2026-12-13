/*
 * T10 - GPS (BN-880 / u-blox M8N) read
 * GPS TX -> GPIO16, GPS RX -> GPIO17, VCC 5V. KHULE ASMAAN ke neeche.
 * Sketch module ko UBX + 57600 + NAV-PVT 5 Hz par set karta hai (firmware jaisa).
 * PASS: 2-5 min me fix 3, sats >= 6, pDOP < 2.5, lat/lon aapki jagah ke.
 */
#include "gps_ublox.h"

UbxParser parser;
GpsData gd;

void ubxSend(uint8_t cls, uint8_t id, const uint8_t* p, uint16_t len) {
  uint8_t h[6] = {0xB5, 0x62, cls, id, (uint8_t)(len & 0xFF), (uint8_t)(len >> 8)};
  uint8_t a = 0, b = 0;
  for (int i = 2; i < 6; i++) { a += h[i]; b += a; }
  for (int i = 0; i < len; i++) { a += p[i]; b += a; }
  Serial2.write(h, 6); if (len) Serial2.write(p, len); Serial2.write(a); Serial2.write(b); Serial2.flush();
}

void setup() {
  Serial.begin(115200);
  const uint32_t bauds[] = {9600, 38400, 57600, 115200};
  for (uint32_t bd : bauds) {
    Serial2.begin(bd, SERIAL_8N1, 16, 17); delay(50);
    uint8_t prt[20] = {0}; prt[0] = 1;
    uint32_t mode = 0x8D0, baud = 57600;
    memcpy(prt + 4, &mode, 4); memcpy(prt + 8, &baud, 4);
    prt[12] = 3; prt[14] = 1;
    ubxSend(0x06, 0x00, prt, 20); delay(100);
    Serial2.end();
  }
  Serial2.begin(57600, SERIAL_8N1, 16, 17); delay(100);
  uint8_t msg[3] = {0x01, 0x07, 1}; ubxSend(0x06, 0x01, msg, 3); delay(50);
  uint8_t rate[6] = {200, 0, 1, 0, 1, 0}; ubxSend(0x06, 0x08, rate, 6);
  Serial.println("T10 GPS: NAV-PVT ka intezaar... (khule me rakho)");
}

void loop() {
  static uint32_t lastMsg = 0;
  while (Serial2.available()) {
    if (parser.feed(Serial2.read()) && ubxDecodeNavPvt(parser, gd)) {
      lastMsg = millis();
      Serial.printf("fix %u sats %2u pDOP %.2f | lat %.7f lon %.7f | alt %.1f m | speed %.1f m/s\n",
                    gd.fix, gd.numSat, gd.pdop / 100.0, gd.lat / 1e7, gd.lon / 1e7,
                    gd.altCm / 100.0, gd.groundSpeed / 100.0);
    }
  }
  if (millis() - lastMsg > 3000) {
    lastMsg = millis();
    Serial.println("Koi NAV-PVT nahi... TX/RX ulte to nahi? VCC 5V?");
  }
}
