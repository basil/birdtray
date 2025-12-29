#!/usr/bin/env bash
set -euo pipefail

CLASS="net.thunderbird.Thunderbird"
TITLE="Mozilla Thunderbird"

ws_id=$(
	hyprctl -j clients |
		jq -r --arg cls "$CLASS" --arg ttl "$TITLE" '
      .[]
      | select(.initialClass == $cls and .initialTitle == $ttl)
      | .workspace.id
    ' | head -n1
)

if [[ -z $ws_id || $ws_id == "null" ]]; then
	echo "Thunderbird window not found" >&2
	exit 1
fi

# Hidden if on special workspace (-99)
if [[ $ws_id -eq -99 ]]; then
	exit 0
else
	exit 1
fi
