/*
 * T05 - Motor order + direction            !!! PROPELLER UTAAR DO !!!
 * '1'..'4' bhejo -> sirf woh motor 2 s ke liye (TEST_US) ghoomega.
 *   M1 = Rear-Right  CW    (GPIO25)
 *   M2 = Front-Right CCW   (GPIO26)
 *   M3 = Rear-Left   CCW   (GPIO32)
 *   M4 = Front-Left  CW    (GPIO33)
 * CW/CCW upar se dekh ke. Galat direction -> ESC ke koi 2 motor taar badlo.
 * Galat motor ghooma -> signal taar galat pin par.
 * '+' / '-' = TEST_US badlao: jis value par motor bharose se start ho = MINTHROTTLE (config.h)
 */
const uint8_t PINS[4] = {25, 26, 32, 33};
const char* NAMES[4] = {"M1 Rear-Right (CW)", "M2 Front-Right (CCW)", "M3 Rear-Left (CCW)", "M4 Front-Left (CW)"};
uint16_t testUs = 1150;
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

void writeUs(int i, uint16_t us) { pwmWriteUs(i, us); }

void setup() {
  Serial.begin(115200);
  for (int i = 0; i < 4; i++) { pwmAttach(i); writeUs(i, 1000); }
  Serial.println("T05: 1-4 = motor, +/- = test throttle. PROPS OFF!");
}

void loop() {
  if (!Serial.available()) return;
  char c = Serial.read();
  if (c == '+') { testUs += 10; Serial.printf("test = %u us\n", testUs); }
  if (c == '-') { testUs -= 10; Serial.printf("test = %u us\n", testUs); }
  if (c >= '1' && c <= '4') {
    int m = c - '1';
    Serial.printf("%s @ %u us (2 s)\n", NAMES[m], testUs);
    writeUs(m, testUs);
    delay(2000);
    writeUs(m, 1000);
  }
}
