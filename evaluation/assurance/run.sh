#!/usr/bin/env bash
# From the repository root. Publish observations only on complete success.
set -euo pipefail
export LC_ALL=C PATH="$PWD/.venv/bin:$PATH"
a=evaluation/assurance
d=$(mktemp -d build/assurance.XXXXXXXX)
echo "$d"
trap 'echo "failed at line $LINENO in $d" >&2' ERR
printf '%s\n' 'group,case,expected,source_bytes,round,wall_us' >"$d/checks.csv"
printf '%s\n' 'group,case,peak_kib' >"$d/peak.csv"
printf '%s\n' 'target,round,build_us,bytes,sha256,outputs' >"$d/rebuild.csv"
printf '%s\n' 'flags,round,code_bytes,run_ns' >"$d/speed.csv"

# Preserve failure reasons. A timeout, malformed input or missing prover
# is never counted as the expected counterexample.
probe() {
    local group=$1 name=$2 expected=$3 src=$4 rc=0 marker='"success":true'
    shift 4
    local bytes before status delta record
    local -a cmd=(./metal --json check "$src" "$@")
    bytes=$(wc -c <"$src")
    if [[ $expected != ok ]]; then rc=1; marker="\"code\":\"$expected\""; fi
    for i in {1..7}; do
        status=0
        before=${EPOCHREALTIME/./}
        "${cmd[@]}" >"$d/check" 2>&1 || status=$?
        delta=$((${EPOCHREALTIME/./}-before))
        [[ $status == "$rc" && $delta -gt 0 ]]
        grep -Fq "$marker" "$d/check"
        case $expected in E20|E30|E31|E33|E34) grep -Fq '"model":"(' "$d/check" ;; esac
        echo "$group,$name,$expected,$bytes,$i,$delta" >>"$d/checks.csv"
    done
    build/edition/peak "${cmd[@]}" >"$d/peak" 2>&1
    record=$(awk -v rc="$rc" '$1=="KERN_PEAK" && $2>0 && $5==rc {print $2}' "$d/peak")
    [[ $record =~ ^[0-9]+$ ]]
    echo "$group,$name,$record" >>"$d/peak.csv"
}
echo 'fn main(x)=x+1' >"$d/increment.metl"
echo 'fn main(x)=if x<9223372036854775807 {x+1} else {x}' >"$d/saturate.metl"
echo 'fn main(x)=10/x' >"$d/divide.metl"
echo 'fn main(x)=if x!=0 {10/x} else {0}' >"$d/guard.metl"
printf 'list xs { 12 34 }\nfn main(x)=xs[x]\n' >"$d/index.metl"
sed 's/=xs\[x\]/=if x>=0 \&\& x<2 {xs[x]} else {0}/' "$d/index.metl" >"$d/bounded.metl"
sed 's/write(1/text[0]=10; write(1/' "$a/borrow.metl" >"$d/alias.metl"
sed 's/text\[0\]=10; write/view[0]=10; write/' "$d/alias.metl" >"$d/readonly.metl"
sed 's/65025/65024/' examples/square.kn >"$d/square.metl"
sed 's/(n+1)/(n+2)/' examples/sum.kn >"$d/sum.metl"
sed 's/,100)/,99)/' bench/clamp.kn >"$d/clamp.metl"
probe safety increment E30 "$d/increment.metl"
probe safety saturate ok "$d/saturate.metl"
probe safety divide E31 "$d/divide.metl"
probe safety guard ok "$d/guard.metl"
probe safety index E20 "$d/index.metl"
probe safety bounded ok "$d/bounded.metl"
probe safety alias E96 "$d/alias.metl" --io
probe safety readonly E97 "$d/readonly.metl" --io
probe safety borrow ok "$a/borrow.metl" --io
probe proof square ok examples/square.kn
probe proof false_bound E34 "$d/square.metl"
probe proof sum ok examples/sum.kn
probe proof false_sum E33 "$d/sum.metl"
probe spec clamp ok bench/clamp.kn --spec examples/specs/clamp.kn
probe spec off_by_one E34 "$d/clamp.metl" --spec examples/specs/clamp.kn
probe spec mask ok examples/mask.kn --spec examples/specs/mask.kn
probe spec wrong_lane E34 tests/rsi-wrong.metl --spec examples/specs/mask.kn
probe unresolved no_solver E47 examples/sum.kn --no-solver

for flags in default opt; do
    args=(--io)
    if [[ $flags == opt ]]; then args+=(--opt); fi
    ./metal build "$a/bounds.metl" "${args[@]}" -o "$d/bounds"
    rc=0
    "$d/bounds" >"$d/out" 2>"$d/error" || rc=$?
    [[ $rc == 2 && ! -s $d/out ]]
    grep -q 'task failed' "$d/error"
    ./metal build "$a/speed.metl" "${args[@]}" -o "$d/$flags"
    ./metal expand "$a/speed.metl" >"$d/speed.expanded"
    ./metal build "$d/speed.expanded" "${args[@]}" -o "$d/expanded"
    cmp "$d/expanded" "$d/$flags"
    build/edition/peak "$d/$flags" >"$d/out" 2>"$d/peak"
    grep -Eq '^KERN_PEAK [1-9][0-9]* .* 0$' "$d/peak"
    echo "runtime,$flags,$(awk '/KERN_PEAK/ {print $2}' "$d/peak")" >>"$d/peak.csv"
done
for i in {1..10}; do
    order=(default opt)
    if ((i%2==0)); then order=(opt default); fi
    for flags in "${order[@]}"; do
        ns=$("$d/$flags")
        [[ $ns =~ ^[1-9][0-9]*$ ]]
        echo "$flags,$i,$(stat -c %s "$d/$flags"),$ns" >>"$d/speed.csv"
    done
done
for target in x86_64 aarch64 wasm32; do
    compiler=./metal
    if [[ $target == aarch64 ]]; then compiler=./metal-cross; fi
    for i in {1..5}; do
        out=$d/$target.$i
        before=${EPOCHREALTIME/./}
        "$compiler" build bench/clamp.kn --spec examples/specs/clamp.kn --target "$target" -o "$out"
        delta=$((${EPOCHREALTIME/./}-before))
        cmp "$out" "$d/$target.1"
        for x in 0 1 99 100 101 267 2147483647; do
            case $target in
                x86_64) value=$("$out" "$x") ;;
                aarch64) value=$(qemu-aarch64-static "$out" "$x") ;;
                wasm32)
                    value=$(wasm-interp "$out" --run-export=main --argument=i64:"$x")
                    [[ $value == "main(i64:$x) => i64:"* ]]
                    value=${value##*:} ;;
            esac
            [[ $value == "$((x>100?100:x))" ]]
        done
        echo "$target,$i,$delta,$(stat -c %s "$out"),$(sha256sum "$out" | cut -d' ' -f1),7" >>"$d/rebuild.csv"
    done
done
for program in rsi-four-run rsi-inference; do
    ./metal expand "build/$program.metl" >"$d/$program.expanded"
    ./metal build "$d/$program.expanded" --io --opt -o "$d/expanded"
    cmp "$d/expanded" "build/$program"
done
# Same mutation decisions across a checkpoint, including feedback counters.
build/rsi-four-run 90 2601216 10001 >"$d/start"
build/rsi-four-run 90 0 248210 <"$d/start" >"$d/end"
diff -u <(tail -1 synthesis/rsi/four/evidence/live.txt | cut -d' ' -f2-) <(tail -1 "$d/end" | cut -d' ' -f2-)
build/rsi-inference >"$d/inference.kn"
./metal check "$d/inference.kn"
echo 'Verified 126 diagnostics, 2 runtime guards, 15 builds, 105 target outputs, 4 expansion pairs and a split training replay.' | tee "$d/complete"
