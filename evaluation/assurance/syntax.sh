#!/usr/bin/env bash
# Tokenizer is used only for offline source measurement. No model receives it.
set -euo pipefail
export LC_ALL=C
d=$(mktemp -d build/assurance-syntax.XXXXXXXX)
echo "$d"
echo 'program,form,round,compile_us,artifact_bytes' >"$d/compile.csv"
files=()
for src in evaluation/assurance/speed.metl build/rsi-{inference,four-run,train,stage}.metl; do
    name=$(basename "$src" .metl)
    cp "$src" "$d/$name.short"
    ./metal expand "$src" >"$d/$name.proc"
    files+=("$d/$name.short" "$d/$name.proc")
    flags=(--io --opt)
    if [[ $name == rsi-stage ]]; then flags+=(--files --spawn); fi
    for i in {1..10}; do
        order=(short proc)
        if ((i%2==0)); then order=(proc short); fi
        for form in "${order[@]}"; do
            out="$d/$name.$form.$i"
            before=${EPOCHREALTIME/./}
            ./metal build "$d/$name.$form" "${flags[@]}" -o "$out"
            delta=$((${EPOCHREALTIME/./}-before))
            if ((i>1)); then cmp "$out" "$d/$name.short.1"; fi
            echo "$name,$form,$i,$delta,$(stat -c %s "$out")" >>"$d/compile.csv"
        done
        cmp "$d/$name.short.$i" "$d/$name.proc.$i"
    done
done
# The same o200k_base counter used by the language index. One call per batch.
uv run --no-project --with tiktoken==0.14.0 python -c '
import sys, tiktoken
enc = tiktoken.get_encoding("o200k_base")
for path in sys.argv[1:]:
    with open(path, encoding="utf-8") as source:
        print(len(enc.encode_ordinary(source.read())))
' "${files[@]}" >"$d/tokens"
echo 'program,form,bytes,o200k_base,bits_per_byte' >"$d/syntax.csv"
for f in "${files[@]}"; do
    read -r tokens
    entropy=$(od -An -v -tu1 "$f" | awk '{for(i=1;i<=NF;i++){freq[$i]++; n++}}
        END {for(i in freq) {p=freq[i]/n; h-=p*log(p)/log(2)} printf "%.5f", h}')
    name=${f##*/}
    echo "${name%.*},${name##*.},$(stat -c %s "$f"),$tokens,$entropy" >>"$d/syntax.csv"
done <"$d/tokens"
cat "$d/syntax.csv"
