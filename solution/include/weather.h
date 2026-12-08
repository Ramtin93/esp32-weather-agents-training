#pragma once
// City (from the IP) and weather (from Open-Meteo)
#include <Arduino.h>

struct Location {
  String city;
  float latitude;
  float longitude;
  bool fromIp;     // true = from the IP, false = fallback city
};

struct Weather {
  bool valid = false;
  float temperature = 0;
  int humidity = 0;
  float wind = 0;
  int code = 0;
  bool isDay = true;
  String time;                 // "21:30"
  int dayCode[3] = {0, 0, 0};
  float dayMax[3] = {0, 0, 0};
  float dayMin[3] = {0, 0, 0};
  int weekday[3] = {0, 0, 0};  // 0 = Sunday ... 6 = Saturday
};

bool locationFetch(Location& location);                 // false = fallback city used
bool weatherFetch(const Location& location, Weather& weather);  // false = error
