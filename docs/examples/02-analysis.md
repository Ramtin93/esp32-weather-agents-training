# 02 Analysis

Agent: analyser

## Status
Status: DONE

## Result

### Hardware
- Board: ESP32-2432S028R (CYD), ESP32 with Wi-Fi 2.4 GHz
- Display: ILI9341, 320 x 240, landscape
- Memory: 320 KB RAM, 4 MB flash

### Libraries
| Library | Version | Why |
|---------|---------|-----|
| LovyanGFX | 1.3.1 | Works well with CYD. Pins in one class. |
| ArduinoJson | 7.4.3 | Reads the JSON answers. |

### Web services
| Service | URL | Fields we use | Limit |
|---------|-----|---------------|-------|
| ipwho.is | `https://ipwho.is/?fields=success,message,city,latitude,longitude` | `success`, `city`, `latitude`, `longitude` | 1,000 per day (free) |
| Open-Meteo | `https://api.open-meteo.com/v1/forecast?...` | `current.*`, `daily.*` | 10,000 per day, non-commercial |

### Data flow
Wi-Fi -> ipwho.is (city + latitude/longitude) -> Open-Meteo (weather JSON) -> ArduinoJson -> icon + text -> display

### Risks
| Risk | Counter-measure |
|------|-----------------|
| No Wi-Fi | Show message, retry after 1 minute (A8). |
| ipwho.is fails | Use fallback city from `config.h`. Show `*` after the name. |
| Open-Meteo fails | Keep old data, show message (A9). |
| Wrong panel (ST7789) | Switch `LCD_PANEL_ST7789` in `config.h`. |
| Program too big | Use partition `huge_app.csv` (3 MB). |
| Font has no "°" | Draw the degree sign as a small circle. |
| Secrets in Git | `secrets.h` is in `.gitignore`. Hook blocks reading it. |

### Not checked
- Nothing flashed on a real board yet.

## Next
Next agent: planner
Reason: We know how it works and the risks. Now we need small build steps.
