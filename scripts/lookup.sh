#!/usr/bin/env bash
set -euo pipefail

CLASS="net.thunderbird.Thunderbird"
TITLE="Mozilla Thunderbird"

addr=$(
	hyprctl -j clients |
		jq -r --arg cls "$CLASS" --arg ttl "$TITLE" '
      .[]
      | select(.initialClass == $cls and .initialTitle == $ttl)
      | .address
    ' | head -n1
)

if [[ -z $addr || $addr == "null" ]]; then
	echo "Thunderbird window not found" >&2
	exit 1
fi

# Return the address so the caller can "remember" it if desired
printf '%s\n' "$addr"
