# 03 Plan

Agent: planner

## Status
Status: DONE

## Result

### Files
| File | Purpose |
|------|---------|
| `include/config.h` | Pins and settings (exists) |
| `include/lgfx_cyd.h` | Display driver (exists) |
| `src/network.cpp` | Wi-Fi and HTTPS download |
| `src/weather.cpp` | City and weather from the internet |
| `src/weather_icon.cpp` | Draw icons, map weather codes |
| `src/display_ui.cpp` | Layout of the screen |
| `src/main.cpp` | Start and 15-minute timer |

### Steps
| Step | Goal | Files | Test (how do I see it works?) | Covers |
|------|------|-------|-------------------------------|--------|
| 1 | Show "Hello CYD" | `src/main.cpp` | Screen shows text | A1 |
| 2 | Connect to Wi-Fi | `src/network.cpp` | Serial: "WiFi: connected" | A2 |
| 3 | Get city from IP | `src/weather.cpp` | Serial: city name | A3 |
| 4 | Get weather | `src/weather.cpp` | Serial: temperature, code | A4 |
| 5 | Show main screen | `src/display_ui.cpp` | Screen shows 6 items | A5 |
| 6 | Draw icons | `src/weather_icon.cpp` | `TEST_WEATHER_CODE` 0, 3, 61, 71, 95 | A10 |
| 7 | 3-day forecast | `src/display_ui.cpp` | Bottom row shows 3 days | A6, A11 |
| 8 | 15-minute timer | `src/main.cpp` | Serial log after 15 minutes | A7 |
| 9 | Errors | `src/main.cpp` | Wi-Fi off → "No Wi-Fi". Wrong URL → message | A8, A9 |
| 10 | Final check | all | `pio run` SUCCESS, search for pin numbers | A12, A13 |

### Check: is every requirement covered?
yes (A1 to A13)

## Next
Next agent: developer
Reason: The plan is complete. Now we build it step by step.
