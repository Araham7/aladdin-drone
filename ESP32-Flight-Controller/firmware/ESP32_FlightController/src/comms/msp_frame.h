#pragma once
// MSP v1 framing (hardware-free):  $M<  size cmd payload chk    (chk = XOR of size, cmd, payload)
#include <stdint.h>
#include <string.h>

#define MSP_MAX_PAYLOAD 128

struct MspParser {
  uint8_t st = 0, size = 0, cmd = 0, chk = 0, idx = 0;
  uint8_t payload[MSP_MAX_PAYLOAD];
  uint16_t errors = 0;
};

// true = ek poora, sahi checksum wala request ('<') ready hai
static inline bool mspParse(MspParser& p, uint8_t c) {
  switch (p.st) {
    case 0: if (c == '$') p.st = 1; break;
    case 1: p.st = (c == 'M') ? 2 : 0; break;
    case 2: p.st = (c == '<') ? 3 : 0; break;
    case 3:
      if (c > MSP_MAX_PAYLOAD) { p.st = 0; p.errors++; break; }
      p.size = c; p.chk = c; p.idx = 0; p.st = 4; break;
    case 4: p.cmd = c; p.chk ^= c; p.st = p.size ? 5 : 6; break;
    case 5:
      p.payload[p.idx++] = c; p.chk ^= c;
      if (p.idx >= p.size) p.st = 6;
      break;
    case 6:
      p.st = 0;
      if (c == p.chk) return true;
      p.errors++;
      break;
  }
  return false;
}

struct MspReply {
  uint8_t  buf[MSP_MAX_PAYLOAD + 8 + 128];
  uint16_t len = 0;
  bool     overflow = false;

  void begin(uint8_t cmd, bool error = false) {
    buf[0] = '$'; buf[1] = 'M'; buf[2] = error ? '!' : '>';
    buf[3] = 0; buf[4] = cmd; len = 5; overflow = false;
  }
  void w8(uint8_t v) { if (len < sizeof(buf) - 1) buf[len++] = v; else overflow = true; }
  void w16(uint16_t v) { w8(v & 0xFF); w8(v >> 8); }
  void w32(uint32_t v) { w16(v & 0xFFFF); w16(v >> 16); }
  void wstr(const char* s) { while (*s) w8((uint8_t)*s++); }
  void end() {
    uint16_t size = len - 5;
    if (size > 255) { size = 255; len = 5 + 255; overflow = true; }
    buf[3] = (uint8_t)size;
    uint8_t c = buf[3] ^ buf[4];
    for (uint16_t i = 5; i < len; i++) c ^= buf[i];
    buf[len++] = c;
  }
};

struct MspReader {
  const uint8_t* p; uint8_t n; uint8_t pos = 0;
  MspReader(const uint8_t* d, uint8_t len) : p(d), n(len) {}
  bool    has(uint8_t k) const { return pos + k <= n; }
  uint8_t r8()  { return pos < n ? p[pos++] : 0; }
  uint16_t r16() { uint16_t a = r8(); return (uint16_t)(a | (r8() << 8)); }
  uint32_t r32() { uint32_t a = r16(); return a | ((uint32_t)r16() << 16); }
};
