#pragma once
#include <stdint.h>
#include <string.h>

struct GpsData {
  uint8_t  fix;            // 0 none, 2 = 2D, 3 = 3D
  uint8_t  numSat;
  int32_t  lat, lon;       // deg * 1e7
  int32_t  altCm;          // MSL
  int32_t  velN, velE, velD;   // cm/s
  uint16_t groundSpeed;    // cm/s
  int16_t  groundCourse;   // deg * 10
  uint16_t pdop;           // * 100
  uint32_t lastUpdateMs;
  uint32_t updates;
};

// ---- UBX parser (hardware-free, host test me bhi) ----
struct UbxParser {
  enum St : uint8_t { SYNC1, SYNC2, CLS, ID, LEN1, LEN2, PAYLOAD, CKA, CKB } st = SYNC1;
  uint8_t  cls = 0, id = 0, ckA = 0, ckB = 0;
  uint16_t len = 0, idx = 0;
  uint8_t  buf[100];
  bool     overflow = false;

  void ck(uint8_t c) { ckA += c; ckB += ckA; }

  // true = ek poora valid message buf me hai
  bool feed(uint8_t c) {
    switch (st) {
      case SYNC1: if (c == 0xB5) st = SYNC2; break;
      case SYNC2: st = (c == 0x62) ? CLS : SYNC1; break;
      case CLS:   cls = c; ckA = ckB = 0; ck(c); st = ID; break;
      case ID:    id = c; ck(c); st = LEN1; break;
      case LEN1:  len = c; ck(c); st = LEN2; break;
      case LEN2:  len |= (uint16_t)c << 8; ck(c); idx = 0;
                  overflow = len > sizeof(buf);
                  st = len ? PAYLOAD : CKA; break;
      case PAYLOAD:
        ck(c);
        if (idx < sizeof(buf)) buf[idx] = c;
        if (++idx >= len) st = CKA;
        break;
      case CKA: st = (c == ckA) ? CKB : SYNC1; break;
      case CKB: st = SYNC1; return (c == ckB) && !overflow;
    }
    return false;
  }
};

// NAV-PVT (class 0x01, id 0x07, 92 bytes) -> GpsData. true = parsed
static inline bool ubxDecodeNavPvt(const UbxParser& p, GpsData& g) {
  if (p.cls != 0x01 || p.id != 0x07 || p.len < 92) return false;
  const uint8_t* b = p.buf;
  auto u4 = [&](int o) { uint32_t v; memcpy(&v, b + o, 4); return v; };
  auto i4 = [&](int o) { int32_t v; memcpy(&v, b + o, 4); return v; };
  uint8_t fixType = b[20];
  bool fixOk = b[21] & 0x01;
  g.fix    = fixOk ? (fixType >= 3 ? 3 : (fixType == 2 ? 2 : 0)) : 0;
  g.numSat = b[23];
  g.lon    = i4(24);
  g.lat    = i4(28);
  g.altCm  = i4(36) / 10;            // hMSL mm -> cm
  g.velN   = i4(48) / 10;
  g.velE   = i4(52) / 10;
  g.velD   = i4(56) / 10;
  int32_t gs = i4(60) / 10;
  g.groundSpeed  = (uint16_t)(gs < 0 ? 0 : (gs > 65535 ? 65535 : gs));
  g.groundCourse = (int16_t)(i4(64) / 10000);   // 1e-5 deg -> deg*10
  uint16_t pd; memcpy(&pd, b + 76, 2);
  g.pdop = pd;
  (void)u4;
  return true;
}

// ---- hardware ----
void gpsDrvInit();              // UBX mode, 57600, NAV-PVT 5 Hz
bool gpsDrvPoll(GpsData& out);  // true = naya NAV-PVT
