# Hook: preToolUse (runs for every tool; the script checks the tool name itself)
# Blocks reading, printing or committing include/secrets.h.
# secrets.example.h is fine. Creating or editing secrets.h is allowed.
# Works with camelCase input (toolName, toolArgs) and snake_case input (tool_name, tool_input).
$input_text = [Console]::In.ReadToEnd()
$tool = ''
$args_text = $input_text
try {
  $event = $input_text | ConvertFrom-Json
  if ($event.toolName) { $tool = [string]$event.toolName } elseif ($event.tool_name) { $tool = [string]$event.tool_name }
  $a = $null
  if ($event.toolArgs) { $a = $event.toolArgs } elseif ($event.tool_input) { $a = $event.tool_input }
  if ($null -ne $a) { $args_text = ($a | ConvertTo-Json -Compress -Depth 10) }
} catch { }

$deny = '{"permissionDecision":"deny","permissionDecisionReason":"Blocked: include/secrets.h holds the Wi-Fi password. Do not read, print or commit it."}'
$check = $args_text.Replace('secrets.example.h', '')
$is_secret = $check.Contains('secrets.h')

$read_tools = @('view', 'read_file', 'Read', 'read')
$shell_tools = @('bash', 'powershell', 'run_in_terminal', 'shell', 'terminal')
$is_read_tool = ($read_tools -contains $tool) -or ($tool -match '(?i)read.?file')
$is_shell_tool = ($shell_tools -contains $tool) -or ($tool -match '(?i)terminal')
$read_cmd = '(^|[^a-zA-Z])(cat|type|Get-Content|more|less|head|tail|strings|grep|Select-String|echo|printf|Write-Output|git\s+add|git\s+commit)([^a-zA-Z]|$)'

if ($is_read_tool -and $is_secret) {
  Write-Output $deny
} elseif ($is_shell_tool -and $is_secret -and ($args_text -match $read_cmd)) {
  Write-Output $deny
} else {
  Write-Output '{}'
}
