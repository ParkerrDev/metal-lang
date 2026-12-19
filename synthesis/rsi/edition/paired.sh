#!/usr/bin/env bash
# From the Metal root, pass a fresh directory or one containing prior runs.
set -euo pipefail
d=${1:?output directory}
mkdir -p "$d"
reference=synthesis/rsi/four/evidence/live.txt
validate() {
    diff -u <(tail -1 "$reference" | cut -d ' ' -f2-) <(tail -1 "$1" | cut -d ' ' -f2-)
}
for n in {1..6}; do
    modes=(grouped cached)
    if ((n%2==0)); then modes=(cached grouped); fi
    for mode in "${modes[@]}"; do
        flag=()
        if [[ $mode == grouped ]]; then flag=(grouped); fi
        f="$d/$n.$mode"
        if [[ ! -e "$f" ]]; then
            build/rsi-four-run 180 2601216 258211 "${flag[@]}" >"$f.tmp"
            validate "$f.tmp"
            mv "$f.tmp" "$f"
        fi
        validate "$f"
    done
done
for mode in grouped cached; do
    flag=()
    if [[ $mode == grouped ]]; then flag=(grouped); fi
    build/edition/peak build/rsi-four-run 180 2601216 258211 "${flag[@]}" >"$d/peak.$mode" 2>"$d/peak.$mode.err"
    validate "$d/peak.$mode"
    grep -q '^KERN_PEAK [1-9][0-9]* .* 0$' "$d/peak.$mode.err"
done
echo 'table timing { pair grouped_ms cached_ms'
for n in {1..6}; do
    echo "$n $(tail -1 "$d/$n.grouped"|cut -d ' ' -f1) $(tail -1 "$d/$n.cached"|cut -d ' ' -f1)"
done
echo '}'
echo 'table footprint { grouped_kib cached_kib attempts'
echo "$(grep '^KERN_PEAK' "$d/peak.grouped.err"|cut -d ' ' -f2) $(grep '^KERN_PEAK' "$d/peak.cached.err"|cut -d ' ' -f2) 258211"
echo '}'
