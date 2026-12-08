#include "weather_icon.h"

// Colors
static constexpr uint16_t YELLOW = 0xFFE0;
static constexpr uint16_t GREY   = 0xBDF7;
static constexpr uint16_t BLUE   = 0x04FF;
static constexpr uint16_t WHITE  = 0xFFFF;
static constexpr uint16_t DARK   = 0x7BEF;

IconType iconForCode(int c) {
  if (c == 0 || c == 1) return IconType::SUN;
  if (c == 2) return IconType::PARTLY_CLOUDY;
  if (c == 3) return IconType::CLOUD;
  if (c == 45 || c == 48) return IconType::FOG;
  if ((c >= 51 && c <= 67) || (c >= 80 && c <= 82)) return IconType::RAIN;
  if ((c >= 71 && c <= 77) || c == 85 || c == 86) return IconType::SNOW;
  if (c >= 95 && c <= 99) return IconType::THUNDER;
  return IconType::UNKNOWN;
}

const char* textForCode(int c) {
  switch (c) {
    case 0: return "Clear";
    case 1: return "Mostly clear";
    case 2: return "Partly cloudy";
    case 3: return "Overcast";
    case 45: case 48: return "Fog";
    case 51: case 53: case 55: return "Drizzle";
    case 56: case 57: return "Freezing drizzle";
    case 61: return "Light rain";
    case 63: return "Rain";
    case 65: return "Heavy rain";
    case 66: case 67: return "Freezing rain";
    case 71: return "Light snow";
    case 73: return "Snow";
    case 75: return "Heavy snow";
    case 77: return "Snow grains";
    case 80: case 81: return "Rain showers";
    case 82: return "Heavy showers";
    case 85: case 86: return "Snow showers";
    case 95: return "Thunderstorm";
    case 96: case 99: return "Storm with hail";
    default: return "Unknown";
  }
}

// ---------- single parts ----------
// All parts use shares of "size" (s). So every size works.

static void sun(LGFX_CYD& d, int cx, int cy, int s) {
  int r = s * 22 / 100;
  for (int i = 0; i < 8; i++) {
    float a = i * PI / 4;
    int x1 = cx + cos(a) * s * 30 / 100, y1 = cy + sin(a) * s * 30 / 100;
    int x2 = cx + cos(a) * s * 42 / 100, y2 = cy + sin(a) * s * 42 / 100;
    d.drawLine(x1, y1, x2, y2, YELLOW);
    d.drawLine(x1 + 1, y1, x2 + 1, y2, YELLOW);
  }
  d.fillCircle(cx, cy, r, YELLOW);
}

static void moon(LGFX_CYD& d, int cx, int cy, int s) {
  d.fillCircle(cx, cy, s * 30 / 100, 0xFFF4);
  d.fillCircle(cx + s * 15 / 100, cy - s * 10 / 100, s * 26 / 100, TFT_BLACK);
}

static void cloud(LGFX_CYD& d, int cx, int cy, int s, uint16_t color) {
  d.fillCircle(cx - s * 18 / 100, cy + s * 5 / 100, s * 16 / 100, color);
  d.fillCircle(cx + s * 2 / 100, cy - s * 8 / 100, s * 22 / 100, color);
  d.fillCircle(cx + s * 22 / 100, cy + s * 5 / 100, s * 16 / 100, color);
  d.fillRect(cx - s * 18 / 100, cy + s * 5 / 100, s * 40 / 100, s * 16 / 100, color);
}

static void drop(LGFX_CYD& d, int x, int y, int s) {
  d.drawLine(x, y, x - s * 5 / 100, y + s * 14 / 100, BLUE);
  d.drawLine(x + 1, y, x - s * 5 / 100 + 1, y + s * 14 / 100, BLUE);
}

static void flake(LGFX_CYD& d, int x, int y, int s) {
  int r = s * 7 / 100;
  d.drawLine(x - r, y, x + r, y, WHITE);
  d.drawLine(x, y - r, x, y + r, WHITE);
  d.drawLine(x - r / 2, y - r / 2, x + r / 2, y + r / 2, WHITE);
  d.drawLine(x - r / 2, y + r / 2, x + r / 2, y - r / 2, WHITE);
}

static void bolt(LGFX_CYD& d, int x, int y, int s) {
  int k = s / 100 + 1;
  d.fillTriangle(x, y, x - 8 * k, y + 14 * k, x + 1 * k, y + 12 * k, YELLOW);
  d.fillTriangle(x + 1 * k, y + 10 * k, x - 4 * k, y + 26 * k, x + 8 * k, y + 8 * k, YELLOW);
}

// ---------- main function ----------

void iconDraw(LGFX_CYD& d, IconType type, int x, int y, int s) {
  int cx = x + s / 2;        // center
  int cy = y + s / 2;
  switch (type) {
    case IconType::SUN:
      sun(d, cx, cy, s);
      break;
    case IconType::MOON:
      moon(d, cx, cy, s);
      break;
    case IconType::CLOUD:
      cloud(d, cx, cy, s, GREY);
      break;
    case IconType::PARTLY_CLOUDY:
      sun(d, cx + s * 15 / 100, cy - s * 15 / 100, s * 70 / 100);
      cloud(d, cx - s * 5 / 100, cy + s * 10 / 100, s * 85 / 100, GREY);
      break;
    case IconType::FOG:
      for (int i = 0; i < 4; i++) {
        int yy = y + s * (25 + i * 17) / 100;
        int offset = (i % 2) * s * 10 / 100;
        d.fillRoundRect(x + s * 15 / 100 + offset, yy, s * 60 / 100, s * 6 / 100, s * 3 / 100, GREY);
      }
      break;
    case IconType::RAIN:
      cloud(d, cx, cy - s * 15 / 100, s, GREY);
      for (int i = 0; i < 3; i++) drop(d, cx - s * 18 / 100 + i * s * 18 / 100, cy + s * 18 / 100, s);
      break;
    case IconType::SNOW:
      cloud(d, cx, cy - s * 15 / 100, s, GREY);
      for (int i = 0; i < 3; i++) flake(d, cx - s * 18 / 100 + i * s * 18 / 100, cy + s * 25 / 100, s);
      break;
    case IconType::THUNDER:
      cloud(d, cx, cy - s * 15 / 100, s, DARK);
      bolt(d, cx, cy + s * 12 / 100, s);
      break;
    case IconType::UNKNOWN:
    default:
      d.drawCircle(cx, cy, s * 35 / 100, GREY);
      d.setFont(&fonts::FreeSansBold18pt7b);
      d.setTextColor(GREY, TFT_BLACK);
      d.setCursor(cx - s * 8 / 100, cy - s * 18 / 100);
      d.print("?");
      break;
  }
}
