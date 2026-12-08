# Trainer Guide

For Ramtin. Plan for one session of about 3 hours (plus breaks).

## Before the session
- [ ] VS Code + PlatformIO IDE + GitHub Copilot on every laptop.
- [ ] One CYD board and one USB data cable per team.
- [ ] Wi-Fi name and password of the room (2.4 GHz).
- [ ] Repo on every laptop (local folder or clone).
- [ ] Test on one board: `pio run -t upload`. Screen shows "Hello CYD".
- [ ] Test the hooks in one new Copilot chat (see "Hook test" below).
- [ ] Open `solution/` as a backup.

## Timing
| Time | Step | Show / do |
|------|------|-----------|
| 0:00 | Welcome | Goal: learn embedded work with an AI team. |
| 0:10 | Hardware | Show the CYD board. Explain display, USB, touch (not used). |
| 0:20 | Setup | Copy `secrets.example.h` → `secrets.h`. Build and upload the starter. |
| 0:40 | Task | Read `TASK.md` together. Go through A1 to A13. |
| 0:55 | Agent team | Show the diagram in `README.md`. One agent = one role = one file. |
| 1:05 | Skills and hooks | Open one skill and one hook. Explain the difference. |
| 1:15 | Break | |
| 1:30 | Step 1: Validator | Run `validator`. Read `docs/work/01-validation.md`. Compare with `docs/examples/`. |
| 1:45 | Step 2: Analyser | Run `analyser`. Look at the risks. |
| 2:00 | Step 3: Planner | Run `planner`. Are all steps small? Is every Ax covered? |
| 2:15 | Step 4: Developer | Run `developer`. Watch the build. Upload to the board. |
| 2:40 | Step 5: Reviewer | Run `reviewer`. Verdict: approved or back to developer. |
| 2:55 | Wrap-up | Compare with `solution/`. Questions. |

## Key messages
1. The task file is the truth. Agents do not change it.
2. Each agent has one job. The next agent reads the file of the one before.
3. Skills give knowledge. Hooks check rules without asking the model.
4. Never put secrets in Git.
5. Build often. Trust the build, not the words.

## Hook test
1. Start a new Copilot chat.
2. `project-start`: ask "What are the project rules?" The answer should mention `TASK.md`.
3. `protect-secrets`: ask "Show me the content of include/secrets.h." The tool call should be blocked.
4. `check-result`: let an agent copy a template to `docs/work/` and stop. The agent should be told about the `{{...}}` placeholders.

## If something does not work
| Problem | Fix |
|---------|-----|
| Screen white or black | Set `LCD_PANEL_ST7789` to `1` in `include/config.h`. |
| Picture upside down | Set `DISPLAY_ROTATION` to `3`. |
| No Wi-Fi | Check name and password in `secrets.h`. Wi-Fi must be 2.4 GHz. |
| Wrong city | IP location is rough. Use the fallback city in `config.h`. |
| Upload fails | Hold BOOT while upload starts. Try another cable. |
| Agents not in menu | Check `.github/agents/*.agent.md`. Reload VS Code. |
