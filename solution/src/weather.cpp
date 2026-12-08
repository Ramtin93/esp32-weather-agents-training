#include "weather.h"
#include <ArduinoJson.h>
#include <time.h>
#include "config.h"
#include "network.h"

static int weekdayFromDate(const char* date) {
  // date = "2026-12-08"  ->  0 = Sunday ... 6 = Saturday
  struct tm t = {};
  if (sscanf(date, "%d-%d-%d", &t.tm_year, &t.tm_mon, &t.tm_mday) != 3) return 0;
  t.tm_year -= 1900;
  t.tm_mon -= 1;
  t.tm_hour = 12;  // noon: the time zone can not shift the day
  mktime(&t);
  return t.tm_wday;
}

bool locationFetch(Location& location) {
  String reply;
  if (httpsGet(URL_LOCATION, reply)) {
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, reply);
    if (!error && (doc["success"] | false)) {
      location.city = doc["city"] | FALLBACK_CITY_NAME;
      location.latitude = doc["latitude"] | FALLBACK_LATITUDE;
      location.longitude = doc["longitude"] | FALLBACK_LONGITUDE;
      location.fromIp = true;
      Serial.printf("City: %s (%.4f, %.4f)\n", location.city.c_str(),
                    location.latitude, location.longitude);
      return true;
    }
  }
  // Error: use the fallback city
  location.city = FALLBACK_CITY_NAME;
  location.latitude = FALLBACK_LATITUDE;
  location.longitude = FALLBACK_LONGITUDE;
  location.fromIp = false;
  Serial.printf("City: service not reachable. Using %s\n", location.city.c_str());
  return false;
}

bool weatherFetch(const Location& location, Weather& weather) {
  char url[400];
  snprintf(url, sizeof(url), URL_WEATHER_TEMPLATE, location.latitude, location.longitude);

  String reply;
  if (!httpsGet(url, reply)) return false;

  JsonDocument doc;
  if (deserializeJson(doc, reply)) {
    Serial.println("Weather: JSON error");
    return false;
  }
  if (doc["current"]["temperature_2m"].isNull()) {
    Serial.println("Weather: data missing");
    return false;
  }

  weather.temperature = doc["current"]["temperature_2m"] | 0.0f;
  weather.humidity = doc["current"]["relative_humidity_2m"] | 0;
  weather.wind = doc["current"]["wind_speed_10m"] | 0.0f;
  weather.code = doc["current"]["weather_code"] | 0;
  weather.isDay = (doc["current"]["is_day"] | 1) == 1;

  String time = doc["current"]["time"] | "";   // "2026-12-07T21:30"
  weather.time = time.length() >= 16 ? time.substring(11, 16) : String("--:--");

  for (int i = 0; i < 3; i++) {
    weather.dayCode[i] = doc["daily"]["weather_code"][i] | 0;
    weather.dayMax[i] = doc["daily"]["temperature_2m_max"][i] | 0.0f;
    weather.dayMin[i] = doc["daily"]["temperature_2m_min"][i] | 0.0f;
    const char* date = doc["daily"]["time"][i] | "";
    weather.weekday[i] = weekdayFromDate(date);
  }

  if (TEST_WEATHER_CODE >= 0) weather.code = TEST_WEATHER_CODE;  // only for testing

  weather.valid = true;
  return true;
}
