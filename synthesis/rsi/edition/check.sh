#!/usr/bin/env bash
set -euo pipefail
d=$(mktemp -d build/rsi-policy-check.XXXXXXXX)
echo "$d"
e=synthesis/rsi/edition
f=synthesis/rsi/four
# Constant, first condition guaranteed, edges, unused suffix, all features.
for spec in '0' '0 387 388' '2 398 807 511 290' '5 257 400 260' '3 256 513 770 1027 1284 1541 510 799' \
            '6' '1 255' '5 400 1792' '0 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256 256'; do
    echo "list compact_policy { $spec }" >"$d/model.kn"
    cat "$d/model.kn" "$e/emit.metl" >"$d/emit.metl"
    ./metal build "$d/emit.metl" --io --opt -o "$d/emit"
    status=0
    "$d/emit" >"$d/short" 2>"$d/reason" || status=$?
    case $spec in
        6) fault=default ;;
        '1 255'|'5 400 1792') fault=decision ;;
        '0 256 '*) fault=length ;;
        *) fault= ;;
    esac
    if [[ -n $fault ]]; then
        [[ $status == 2 && ! -s $d/short ]]
        grep -Fxq "invalid $fault" "$d/reason"
        continue
    fi
    [[ $status == 0 ]]
    extra=()
    if grep -q 'edges(' "$d/short"; then extra+=("$e/edges.metl"); fi
    cat "$d/model.kn" "$e/inference.fields.metl" "$f/predict.fields.metl" "$f/ones.metl" \
        "$f/predict.metl" "${extra[@]}" "$d/short" "$f/timing.metl" "$e/inference.metl" >"$d/check.metl"
    ./metal build "$d/check.metl" --io --opt -o "$d/check"
    "$d/check" >"$d/inference.kn"
    ./metal check "$d/inference.kn"
done
cmp "$e/evidence/policy.metl" build/rsi-policy.metl
