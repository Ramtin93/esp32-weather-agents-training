// ESP32 weather display  -  reference solution
// Flow:
//   1. Start the display
//   2. Connect to Wi-Fi
//   3. Get the city from the IP
//   4. Get the weather and show it
//   5. Repeat every 15 minutes (after an error: after 1 minute)
#include <Arduino.h>
#include "config.h"
#include "lgfx_cyd.h"
#include "network.h"
#include "weather.h"
#include "display_ui.h"

LGFX_CYD display;
Location location;
Weather weather;

unsigned long lastUpdate = 0;
unsigned long nextWait = 0;
bool cityKnown = false;

// Gets the city (once) and the weather. Returns the status text for the display.
String updateAll() {
  if (!wifiConnect()) {
    return weather.valid ? "No Wi-Fi - old data" : "No Wi-Fi";
  }
  if (!cityKnown) {
    locationFetch(location);      // on error: fallback city
    cityKnown = location.fromIp;
  }
  if (!weatherFetch(location, weather)) {
    return weather.valid ? "Weather service failed - old data"
                         : "Weather service failed";
  }
  Serial.printf("Weather: %.1f C, code %d, %s\n", weather.temperature, weather.code,
                weather.time.c_str());
  return "";  // all good
}

void setup() {
  Serial.begin(115200);
  displayStart(display);
  showStartScreen(display, "Starting...");

  String status = updateAll();
  showWeather(display, location, weather, status);

  lastUpdate = millis();
  nextWait = status.length() ? RETRY_MS : UPDATE_INTERVAL_MS;
}

void loop() {
  if (millis() - lastUpdate >= nextWait) {
    String status = updateAll();
    showWeather(display, location, weather, status);
    lastUpdate = millis();
    nextWait = status.length() ? RETRY_MS : UPDATE_INTERVAL_MS;
  }
}
