---
name: pio-build
description: PlatformIO commands to build, upload and watch the ESP32 project, and the usual build errors. Use this when you must build, flash or debug the firmware.
---
# PlatformIO commands

Run them in the project folder (where `platformio.ini` is).

| Goal | Command |
|------|---------|
| Build only | `pio run` |
| Build and upload to the board | `pio run -t upload` |
| Watch the serial output | `pio device monitor` |
| Clean build | `pio run -t clean` |
| List boards on USB | `pio device list` |

## Rules
- Build after every change. Fix errors first.
- Upload only when the user asks. The board must be on USB.
- The first build is slow (it downloads the tools). Later builds are fast.

## Usual errors
| Message | Fix |
|---------|-----|
| `secrets.h: No such file` | Copy `include/secrets.example.h` to `include/secrets.h` and enter your Wi-Fi. |
| Upload: `Failed to connect` | Hold the BOOT button while the upload starts. Check the USB cable (a data cable). |
| No serial port | Install the USB driver (CH340 or CP210x). |
| Out of memory / program too big | Check `board_build.partitions` in `platformio.ini`. |
