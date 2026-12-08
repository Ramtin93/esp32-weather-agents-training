#!/usr/bin/env bash
# Hook: postToolUse (runs for every tool; the script looks for a result file itself)
# If a file docs/work/NN-name.md was written, check it:
#   1. the three headings must exist: ## Status, ## Result, ## Next
#   2. no {{placeholder}} may be left
# If something is wrong, tell the agent. Otherwise stay quiet.
input=$(cat)
file=$(printf '%s' "$input" | grep -oE 'docs[/\\]+work[/\\]+[0-9]{2}-[a-z]+\.md' | head -n 1 | sed -E 's#\\+#/#g')
if [ -z "$file" ] || [ ! -f "$file" ]; then
  printf '%s' '{}'
  exit 0
fi
problems=""
for heading in "## Status" "## Result" "## Next"; do
  grep -q "^$heading" "$file" || problems="$problems Heading missing: $heading."
done
if grep -q '{{' "$file"; then
  problems="$problems Placeholders {{...}} are still in the file."
fi
if [ -n "$problems" ]; then
  printf '{"additionalContext":"Check of %s:%s Fix this."}' "$file" "$problems"
else
  printf '%s' '{}'
fi
