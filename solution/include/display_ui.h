#pragma once
// Everything that is shown on the display.
#include "lgfx_cyd.h"
#include "weather.h"

void displayStart(LGFX_CYD& d);                          // switch the display on
void showStartScreen(LGFX_CYD& d, const String& text);   // e.g. "Connecting to Wi-Fi..."
void showWeather(LGFX_CYD& d, const Location& location, const Weather& weather,
                 const String& status);
