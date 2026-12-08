#pragma once
// Weather icons, simply drawn with circles, lines and rectangles.
#include "lgfx_cyd.h"

enum class IconType { SUN, MOON, CLOUD, PARTLY_CLOUDY, FOG, RAIN, SNOW, THUNDER, UNKNOWN };

IconType iconForCode(int wmoCode);
const char* textForCode(int wmoCode);                 // short English text
void iconDraw(LGFX_CYD& d, IconType type, int x, int y, int size);
