/*
 * T01 - Gimbal ADC Test
 * Chaaro pot (Throttle, Yaw, Pitch, Roll) ki raw value + min/max dikhata hai.
 * Serial Monitor 115200. Har stick ko poora ghumao.
 * PASS: har axis ka range (max - min) > 2500, center wale sticks ~1800-2300 par ruken.
 * BTN1 (GPIO14) dabao to min/max reset.
 */

const int   PINS[4]  = {34, 35, 32, 33};
const char* NAMES[4] = {"THR", "YAW", "PIT", "ROL"};
int mn[4], mx[4];

void resetMinMax() {
  for (int i = 0; i < 4; i++) { mn[i] = 4095; mx[i] = 0; }
}

void setup() {
  Serial.begin(115200);
  pinMode(14, INPUT_PULLUP);
  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);
  resetMinMax();
  Serial.println("T01 Gimbal test. Sticks ko chaaro taraf poora ghumao.");
}

void loop() {
  if (digitalRead(14) == LOW) { resetMinMax(); Serial.println("-- min/max reset --"); delay(300); }

  for (int i = 0; i < 4; i++) {
    long s = 0;
    for (int k = 0; k < 8; k++) s += analogRead(PINS[i]);
    int v = s / 8;
    if (v < mn[i]) mn[i] = v;
    if (v > mx[i]) mx[i] = v;
    Serial.printf("%s:%4d [%4d-%4d] %s  ", NAMES[i], v, mn[i], mx[i],
                  (mx[i] - mn[i] > 2500) ? "OK" : "..");
  }
  Serial.println();
  delay(100);
}
