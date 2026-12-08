# Reference solution

Full working solution for the trainer. It is a separate PlatformIO project.

Build:
```
cd solution
pio run
```

Upload (only when the board is on USB):
```
pio run -t upload
pio device monitor
```

Before the first build: copy `include/secrets.example.h` to `include/secrets.h` and enter your Wi-Fi.

| File | Job |
|------|-----|
| `include/config.h` | Pins and settings (same as the root project) |
| `include/lgfx_cyd.h` | Display driver (same as the root project) |
| `src/network.cpp` | Wi-Fi and HTTPS download |
| `src/weather.cpp` | City from IP (ipwho.is), weather (Open-Meteo) |
| `src/weather_icon.cpp` | Icons drawn from shapes, weather code to icon |
| `src/display_ui.cpp` | Screen layout |
| `src/main.cpp` | Start, 15-minute timer, error handling |

Test the icons: set `TEST_WEATHER_CODE` in `include/config.h` to 0, 2, 3, 45, 61, 71 or 95.
