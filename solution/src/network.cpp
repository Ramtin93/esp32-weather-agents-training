#include "network.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <NetworkClientSecure.h>
#include "config.h"
#include "secrets.h"

bool wifiConnect() {
  if (WiFi.status() == WL_CONNECTED) return true;

  Serial.printf("WiFi: connecting to %s ...\n", WIFI_SSID);  // never print the password
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED) {
    if (millis() - start > WIFI_TIMEOUT_MS) {
      Serial.println("WiFi: no connection");
      return false;
    }
    delay(250);
  }
  Serial.println("WiFi: connected");
  return true;
}

bool httpsGet(const char* url, String& reply) {
  NetworkClientSecure client;
  client.setInsecure();  // do not check the certificate. OK for the training.

  HTTPClient http;
  http.setTimeout(HTTP_TIMEOUT_MS);
  if (!http.begin(client, url)) {
    Serial.println("HTTP: could not start");
    return false;
  }

  int code = http.GET();
  if (code != 200) {
    Serial.printf("HTTP: error %d\n", code);
    http.end();
    return false;
  }
  reply = http.getString();
  http.end();
  return true;
}
