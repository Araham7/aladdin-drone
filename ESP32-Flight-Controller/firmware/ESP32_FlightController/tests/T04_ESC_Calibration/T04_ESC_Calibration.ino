/*
 * T04 - ESC calibration (chaaron ESC EK SAATH)       !!! PROPELLER UTAAR DO !!!
 * Steps:
 *   1. Battery hatao. ESP32 ko sirf USB se chalao. Serial 115200 kholo.
 *   2. 'h' bhejo -> sab motor pins 2000 us (HIGH)
 *   3. Ab battery lagao. ESC beep-beep karenge (max yaad hua)
 *   4. 'l' bhejo -> sab 1000 us (LOW). ESC lambi beep (min yaad hua) = DONE
 *   5. 't' = test: sab 1100 us (dheere ghoomein, ek saath start hon). 's' = stop
 * Main firmware me yahi kaam app ke custom button (MSP 50) se bhi hota hai.
 */
const uint8_t PINS[4] = {25, 26, 32, 33};
uint16_t value = 1000;
#include <esp_arduino_version.h>
// ESP32 core 2.x aur 3.x dono ke liye
void pwmAttach(int i) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcAttach(PINS[i], 400, 16);
#else
  ledcSetup(i, 400, 16); ledcAttachPin(PINS[i], i);
#endif
}
void pwmWriteUs(int i, uint16_t us) {
  uint32_t duty = (uint32_t)us * 65536UL / 2500UL;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  ledcWrite(PINS[i], duty);
#else
  ledcWrite(i, duty);
#endif
}

void writeAll(uint16_t us) {
  for (int i = 0; i < 4; i++) pwmWriteUs(i, us);
  value = us;
}

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) pwmAttach(i);
  writeAll(1000);
  Serial.println("T04 ESC calibration. PROPS OFF!  h = HIGH 2000, l = LOW 1000, t = test 1100, s = stop");
}

void loop() {
  if (Serial.available()) {
    char c = Serial.read();
    if (c == 'h') { writeAll(2000); Serial.println("HIGH 2000 us -> ab battery lagao, beep suno, phir 'l'"); }
    if (c == 'l') { writeAll(1000); Serial.println("LOW 1000 us -> lambi beep = calibration done"); }
    if (c == 't') { writeAll(1100); Serial.println("TEST 1100 us -> chaaron motor ek saath dheere?"); }
    if (c == 's') { writeAll(1000); Serial.println("STOP"); }
  }
}
