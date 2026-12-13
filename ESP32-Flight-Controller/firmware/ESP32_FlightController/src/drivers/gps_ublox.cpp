#include "gps_ublox.h"
#include <Arduino.h>
#include "../config.h"
#include "../hal/hal_uart.h"

static UbxParser s_parser;

static void ubxSend(uint8_t cls, uint8_t id, const uint8_t* payload, uint16_t len) {
  uint8_t hdr[6] = {0xB5, 0x62, cls, id, (uint8_t)(len & 0xFF), (uint8_t)(len >> 8)};
  uint8_t a = 0, b = 0;
  for (int i = 2; i < 6; i++) { a += hdr[i]; b += a; }
  for (uint16_t i = 0; i < len; i++) { a += payload[i]; b += a; }
  halGpsUartWrite(hdr, 6);
  if (len) halGpsUartWrite(payload, len);
  uint8_t ck[2] = {a, b};
  halGpsUartWrite(ck, 2);
  halGpsUartFlush();
}

static void ubxSetPort(uint32_t baud) {
  uint8_t p[20] = {0};
  p[0] = 1;                                   // UART1
  uint32_t mode = 0x000008D0;                 // 8N1
  memcpy(p + 4, &mode, 4);
  memcpy(p + 8, &baud, 4);
  p[12] = 0x03; p[13] = 0x00;                 // in: UBX + NMEA
  p[14] = 0x01; p[15] = 0x00;                 // out: UBX only
  ubxSend(0x06, 0x00, p, 20);                 // CFG-PRT
}

void gpsDrvInit() {
  // Module kisi bhi baud par ho sakta hai (BN-880 default 9600 NMEA)
  const uint32_t bauds[] = {9600, 38400, 57600, 115200};
  for (uint32_t b : bauds) {
    halGpsUartBegin(b);
    delay(50);
    ubxSetPort(GPS_BAUD);
    delay(100);
  }
  halGpsUartBegin(GPS_BAUD);
  delay(100);
  uint8_t msg[3] = {0x01, 0x07, 1};           // NAV-PVT har solution par
  ubxSend(0x06, 0x01, msg, 3);                // CFG-MSG
  delay(50);
  uint8_t rate[6] = {200, 0, 1, 0, 1, 0};     // 200 ms = 5 Hz, GPS time
  ubxSend(0x06, 0x08, rate, 6);               // CFG-RATE
  delay(50);
  uint8_t nav5[36] = {0};
  nav5[0] = 0x01; nav5[1] = 0x00;             // mask: dynModel
  nav5[2] = 6;                                // airborne < 1g
  ubxSend(0x06, 0x24, nav5, 36);              // CFG-NAV5
}

bool gpsDrvPoll(GpsData& out) {
  bool got = false;
  int n = halGpsUartAvailable();
  while (n-- > 0) {
    int c = halGpsUartRead();
    if (c < 0) break;
    if (s_parser.feed((uint8_t)c) && ubxDecodeNavPvt(s_parser, out)) {
      out.lastUpdateMs = millis();
      out.updates++;
      got = true;
    }
  }
  return got;
}
