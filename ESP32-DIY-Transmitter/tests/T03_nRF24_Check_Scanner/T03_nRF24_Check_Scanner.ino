/*
 * T03 - nRF24L01 Module Check + 2.4 GHz Channel Scanner
 * 1) Chip SPI par mil raha hai ya nahi (wiring + power check)
 * 2) Saare register details print
 * 3) 0..125 channels scan: kis channel par WiFi/noise hai
 *    Output me har column ek channel hai. 0 = khaali, 9 = bahut busy.
 *    Jis area me 0 hi 0 ho (jaise 100-125), wahi RF_CHANNEL chuno.
 * Library: "RF24" by TMRh20
 * Ye test TX aur drone RX dono ESP32 par chalao.
 */

#include <SPI.h>
#include <RF24.h>

#define PIN_CE   4
#define PIN_CSN  5
const uint8_t NUM_CH = 126;

RF24 radio(PIN_CE, PIN_CSN);
uint8_t hits[NUM_CH];

void setup() {
  Serial.begin(115200);
  delay(500);
  Serial.println("\nT03 nRF24 check");

  if (!radio.begin()) {
    Serial.println("FAIL: radio.begin() -> SPI wiring (18/19/23/5/4) ya 3.3V check karo");
    while (true) delay(1000);
  }
  if (!radio.isChipConnected()) {
    Serial.println("FAIL: chip connected nahi. Power aur capacitor check karo.");
    while (true) delay(1000);
  }
  Serial.println("PASS: nRF24 mil gaya.");
  Serial.printf("PA+LNA / + variant: %s\n", radio.isPVariant() ? "YES (nRF24L01+)" : "NO");

  radio.setAutoAck(false);
  radio.setDataRate(RF24_250KBPS);
  radio.startListening();
  radio.stopListening();
  radio.printPrettyDetails();

  // Header: channel numbers (tens / ones)
  Serial.println("\nScanning... (har line = 1 sweep)");
  for (int i = 0; i < NUM_CH; i++) Serial.print(i / 100);
  Serial.println();
  for (int i = 0; i < NUM_CH; i++) Serial.print((i / 10) % 10);
  Serial.println();
  for (int i = 0; i < NUM_CH; i++) Serial.print(i % 10);
  Serial.println();
}

void loop() {
  memset(hits, 0, sizeof(hits));
  for (int rep = 0; rep < 50; rep++) {
    for (int ch = 0; ch < NUM_CH; ch++) {
      radio.setChannel(ch);
      radio.startListening();
      delayMicroseconds(130);
      bool sig = radio.testRPD();
      radio.stopListening();
      if (sig) hits[ch]++;
    }
  }
  for (int ch = 0; ch < NUM_CH; ch++) {
    uint8_t v = hits[ch] > 9 ? 9 : hits[ch];
    Serial.print(v ? char('0' + v) : '-');
  }
  Serial.println();
}
