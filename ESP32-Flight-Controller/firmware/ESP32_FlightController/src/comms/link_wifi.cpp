#include "link_wifi.h"
#include <Arduino.h>
#include "../config.h"

#if USE_WIFI
#include <WiFi.h>
#include <esp_arduino_version.h>
static WiFiServer s_server(WIFI_TCP_PORT);
static WiFiClient s_client;
static bool s_ok = false;

bool linkWifiInit() {
  WiFi.mode(WIFI_AP);
  s_ok = WiFi.softAP(WIFI_SSID, WIFI_PASS);
  if (s_ok) { s_server.begin(); s_server.setNoDelay(true); }
  return s_ok;
}

static void acceptClient() {
  if (s_client && s_client.connected()) return;
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  WiFiClient c = s_server.accept();
#else
  WiFiClient c = s_server.available();
#endif
  if (c) { s_client = c; s_client.setNoDelay(true); }
}

int linkWifiRead(uint8_t* buf, int max) {
  if (!s_ok) return 0;
  acceptClient();
  if (!s_client || !s_client.connected()) return 0;
  int n = 0;
  while (n < max && s_client.available() > 0) buf[n++] = (uint8_t)s_client.read();
  return n;
}

void linkWifiWrite(const uint8_t* d, size_t n) {
  if (s_ok && s_client && s_client.connected()) s_client.write(d, n);
}
bool linkWifiConnected() { return s_ok && s_client && s_client.connected(); }
#else
bool linkWifiInit() { return false; }
int  linkWifiRead(uint8_t*, int) { return 0; }
void linkWifiWrite(const uint8_t*, size_t) {}
bool linkWifiConnected() { return false; }
#endif
