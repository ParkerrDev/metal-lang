#!/usr/bin/env bash
# Only the learned predictor, with the same 65536-byte output protocol.
set -euo pipefail
e=synthesis/rsi/edition
f=synthesis/rsi/four
d=$(mktemp -d build/rsi-targets.XXXXXXXX)
echo "$d"
cat build/rsi-four-distilled.kn "$e/serve.fields.metl" "$f/predict.fields.metl" "$f/ones.metl" "$f/predict.metl" "$e/original.metl" "$e/serve.metl" >"$d/original.metl"
helpers=()
if grep -q "ones(" build/rsi-policy.metl; then helpers+=("$f/ones.metl"); fi
cat "$e/serve.fields.metl" "${helpers[@]}" build/rsi-policy.metl "$e/adapter.metl" "$e/serve.metl" >"$d/compiled.metl"
echo 'target,method,bytes,peak_kib,sha256' >"$d/predictors.csv"
for arch in x86_64 aarch64; do
    for mode in original compiled; do
        path="$d/$mode.$arch"
        peak=NA
        if [[ $arch == aarch64 ]]; then
            ./metal-cross build "$d/$mode.metl" --target aarch64 --io --opt -o "$path"
            qemu-aarch64-static "$path" >"$path.out"
        else
            ./metal build "$d/$mode.metl" --io --opt -o "$path"
            build/edition/peak "$path" >"$path.out" 2>"$d/peak"
            peak=$(awk '$1=="KERN_PEAK" && $5==0 {print $2}' "$d/peak")
            [[ $peak =~ ^[1-9][0-9]*$ ]]
        fi
        [[ $(stat -c %s "$path.out") == 65536 ]]
        cmp "$d/original.x86_64.out" "$path.out"
        echo "$arch,$mode,$(stat -c %s "$path"),$peak,$(sha256sum "$path.out" | cut -d' ' -f1)" >>"$d/predictors.csv"
    done
done
cat "$d/predictors.csv"
