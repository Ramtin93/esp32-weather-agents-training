---
name: weather-api
description: How to get the city from the public IP (ipwho.is) and the weather (Open-Meteo), and how to map weather codes to icons. Use this when you analyse, plan, write or review the network and weather code.
---
# Location and weather web services

Both services need no API key.

## 1. City from the public IP: ipwho.is
URL: `https://ipwho.is/?fields=success,message,city,latitude,longitude`

Answer (example):
```json
{ "success": true, "city": "Dortmund", "latitude": 51.51, "longitude": 7.46 }
```
- Free plan: 1,000 requests per day (checked in the provider docs).
- On an error `success` is `false`. Or the HTTP code is not 200 (e.g. 429 = too many requests).
- We call it once at start. If it fails, we use the fallback city from `config.h`.

## 2. Weather: Open-Meteo
URL (see `URL_WEATHER_TEMPLATE` in `config.h`):
`https://api.open-meteo.com/v1/forecast?latitude=..&longitude=..&current=temperature_2m,relative_humidity_2m,weather_code,wind_speed_10m,is_day&daily=weather_code,temperature_2m_max,temperature_2m_min&timezone=auto&forecast_days=3`

Fields we use:
| Field | Meaning |
|-------|---------|
| `current.time` | local time, e.g. `2026-12-07T21:30` |
| `current.temperature_2m` | temperature in °C |
| `current.relative_humidity_2m` | humidity in % |
| `current.wind_speed_10m` | wind in km/h |
| `current.weather_code` | WMO code (table below) |
| `current.is_day` | 1 = day, 0 = night |
| `daily.time[]`, `daily.weather_code[]`, `daily.temperature_2m_max[]`, `daily.temperature_2m_min[]` | 3 days |

Rules:
- Free for non-commercial use. Limit: 10,000 calls per day.
- Data licence CC BY 4.0. Show the text "Open-Meteo.com" on the display.

## 3. WMO weather code to icon
| Code | Icon | Text |
|------|------|------|
| 0, 1 | sun (moon at night) | Clear / Mostly clear |
| 2 | partly cloudy | Partly cloudy |
| 3 | cloud | Overcast |
| 45, 48 | fog | Fog |
| 51-57 | rain | Drizzle |
| 61-67 | rain | Rain |
| 80-82 | rain | Showers |
| 71-77, 85, 86 | snow | Snow |
| 95, 96, 99 | thunder | Thunderstorm |
| other | question mark | Unknown |

## Error rules
- No Wi-Fi: show a message, keep old data, try again after 1 minute.
- Service error: keep old data, show a message, try again after 1 minute.
- Never let the program stop or restart because of a failed request.
