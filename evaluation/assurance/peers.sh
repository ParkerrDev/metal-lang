#!/usr/bin/env bash
# Read only public Git references. Keep the last good observation on outage.
set -euo pipefail
cd "$(dirname "$0")"
state=${XDG_STATE_HOME:-"$HOME/.local/state"}/metal/peers
mkdir -p "$state"
exec 9>"$state/.lock"
flock -n 9
status=0
while read -r name repo first; do
    old=$first
    if [[ -f $state/$name ]]; then read -r old <"$state/$name"; fi
    [[ $old =~ ^[a-f0-9]{40}$ && $repo =~ ^[a-zA-Z0-9_-]+/[a-zA-Z0-9_-]+$ ]] || exit 2
    url=https://github.com/$repo
    if ! head=$(GIT_TERMINAL_PROMPT=0 timeout 30 git ls-remote --exit-code "$url.git" HEAD | cut -f1) ||
       [[ ! $head =~ ^[a-f0-9]{40}$ ]]; then
        echo "$name unreachable $old"
        status=1
        continue
    fi
    if [[ $head == "$old" ]]; then
        echo "$name unchanged $head"
    else
        echo "$name changed $url/compare/$old...$head"
        printf '%s %s %s %s\n' "$(date -u +%FT%TZ)" "$name" "$old" "$head" >>"$state/history"
    fi
    printf '%s\n' "$head" >"$state/$name.new"
    mv "$state/$name.new" "$state/$name"
done <peers.txt
exit "$status"
