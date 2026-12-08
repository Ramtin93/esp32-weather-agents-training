# Task: Weather forecast on the ESP32 display

## Goal
The board shows the weather of the city where it is.
It finds the city by itself. It updates every 15 minutes.

## Requirements

| No | Requirement | Done when (test) |
|----|-------------|------------------|
| A1 | The display works in landscape (320 x 240). | After start the screen is not white or black. |
| A2 | The board connects to Wi-Fi. Name and password come from `include/secrets.h`. | Serial monitor says "WiFi: connected". |
| A3 | The board finds its city from its public IP (ipwho.is). | The city name is shown at the top. |
| A4 | The board gets the weather for this city (Open-Meteo). | Temperature and weather text are shown. |
| A5 | The screen shows: city, time, weather icon, temperature (°C), humidity (%), wind (km/h). | All six items are on the screen. |
| A6 | The screen shows a forecast for 3 days (today, tomorrow, the day after tomorrow) with icon, max and min. | The bottom row shows 3 days. |
| A7 | The weather is updated every 15 minutes. | Serial log: two updates 15 minutes apart. |
| A8 | No Wi-Fi: the display shows "No Wi-Fi". The program does not crash. It tries again after 1 minute. | Switch off Wi-Fi. The message appears. |
| A9 | Weather service fails: the display keeps the old data and shows a message. | Wrong URL in `config.h`: the message appears. |
| A10 | Weather codes are shown as icons: sun, moon, partly cloudy, cloud, fog, rain, snow, thunder, unknown. | Set `TEST_WEATHER_CODE` to each code group. The right icon appears. |
| A11 | The display shows "Open-Meteo.com" (licence: data CC BY 4.0). | The text is on the screen. |
| A12 | Pins and settings are only in `include/config.h`. Secrets are never in Git. | Search the code. `git status` shows no `secrets.h`. |
| A13 | The project builds without errors. | `pio run` says SUCCESS. |

## Screen layout

```
+----------------------------------------+
| City                          21:30    |   <- A3, A5
|                                        |
|   [ ICON ]     3.4 °C                  |
|   (big)        Overcast                |   <- A5, A10
|                Humidity: 89 %          |
|                Wind: 11 km/h           |
|                                        |
|  Today     Tomorrow    Wed             |   <- A6
|  [icon] 4  [icon] 3   [icon] 9         |
|        0          2          3         |
+----------------------------------------+
```

## Not in this task
- Touch
- Choosing a city by hand
- Saving data on the device
