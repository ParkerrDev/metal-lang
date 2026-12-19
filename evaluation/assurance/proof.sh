#!/usr/bin/env bash
# Kernel replay plus a negative control for each theorem.
set -euo pipefail
d=$(mktemp -d build/assurance-proof.XXXXXXXX)
echo "$d"
f=evaluation/assurance/Price.lean
sed 's/r.deleted - r.replacement/r.replacement - r.deleted/' "$f" >"$d/reversed.lean"
sed 's/(bound : d ≤ 16)/(bound : d ≤ 20)/' "$f" >"$d/unsound.lean"
echo 'file,round,wall_us,exit_code' >"$d/proof.csv"
for i in {1..5}; do
    for name in Price reversed unsound; do
        file="$d/$name.lean"
        if [[ $name == Price ]]; then file=$f; fi
        rc=0
        before=${EPOCHREALTIME/./}
        lean -j1 -DwarningAsError=true "$file" >"$d/$name.log" 2>&1 || rc=$?
        elapsed=$((${EPOCHREALTIME/./}-before))
        case $name in
            Price) [[ $rc == 0 ]] ;;
            reversed) [[ $rc == 1 ]]; grep -Eqi 'omega.*(failed|could not prove|counterexample)|unsolved goals' "$d/$name.log" ;;
            unsound) [[ $rc == 1 ]]; grep -Eqi 'omega.*(failed|could not prove|counterexample)|unsolved goals' "$d/$name.log" ;;
        esac
        echo "$name,$i,$elapsed,$rc" >>"$d/proof.csv"
    done
done
cat "$d/proof.csv"
