# 01 Validation

Agent: validator

## Status
Status: DONE

## Result
Verdict: OK (with 2 open questions)

| No | Requirement | Clear? | Testable? | Possible? | Note |
|----|-------------|--------|-----------|-----------|------|
| A1 | Display works in landscape | yes | yes | yes | CYD, ILI9341 |
| A2 | Connect to Wi-Fi | yes | yes | yes | 2.4 GHz only |
| A3 | City from public IP | yes | yes | yes | IP location is rough |
| A4 | Weather from Open-Meteo | yes | yes | yes | |
| A5 | Show city, time, icon, temperature, humidity, wind | yes | yes | yes | |
| A6 | 3-day forecast | yes | yes | yes | |
| A7 | Update every 15 minutes | yes | yes | yes | |
| A8 | No Wi-Fi: message, retry after 1 minute | yes | yes | yes | |
| A9 | Service fails: keep old data | yes | yes | yes | |
| A10 | Weather codes as icons | yes | yes | yes | |
| A11 | Show "Open-Meteo.com" | yes | yes | yes | |
| A12 | Pins only in config.h, no secrets in Git | yes | yes | yes | |
| A13 | Builds without errors | yes | yes | yes | |

### Problems
- none

### Open questions
- Which Wi-Fi is used in the room? Needed for the test of A2.
- Is the panel ILI9341 or ST7789? Boards with 2 USB ports are often ST7789.

## Next
Next agent: analyser
Reason: The task is clear and testable. Now we need the technical facts.
