#include "../config.h"
#if IMU_TYPE == IMU_ICM20948
#include "imu_icm20948.h"
#include <Arduino.h>
#include <SPI.h>

// ---------------- Registers (datasheet DS-000189) ----------------
#define REG_BANK_SEL          0x7F   // har bank me same address, value = bank << 4
// Bank 0
#define B0_WHO_AM_I           0x00   // 0xEA
#define B0_USER_CTRL          0x03   // bit5 I2C_MST_EN, bit4 I2C_IF_DIS
#define B0_LP_CONFIG          0x05
#define B0_PWR_MGMT_1         0x06   // bit7 reset, bit6 sleep, [2:0] clock
#define B0_PWR_MGMT_2         0x07   // 0 = acc + gyro sab axis ON
#define B0_INT_PIN_CFG        0x0F   // bit1 BYPASS_EN
#define B0_ACCEL_XOUT_H       0x2D   // 0x2D..0x32 acc, 0x33..0x38 gyro (big-endian)
// Bank 2
#define B2_GYRO_SMPLRT_DIV    0x00
#define B2_GYRO_CONFIG_1      0x01   // [5:3] DLPF, [2:1] FS, [0] FCHOICE
#define B2_ACCEL_SMPLRT_DIV_1 0x10
#define B2_ACCEL_SMPLRT_DIV_2 0x11
#define B2_ACCEL_CONFIG       0x14   // [5:3] DLPF, [2:1] FS, [0] FCHOICE

#define USER_CTRL_I2C_IF_DIS  0x10   // sirf SPI. I2C_MST_EN = 0 -> AK09916 band
#define GYRO_CFG  ((3 << 3) | (3 << 1) | 1)   // DLPF 51.2 Hz, +-2000 dps
#define ACCEL_CFG ((3 << 3) | (2 << 1) | 1)   // DLPF 50.4 Hz, +-8 g

// Alag bus (HSPI) -> nRF24 wale VSPI se koi takraav / mutex nahi.
// Init 1 MHz par (safe), flight me 7 MHz (ICM-20948 ki max SPI speed).
static SPIClass    s_spi(HSPI);
static SPISettings s_slow(1000000, MSBFIRST, SPI_MODE3);
static SPISettings s_fast(IMU_SPI_HZ, MSBFIRST, SPI_MODE3);
static uint8_t     s_who  = 0;
static uint8_t     s_bank = 0xFF;   // 0xFF = pata nahi, agli baar zaroor likho

static void wr(uint8_t reg, uint8_t val, const SPISettings& st) {
  s_spi.beginTransaction(st);
  digitalWrite(PIN_IMU_CS, LOW);
  s_spi.transfer(reg & 0x7F);          // bit7 = 0 -> write
  s_spi.transfer(val);
  digitalWrite(PIN_IMU_CS, HIGH);
  s_spi.endTransaction();
}

static void rd(uint8_t reg, uint8_t* buf, uint8_t len, const SPISettings& st) {
  uint8_t tx[16] = {0};
  uint8_t rx[16];
  if (len > 15) len = 15;
  tx[0] = reg | 0x80;                  // bit7 = 1 -> read
  s_spi.beginTransaction(st);
  digitalWrite(PIN_IMU_CS, LOW);
  s_spi.transferBytes(tx, rx, len + 1);
  digitalWrite(PIN_IMU_CS, HIGH);
  s_spi.endTransaction();
  for (uint8_t i = 0; i < len; i++) buf[i] = rx[i + 1];
}

static void bank(uint8_t b, const SPISettings& st) {
  if (s_bank == b) return;
  wr(REG_BANK_SEL, (uint8_t)(b << 4), st);
  s_bank = b;
}

bool icmInit() {
  pinMode(PIN_IMU_CS, OUTPUT);
  digitalWrite(PIN_IMU_CS, HIGH);
  s_spi.begin(PIN_IMU_SCK, PIN_IMU_MISO, PIN_IMU_MOSI, -1);   // CS hum khud chalate hain
  delay(10);

  // Power-on par chip I2C mode me bhi ho sakti hai: pehla kaam I2C interface band
  s_bank = 0xFF;
  bank(0, s_slow);
  wr(B0_USER_CTRL, USER_CTRL_I2C_IF_DIS, s_slow);
  uint8_t who = 0;
  rd(B0_WHO_AM_I, &who, 1, s_slow);
  s_who = who;
  if (who != ICM_WHO_AM_I_VAL) return false;   // 0x00/0xFF = MISO/CS/power check karo

  wr(B0_PWR_MGMT_1, 0x80, s_slow);   // device reset
  delay(100);
  s_bank = 0xFF;                      // reset ke baad bank 0, par dobara likh do
  bank(0, s_slow);
  wr(B0_USER_CTRL, USER_CTRL_I2C_IF_DIS, s_slow);   // reset ne clear kiya tha. I2C_MST_EN = 0
  wr(B0_PWR_MGMT_1, 0x01, s_slow);   // sleep OFF, best clock (gyro PLL)
  delay(30);
  wr(B0_PWR_MGMT_2, 0x00, s_slow);   // acc + gyro ON
  wr(B0_LP_CONFIG, 0x00, s_slow);    // duty-cycle / low-power mode OFF
  wr(B0_INT_PIN_CFG, 0x00, s_slow);  // BYPASS OFF -> AK09916 kabhi bahar nahi aata

  bank(2, s_slow);
  wr(B2_GYRO_SMPLRT_DIV, 0x00, s_slow);       // 1.125 kHz
  wr(B2_GYRO_CONFIG_1, GYRO_CFG, s_slow);
  wr(B2_ACCEL_SMPLRT_DIV_1, 0x00, s_slow);    // 1.125 kHz
  wr(B2_ACCEL_SMPLRT_DIV_2, 0x00, s_slow);
  wr(B2_ACCEL_CONFIG, ACCEL_CFG, s_slow);

  // Wapas padh ke pakka karo (MOSI kata ho to yahin pakda jayega)
  uint8_t g = 0, a = 0;
  rd(B2_GYRO_CONFIG_1, &g, 1, s_slow);
  rd(B2_ACCEL_CONFIG, &a, 1, s_slow);
  bank(0, s_slow);
  if (g != GYRO_CFG || a != ACCEL_CFG) return false;

  delay(50);                          // DLPF settle
  return true;
}

bool icmRead(int16_t acc[3], int16_t gyro[3]) {
  bank(0, s_fast);                    // normally pehle se 0, koi transfer nahi hota
  uint8_t b[12];
  rd(B0_ACCEL_XOUT_H, b, 12, s_fast);
  // Sanity: saare byte same (0x00 ya 0xFF) = MISO kata / chip gayab -> fail.
  // flight_loop 200 ms lagatar fail par disarm + arm block karta hai.
  bool same = true;
  for (int i = 1; i < 12; i++) if (b[i] != b[0]) { same = false; break; }
  if (same) return false;
  for (int i = 0; i < 3; i++) {
    acc[i]  = (int16_t)((b[i * 2] << 8) | b[i * 2 + 1]);
    gyro[i] = (int16_t)((b[6 + i * 2] << 8) | b[6 + i * 2 + 1]);
  }
  return true;
}

uint8_t icmWhoAmI() { return s_who; }

#endif  // IMU_TYPE == IMU_ICM20948
