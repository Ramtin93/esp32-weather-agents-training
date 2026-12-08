#pragma once
// ============================================================
// config.h = the ONLY place for pins and settings.
// Other board? Change only this file.
// Board (assumption): ESP32-2432S028R "Cheap Yellow Display"
//   Display ILI9341, 320 x 240 pixels, touch XPT2046
// ============================================================

// ---------- Display (SPI) ----------
constexpr int PIN_LCD_SCLK       = 14;
constexpr int PIN_LCD_MOSI       = 13;
constexpr int PIN_LCD_MISO       = 12;
constexpr int PIN_LCD_DC         = 2;
constexpr int PIN_LCD_CS         = 15;
constexpr int PIN_LCD_RST        = -1;   // -1 = not connected
constexpr int PIN_LCD_BACKLIGHT  = 21;

// Panel type: 0 = ILI9341 (standard), 1 = ST7789 (often on boards with 2 USB ports)
#define LCD_PANEL_ST7789 0

constexpr int DISPLAY_ROTATION   = 1;    // 1 = landscape. Upside down? Use 3.
constexpr int DISPLAY_BRIGHTNESS = 128;  // 0 to 255

// ---------- Touch (NOT used in this task) ----------
constexpr int PIN_TOUCH_CLK      = 25;
constexpr int PIN_TOUCH_MOSI     = 32;
constexpr int PIN_TOUCH_MISO     = 39;
constexpr int PIN_TOUCH_CS       = 33;
constexpr int PIN_TOUCH_IRQ      = 36;

// ---------- Timers ----------
constexpr unsigned long UPDATE_INTERVAL_MS = 15UL * 60UL * 1000UL; // every 15 minutes
constexpr unsigned long RETRY_MS           = 60UL * 1000UL;        // after an error: after 1 minute
constexpr unsigned long WIFI_TIMEOUT_MS    = 20UL * 1000UL;
constexpr unsigned long HTTP_TIMEOUT_MS    = 10UL * 1000UL;

// ---------- Internet ----------
// City from the public IP (no key needed)
constexpr const char* URL_LOCATION =
    "https://ipwho.is/?fields=success,message,city,latitude,longitude";
// Weather (no key needed). %.4f = latitude and longitude are filled in.
constexpr const char* URL_WEATHER_TEMPLATE =
    "https://api.open-meteo.com/v1/forecast?latitude=%.4f&longitude=%.4f"
    "&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m,is_day"
    "&daily=weather_code,temperature_2m_max,temperature_2m_min"
    "&timezone=auto&forecast_days=3";

// If the location service does not answer:
constexpr const char* FALLBACK_CITY_NAME = "Dortmund";
constexpr float FALLBACK_LATITUDE        = 51.5136f;
constexpr float FALLBACK_LONGITUDE       = 7.4653f;

// ---------- Test ----------
// -1 = real weather. 0 to 99 = show this weather code (to test icons).
constexpr int TEST_WEATHER_CODE = -1;
