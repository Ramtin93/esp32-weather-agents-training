# Hook: sessionStart
# Adds a short reminder to the start of every chat session.
$null = [Console]::In.ReadToEnd()   # read and ignore the input
Write-Output '{"additionalContext":"Project: ESP32 weather display. Read TASK.md first. Team order: validator, analyser, planner, developer, reviewer. Each agent writes ONE file in docs/work/. Never read or print include/secrets.h."}'
