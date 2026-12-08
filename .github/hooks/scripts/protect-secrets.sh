#!/usr/bin/env bash
# Hook: preToolUse (runs for every tool; the script checks the tool name itself)
# Blocks reading, printing or committing include/secrets.h.
# secrets.example.h is fine. Creating or editing secrets.h is allowed.
# Works with camelCase input (toolName, toolArgs) and snake_case input (tool_name, tool_input).
input=$(cat)

if command -v jq >/dev/null 2>&1; then
  tool=$(printf '%s' "$input" | jq -r '.toolName // .tool_name // empty' 2>/dev/null)
  args=$(printf '%s' "$input" | jq -c '.toolArgs // .tool_input // empty' 2>/dev/null)
elif command -v python3 >/dev/null 2>&1; then
  parsed=$(printf '%s' "$input" | python3 -c '
import sys, json
try:
    e = json.load(sys.stdin)
except Exception:
    sys.exit(0)
tool = e.get("toolName") or e.get("tool_name") or ""
args = e.get("toolArgs", e.get("tool_input", ""))
if not isinstance(args, str):
    args = json.dumps(args)
print(tool)
print(args)
' 2>/dev/null)
  tool=$(printf '%s\n' "$parsed" | sed -n 1p)
  args=$(printf '%s\n' "$parsed" | sed -n '2,$p')
fi
[ -z "$args" ] && args="$input"   # jq missing or unknown format: check everything

deny() {
  printf '%s' '{"permissionDecision":"deny","permissionDecisionReason":"Blocked: include/secrets.h holds the Wi-Fi password. Do not read, print or commit it."}'
  exit 0
}

is_secret_file() {  # true if the text names secrets.h (but not secrets.example.h)
  local t=${1//secrets.example.h/}
  [[ "$t" == *secrets.h* ]]
}

shopt -s nocasematch
case "$tool" in
  *read*file*|view|read)
    is_secret_file "$args" && deny
    ;;
  *terminal*|bash|powershell|shell)
    if is_secret_file "$args" && printf '%s' "$args" | grep -qE '(^|[^a-zA-Z])(cat|type|Get-Content|more|less|head|tail|strings|grep|Select-String|echo|printf|Write-Output|git[[:space:]]+add|git[[:space:]]+commit)([^a-zA-Z]|$)'; then
      deny
    fi
    ;;
esac

printf '%s' '{}'
