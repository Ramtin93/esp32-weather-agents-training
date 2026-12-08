#include "display_ui.h"
#include "config.h"
#include "weather_icon.h"

// Layout (landscape, 320 x 240):
//  y   0.. 30  Header: city | time
//  y  31..165  Icon left | temperature right, below it text, humidity, wind
//  y 166..239  3 days: today, tomorrow, day after

static constexpr uint16_t LIGHT_BLUE = 0xAEDC;
static constexpr uint16_t ORANGE     = 0xFD20;
static constexpr uint16_t RED        = 0xF800;
static const char* WEEKDAYS[7] = {"Sun", "Mon", "Tue", "Wed", "Thu", "Fri", "Sat"};

void displayStart(LGFX_CYD& d) {
  d.init();
  d.setRotation(DISPLAY_ROTATION);
  d.setBrightness(DISPLAY_BRIGHTNESS);
  d.fillScreen(TFT_BLACK);
}

void showStartScreen(LGFX_CYD& d, const String& text) {
  d.fillScreen(TFT_BLACK);
  d.setTextColor(TFT_WHITE, TFT_BLACK);
  d.setFont(&fonts::FreeSansBold12pt7b);
  d.setCursor(20, 90);
  d.print("Weather Display");
  d.setFont(&fonts::FreeSans9pt7b);
  d.setCursor(20, 130);
  d.print(text);
}

// Temperature with degree sign. The degree sign is a small circle,
// because the standard font has no "°".
static void printTemperature(LGFX_CYD& d, int x, int y, float value) {
  char buffer[12];
  snprintf(buffer, sizeof(buffer), "%.1f", value);
  d.setCursor(x, y);
  d.print(buffer);
  int end = d.getCursorX();
  int r = 4;
  d.drawCircle(end + r + 3, y + r + 2, r, TFT_WHITE);
  d.setCursor(end + 2 * r + 7, y);
  d.print("C");
}

static void header(LGFX_CYD& d, const Location& location, const String& time) {
  d.fillRect(0, 0, 320, 30, 0x0010);
  d.setFont(&fonts::FreeSansBold12pt7b);
  d.setTextColor(TFT_WHITE, 0x0010);
  d.setCursor(8, 4);
  d.print(location.city);
  if (!location.fromIp) d.print(" *");   // * = fallback city, not from the IP

  d.setFont(&fonts::FreeSans12pt7b);
  int width = d.textWidth(time);
  d.setCursor(312 - width, 4);
  d.print(time);
}

static void middle(LGFX_CYD& d, const Weather& w) {
  IconType type = iconForCode(w.code);
  if (!w.isDay && type == IconType::SUN) type = IconType::MOON;
  iconDraw(d, type, 10, 38, 120);

  d.setFont(&fonts::FreeSansBold24pt7b);
  d.setTextColor(TFT_WHITE, TFT_BLACK);
  printTemperature(d, 150, 40, w.temperature);

  d.setFont(&fonts::FreeSans12pt7b);
  d.setTextColor(LIGHT_BLUE, TFT_BLACK);
  d.setCursor(150, 95);
  d.print(textForCode(w.code));

  d.setFont(&fonts::FreeSans9pt7b);
  d.setTextColor(TFT_WHITE, TFT_BLACK);
  d.setCursor(150, 125);
  d.printf("Humidity: %d %%", w.humidity);
  d.setCursor(150, 145);
  d.printf("Wind: %.0f km/h", w.wind);
}

static void threeDays(LGFX_CYD& d, const Weather& w) {
  d.drawFastHLine(0, 168, 320, 0x4208);
  // licence: weather data CC BY 4.0
  d.setFont(&fonts::Font0);
  d.setTextColor(0x4208, TFT_BLACK);
  d.setTextDatum(textdatum_t::top_right);
  d.drawString("Open-Meteo.com", 316, 160);
  d.setTextDatum(textdatum_t::top_left);
  for (int i = 0; i < 3; i++) {
    int x = i * 107;
    const char* name = (i == 0) ? "Today" : (i == 1) ? "Tomorrow" : WEEKDAYS[w.weekday[i] % 7];

    d.setFont(&fonts::FreeSans9pt7b);
    d.setTextColor(LIGHT_BLUE, TFT_BLACK);
    d.setCursor(x + 22, 172);
    d.print(name);

    iconDraw(d, iconForCode(w.dayCode[i]), x + 5, 190, 40);

    d.setFont(&fonts::FreeSans9pt7b);
    d.setTextColor(ORANGE, TFT_BLACK);
    d.setCursor(x + 48, 192);
    d.printf("%.0f", w.dayMax[i]);
    d.setTextColor(LIGHT_BLUE, TFT_BLACK);
    d.setCursor(x + 48, 212);
    d.printf("%.0f", w.dayMin[i]);
  }
}

void showWeather(LGFX_CYD& d, const Location& location, const Weather& weather,
                 const String& status) {
  d.fillScreen(TFT_BLACK);
  if (!weather.valid) {
    showStartScreen(d, status.length() ? status : "No data");
    return;
  }
  header(d, location, weather.time);
  middle(d, weather);
  threeDays(d, weather);

  if (status.length()) {
    d.setFont(&fonts::Font0);
    d.setTextColor(RED, TFT_BLACK);
    d.setCursor(4, 160);
    d.print(status);
  }
}
