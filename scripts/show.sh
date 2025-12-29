#!/usr/bin/env bash
set -euo pipefail

CLASS="net.thunderbird.Thunderbird"
TITLE="Mozilla Thunderbird"

# Find Thunderbird window that is on a special workspace (id == -99)
addr=$(
	hyprctl -j clients |
		jq -r --arg cls "$CLASS" --arg ttl "$TITLE" '
      .[]
      | select(
          .initialClass == $cls and
          .initialTitle == $ttl and
          .workspace.id == -99
        )
      | .address
    ' | head -n1
)

if [[ -z $addr || $addr == "null" ]]; then
	echo "Thunderbird window on special workspace not found" >&2
	exit 1
fi

# Get ID of the workspace on the focused monitor
current_ws=$(
	hyprctl -j monitors |
		jq -r '.[] | select(.focused) | .activeWorkspace.id'
)

if [[ -z $current_ws || $current_ws == "null" ]]; then
	echo "Could not determine current workspace" >&2
	exit 1
fi

# Move Thunderbird from special workspace to the current one
hyprctl dispatch movetoworkspacesilent "${current_ws},address:${addr}"
