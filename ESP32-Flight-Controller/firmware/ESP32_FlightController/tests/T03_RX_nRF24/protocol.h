#pragma once
// =====================================================================
//  protocol.h  -  TX aur RX dono me EXACT same file honi chahiye.
// =====================================================================
#include <stdint.h>
#include <stddef.h>

// Channel order = MultiWii rcData order
enum {
  CH_ROLL = 0, CH_PITCH, CH_YAW, CH_THR,
  CH_AUX1,   // ARM switch      1000 / 2000
  CH_AUX2,   // MODE 3-pos      1000 / 1500 / 2000
  CH_AUX3,   // BTN1            1000 / 2000
  CH_AUX4,   // BTN2            1000 / 2000
  CH_COUNT
};

#define FLAG_ARM      0x01
#define FLAG_TX_LOW   0x02

#define TEL_ARMED     0x01
#define TEL_FAILSAFE  0x02

// TX -> RX  (19 bytes)
struct __attribute__((packed)) RcPacket {
  uint8_t  seq;               // har packet me +1 (lost packet ginne ke liye)
  uint16_t ch[CH_COUNT];      // 1000..2000
  uint8_t  flags;             // FLAG_*
  uint8_t  crc;               // upar ke saare bytes ka XOR
};

// RX -> TX  (ACK payload ke andar, 4 bytes)
struct __attribute__((packed)) Telemetry {
  uint8_t  lastSeq;
  uint16_t vbat_mV;           // drone battery (0 = abhi nahi napa)
  uint8_t  status;            // TEL_*
};

static inline uint8_t xorCrc(const uint8_t* d, size_t n) {
  uint8_t c = 0;
  for (size_t i = 0; i < n; i++) c ^= d[i];
  return c;
}

// Receiver side ki poori check: checksum + har channel 900..2100
static inline bool rcPacketValid(const RcPacket& p) {
  if (xorCrc((const uint8_t*)&p, sizeof(p) - 1) != p.crc) return false;
  for (int i = 0; i < CH_COUNT; i++)
    if (p.ch[i] < 900 || p.ch[i] > 2100) return false;
  return true;
}
