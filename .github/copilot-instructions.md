# Project rules

This is a training project. An ESP32 board with a 2.8" display shows the weather.

- Write in simple, short English. Plain words. No filler.
- Read `TASK.md` first. It is the single source of truth.
- Tool: PlatformIO with the Arduino framework. Display library: LovyanGFX.
- All pins and settings live in `include/config.h`. No pin numbers anywhere else.
- Wi-Fi name and password live only in `include/secrets.h`. Never read, print or commit this file.
- Every agent writes its result to ONE file in `docs/work/`. Use the template in `docs/templates/`.
- Work in small steps. After code changes run `pio run` and fix errors.
- Do not add new libraries without a reason written in `docs/work/`.
- Do not change `TASK.md`. If it is wrong, say so in your result file.
