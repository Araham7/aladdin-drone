/*
 * T02 - Switches, Buttons, Buzzer, LED Test
 * Har switch/button ki state dikhata hai. Kuch bhi badla to buzzer "tick" karega.
 * BTN2 dabaye rakhoge to LED ON.
 * PASS: har switch ki position badalne par sahi text badle.
 */

#define PIN_ARM     25
#define PIN_MODE_A  26
#define PIN_MODE_B  27
#define PIN_BTN1    14
#define PIN_BTN2    13
#define PIN_BUZZ    16
#define PIN_LED     17

uint8_t lastState = 0xFF;

bool on(uint8_t p) { return digitalRead(p) == LOW; }

void setup() {
  Serial.begin(115200);
  pinMode(PIN_ARM, INPUT_PULLUP);
  pinMode(PIN_MODE_A, INPUT_PULLUP);
  pinMode(PIN_MODE_B, INPUT_PULLUP);
  pinMode(PIN_BTN1, INPUT_PULLUP);
  pinMode(PIN_BTN2, INPUT_PULLUP);
  pinMode(PIN_BUZZ, OUTPUT);
  pinMode(PIN_LED, OUTPUT);

  // Startup: buzzer + LED dono 2 baar
  for (int i = 0; i < 2; i++) {
    digitalWrite(PIN_BUZZ, HIGH); digitalWrite(PIN_LED, HIGH); delay(150);
    digitalWrite(PIN_BUZZ, LOW);  digitalWrite(PIN_LED, LOW);  delay(150);
  }
  Serial.println("T02 Switch test. Har switch aur button ko chala ke dekho.");
}

void loop() {
  bool a = on(PIN_MODE_A), b = on(PIN_MODE_B);
  const char* mode = a && b ? "ERROR(dono LOW?)" : a ? "MODE-1" : b ? "MODE-3" : "MODE-2";

  uint8_t st = on(PIN_ARM) | (a << 1) | (b << 2) | (on(PIN_BTN1) << 3) | (on(PIN_BTN2) << 4);
  if (st != lastState) {
    lastState = st;
    Serial.printf("ARM:%-3s  %-8s  BTN1:%-4s  BTN2:%-4s\n",
                  on(PIN_ARM) ? "ON" : "OFF", mode,
                  on(PIN_BTN1) ? "DOWN" : "up", on(PIN_BTN2) ? "DOWN" : "up");
    digitalWrite(PIN_BUZZ, HIGH); delay(15); digitalWrite(PIN_BUZZ, LOW);
  }
  digitalWrite(PIN_LED, on(PIN_BTN2));
  delay(20);
}
