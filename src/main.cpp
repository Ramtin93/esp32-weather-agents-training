// Starting point: shows only "Hello CYD". This checks that board and pins are right.
#include <Arduino.h>
#include "config.h"
#include "lgfx_cyd.h"

LGFX_CYD display;

void setup() {
  Serial.begin(115200);
  display.init();
  display.setRotation(DISPLAY_ROTATION);
  display.setBrightness(DISPLAY_BRIGHTNESS);
  display.fillScreen(TFT_BLACK);
  display.setTextColor(TFT_WHITE, TFT_BLACK);
  display.setFont(&fonts::FreeSansBold12pt7b);
  display.setCursor(20, 100);
  display.print("Hello CYD");
  Serial.println("Hello CYD");
}

void loop() {}
