/*
 * T05 - Battery Voltage Test
 * Battery(+) -> 100k -> GPIO36 -> 100k -> GND
 * Multimeter se battery ka voltage naapo aur yahan ki reading se milao.
 * Fark ho to VBAT_DIVIDER ko adjust karo:
 *   naya DIVIDER = purana DIVIDER * (multimeter voltage / dikh raha voltage)
 * Wahi value firmware ke config.h me daalna.
 */

#define PIN_VBAT      36
#define VBAT_DIVIDER  2.0f

void setup() {
  Serial.begin(115200);
  analogSetAttenuation(ADC_11db);
  Serial.println("T05 Battery test");
}

void loop() {
  uint32_t mv = 0;
  for (int i = 0; i < 16; i++) mv += analogReadMilliVolts(PIN_VBAT);
  mv /= 16;
  float vbat = mv * VBAT_DIVIDER / 1000.0f;

  const char* st = vbat < 2.5f ? "NOT CONNECTED?" :
                   vbat < 3.5f ? "LOW - charge karo" :
                   vbat > 4.25f ? "TOO HIGH - divider check" : "OK";
  Serial.printf("pin:%4u mV  battery:%.2f V  %s\n", mv, vbat, st);
  delay(500);
}
