# Hook: postToolUse (runs for every tool; the script looks for a result file itself)
# If the agent edited a result file in docs/work/, check it:
#   1. the three headings must exist
#   2. no {{placeholder}} may be left
# If something is wrong, tell the agent. Otherwise stay quiet.
$input_text = [Console]::In.ReadToEnd()
$m = [regex]::Match($input_text, 'docs[/\\]+work[/\\]+[0-9]{2}-[a-z]+\.md')
if (-not $m.Success) { Write-Output '{}'; exit 0 }
$file = ($m.Value -replace '[/\\]+', '/')
if (-not (Test-Path $file)) { Write-Output '{}'; exit 0 }
$text = Get-Content -Raw -Encoding UTF8 $file
$problems = ''
foreach ($heading in @('## Status', '## Result', '## Next')) {
  if ($text -notmatch ('(?m)^' + [regex]::Escape($heading))) { $problems += " Heading missing: $heading." }
}
if ($text.Contains('{{')) { $problems += ' Placeholders {{...}} are still in the file.' }
if ($problems) {
  Write-Output ('{"additionalContext":"Check of ' + $file + ':' + $problems + ' Fix this."}')
} else {
  Write-Output '{}'
}
