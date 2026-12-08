---
name: esp32-display
description: Facts about the ESP32-2432S028R "Cheap Yellow Display" (CYD) board and how to draw on it with LovyanGFX. Use this when you plan, write or review display code, pins, fonts or icons.
---
# ESP32-2432S028R (CYD) and LovyanGFX

## Board
- ESP32 with Wi-Fi (2.4 GHz only), 4 MB flash.
- 2.8 inch display, 320 x 240 pixels.
- Standard version: ILI9341 panel, touch XPT2046.
- Some boards with 2 USB ports have an ST7789 panel. Set `LCD_PANEL_ST7789` in `include/config.h`.

## Pins (all live in `include/config.h`)
| Part | Pins |
|------|------|
| Display SPI | SCLK 14, MOSI 13, MISO 12, DC 2, CS 15, RST not used |
| Backlight | 21 |
| Touch (not used in this task) | CLK 25, MOSI 32, MISO 39, CS 33, IRQ 36 |

Never write a pin number in any other file.

## Library
- LovyanGFX 1.3.1. The device class is in `include/lgfx_cyd.h`.
- Landscape: `setRotation(DISPLAY_ROTATION)`. Upside down? Change the value 1 to 3.

## Drawing rules
- Colors are 16-bit (RGB565), e.g. `TFT_WHITE`.
- Use `fillScreen`, `fillCircle`, `drawLine`, `fillRect`, `fillRoundRect`, `fillTriangle`.
- Fonts: use `fonts::FreeSans9pt7b`, `FreeSans12pt7b`, `FreeSansBold12pt7b`, `FreeSansBold24pt7b`.
- These fonts have ASCII only. No umlauts and no degree sign.
  Draw the degree sign as a small circle with `drawCircle`.
- Draw icons from shapes. Use one size value, so one function draws small and large icons.
- Draw only when the data changes (every 15 minutes). No flicker problem then.

## If the screen stays white or black
1. Check the panel type (ILI9341 or ST7789).
2. Check that you flashed the right board.
3. Autodetect is an alternative: `#define LGFX_AUTODETECT` before `#include <LovyanGFX.hpp>`.
