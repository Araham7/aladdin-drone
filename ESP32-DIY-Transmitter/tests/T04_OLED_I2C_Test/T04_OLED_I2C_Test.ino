/*
 * T04 - I2C Scanner + OLED Test
 * 1) I2C bus scan: OLED aam taur par 0x3C (kabhi 0x3D) par milta hai
 * 2) Screen par text, frame aur chalta hua bar
 * Library: "U8g2" by olikraus
 * SDA = GPIO21, SCL = GPIO22, VCC = 3.3V
 * 0.96" SSD1306 ho to OLED_SH1106 ko 0 kar do.
 */

#include <Wire.h>
#include <U8g2lib.h>

#define OLED_SH1106 1

#if OLED_SH1106
U8G2_SH1106_128X64_NONAME_F_HW_I2C  u8g2(U8G2_R0, U8X8_PIN_NONE);
#else
U8G2_SSD1306_128X64_NONAME_F_HW_I2C u8g2(U8G2_R0, U8X8_PIN_NONE);
#endif

void setup() {
  Serial.begin(115200);
  delay(300);
  Wire.begin(21, 22);

  Serial.println("\nT04 I2C scan:");
  int found = 0;
  for (uint8_t a = 1; a < 127; a++) {
    Wire.beginTransmission(a);
    if (Wire.endTransmission() == 0) {
      Serial.printf("  device at 0x%02X\n", a);
      found++;
    }
  }
  if (!found) Serial.println("  Kuch nahi mila! SDA/SCL/VCC/GND check karo (VCC-GND ulta to nahi?)");

  u8g2.setBusClock(400000);
  u8g2.begin();
}

void loop() {
  static int x = 0;
  u8g2.clearBuffer();
  u8g2.drawFrame(0, 0, 128, 64);
  u8g2.setFont(u8g2_font_6x10_tf);
  u8g2.drawStr(10, 16, "OLED TEST OK");
  u8g2.drawStr(10, 30, "DIY Transmitter");
  u8g2.drawFrame(10, 42, 108, 10);
  u8g2.drawBox(12, 44, x, 6);
  u8g2.sendBuffer();
  x = (x + 4) % 104;
  delay(50);
}
