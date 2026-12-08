# ESP32 Weather Display – Training with an AI Agent Team

## Goal
We build firmware for an ESP32 board with a 2.8" display.
It shows the weather of the city where the board is.
The board finds the city from its IP address. It updates every 15 minutes.

We learn: embedded programming with GitHub Copilot.
We work like a team. Five agents, one after the other:

**Validator → Analyser → Planner → Developer → Reviewer**

Each agent writes its result to one `.md` file.

## Hardware (assumption)
- Board: **ESP32-2432S028R**, called "Cheap Yellow Display" (CYD)
- Display: 2.8", ILI9341, 320 x 240 pixels
- Touch: XPT2046 (not used in this task)
- Some CYD boards have 2 USB ports and an ST7789 panel.
  Then set `LCD_PANEL_ST7789` to `1` in `include/config.h`.

All pins are in one file: `include/config.h`. Other board? Change only this file.

## Software
| What | Choice |
|------|--------|
| Build tool | PlatformIO, Arduino framework |
| Display library | LovyanGFX (pins in `include/lgfx_cyd.h`) |
| JSON | ArduinoJson |
| City from IP | ipwho.is (no key, HTTPS) |
| Weather | Open-Meteo (no key, HTTPS) |

## How the agent team works

```mermaid
flowchart LR
    T[TASK.md] --> V[1 Validator]
    V -->|docs/work/01-validation.md| A[2 Analyser]
    A -->|docs/work/02-analysis.md| P[3 Planner]
    P -->|docs/work/03-plan.md| D[4 Developer]
    D -->|docs/work/04-development.md| R[5 Reviewer]
    R -->|docs/work/05-review.md| Q{Approved?}
    Q -- yes --> E[Done]
    Q -- no --> D
```

| Agent | Question | Input | Output |
|-------|----------|-------|--------|
| 1 Validator | Is the task clear and testable? | `TASK.md` | `docs/work/01-validation.md` |
| 2 Analyser | How can it work? What are the risks? | `01-validation.md` | `docs/work/02-analysis.md` |
| 3 Planner | In which small steps do we build it? | `02-analysis.md` | `docs/work/03-plan.md` |
| 4 Developer | Build it. Does it build? | `03-plan.md` | `docs/work/04-development.md` |
| 5 Reviewer | Does it meet the task? | code + `docs/work/` | `docs/work/05-review.md` |

Why this order? Check first, understand second, plan third, build fourth, check again.
The next agent always starts from the file of the one before.

## Skills and hooks
- **Skills** = knowledge the agent loads when it needs it (board, web services, build commands).
- **Hooks** = small scripts that run by themselves (protect secrets, check result files, remind the rules).

| Skill | Use |
|-------|-----|
| `esp32-display` | Board, pins, LovyanGFX, fonts, icons |
| `weather-api` | ipwho.is, Open-Meteo, weather codes to icons |
| `pio-build` | Build, upload, serial monitor |
| `write-result` | How to write the result file |

| Hook | Event | Use |
|------|-------|-----|
| `project-start` | `sessionStart` | Adds the rules at the start of each chat. |
| `protect-secrets` | `preToolUse` | Blocks tools that want to read `secrets.h`. |
| `check-result` | `postToolUse` | Checks a result file in `docs/work/` after an edit. |

## How to start
1. Install VS Code and the extension **PlatformIO IDE**. Sign in to GitHub Copilot.
2. Open this folder in VS Code.
3. Copy `include/secrets.example.h` to `include/secrets.h`. Enter your Wi-Fi.
4. Connect the board with USB.
5. Build: `pio run`. Upload: `pio run -t upload`. Watch: `pio device monitor`.
6. Open Copilot Chat. In the agent menu pick **validator**. Type: "Validate the task."
7. Follow the handoff buttons, or pick the next agent in the menu.

## Folder overview
```
├── README.md                  this file
├── TASK.md                    the task with tests
├── TRAINER-GUIDE.md           plan for the trainer
├── platformio.ini             build settings
├── include/
│   ├── config.h               all pins and settings
│   ├── lgfx_cyd.h             display driver
│   └── secrets.example.h      template for Wi-Fi data
├── src/
│   └── main.cpp               starter: shows "Hello CYD"
├── solution/                  reference solution (for the trainer)
├── docs/
│   ├── work/                  result files of the agents (empty at start)
│   ├── templates/             one template per agent
│   └── examples/              one filled example per agent (for the trainer)
└── .github/
    ├── copilot-instructions.md  project rules for Copilot
    ├── agents/                the five agents
    ├── skills/                the four skills
    └── hooks/                 the three hooks and their scripts
```

## Reference solution
The folder `solution/` has a full working solution.
It is a separate PlatformIO project with its own `platformio.ini`.
Participants start from `src/main.cpp` in the root.
The trainer can open `solution/` to compare.

To build it: open the folder `solution/` in VS Code, or run:
```
cd solution
pio run
```

## About handoffs
The agent files have `handoffs` buttons for the next agent.
In VS Code these buttons only work with the old "Local" harness (deprecated).
In the new Copilot harness, pick the next agent by hand in the agent menu.
The "Handoff" part in each agent file says what to type.

## About prompt files
There are no prompt files (`.github/prompts`). In VS Code they only run in the old "Local" harness.
To start a step, pick the agent in the chat menu, or type a skill name with `/`, e.g. `/write-result`.
