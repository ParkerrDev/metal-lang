#!/usr/bin/env bash
# Fresh seeds held back from the original 16-seed controls. Compare at equal work.
set -euo pipefail
d=${1:?output directory}
mkdir -p "$d"
echo 'table validation { seed edits accepted promotions training development grouped_ms cached_ms'
for seed in {2601233..2601248}; do
    order=(grouped cached)
    if ((seed%2==0)); then order=(cached grouped); fi
    for m in "${order[@]}"; do
        args=()
        if [[ $m == grouped ]]; then args+=(grouped); fi
        f=$d/$seed.$m
        if [[ ! -e $f ]]; then
            build/rsi-four-run 120 "$seed" 32768 "${args[@]}" >"$f.new"
            [[ $(tail -1 "$f.new" | cut -d' ' -f2) == 32768 ]]
            mv "$f.new" "$f"
        fi
        build/rsi-four-fit status <"$f" >"$d/status"
        tail -1 "$f" | awk 'NF!=50 || $2!=32768 {exit 1}'
    done
    diff -u <(tail -1 "$d/$seed.grouped" | cut -d' ' -f2-) <(tail -1 "$d/$seed.cached" | cut -d' ' -f2-)
    printf '%s %s %s %s\n' "$seed" "$(tail -1 "$d/$seed.grouped" | cut -d' ' -f2-6)" \
        "$(tail -1 "$d/$seed.grouped" | cut -d' ' -f1)" "$(tail -1 "$d/$seed.cached" | cut -d' ' -f1)"
done
echo '}'
