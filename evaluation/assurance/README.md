# Metal safety, verification and target benchmarks

Measured on 2026-12-19 on an Intel Core i9-14900HX running x86-64 Linux. The compiler was [c79920fe](https://github.com/ParkerrDev/metal-lang/commit/c79920fe78c53dce5a856e9a4845ef6d846bcdbd). The [training experiment](../../synthesis/rsi/edition/README.md) uses the same compiler. Open the [two coverage charts and timings](coverage.html) locally.

## Repeat the tests

Run at the repository root. Use the [RSI prerequisites](../../synthesis/rsi/README.md), GCC, Bash 5, uv, Lean, Unicorn and the [desktop test tools](../../native/desktop/README.md). Set up the solver first. Source counting uses the public o200k_base encoding in tiktoken 0.14.0. No training, inference or policy generation runs in the tokenizer.

```sh
make solver metal metal-cross
make rsi-assurance
make rsi-proof
make rsi-syntax
make rsi-targets
make desktop-test
python3 -B -m bench.desktop
```

Each measurement script prints its fresh results directory. The archived [measurements](evidence) remain fixed. Timing runs used CPU 10. Times include launch for compiler and proof commands. Runtime samples use the task's monotonic clock. Peak resident memory comes from a separate [observer](../observe/peak.c) run. Peaks include process overhead and are page-granular, not heap allocation counts. Other tasks were active on this host.

## What the checks catch

[The harness](run.sh) checks exit status and the exact expected diagnostic. Arithmetic and semantic counterexamples must also supply a model. For each category the table pools seven launches per fixture. The last column gives the largest peak across those fixtures. Timings have different workload mixes and should be compared within a fixture.

| Category | Distinct fixtures | Checks passed | Median per call | Highest peak |
| --- | --- | ---: | ---: | ---: |
| Safety | 4 accepted, 5 rejected | 63/63 | 0.248 ms | 37,288 KiB |
| Mathematical proofs | 2 valid, 2 false | 28/28 | 10.041 ms | 37,804 KiB |
| External specifications | 2 valid, 2 false | 28/28 | 3.063 ms | 36,280 KiB |
| Unresolved without solver | 1 unresolved | 7/7 | 0.245 ms | 368 KiB |

- **Safety.** Increment overflow (E30), zero divisor (E31), unchecked indexing (E20), conflicting borrow (E96) and write through a read-only view (E97) are rejected. [A task indexing past a buffer](bounds.metl) separately exits 2 before writing output in both default and optimized builds. Runtime trapping and compile-time rejection are different outcomes.
- **Math.** A [square bound](../../examples/square.kn) with a law and a forbidden case checks in 0.233 ms. Lowering the bound to 65,024 produces a counterexample at 255. The [sum invariant and postcondition](../../examples/sum.kn) check in 8.342 ms. Replacing n+1 by n+2 in the postcondition fails with E33. E47 without the solver leaves the result unresolved.
- **Formal verification.** Independent specs for [clamp](../../examples/specs/clamp.kn) and [mask](../../examples/specs/mask.kn) both pass. Changing the cap to 99 or corrupting bit eight yields E34. The [wrong implementation](../../tests/rsi-wrong.metl) agrees on the low eight bits. Testing only those lanes would miss the fault.
- **Proof replay.** [Lean](Price.lean) proves that subtracting first-match gains from the deletion baseline gives the direct cost for a list of rows, and that the last condition in this specialized policy is redundant under the stated population bound. [Five runs](evidence/proof.csv) accepted both lemmas at a median 252.127 ms per file. Reversing the sign or weakening the bound failed in all ten negative runs. The lemmas concern mathematical integers and an abstract population count. Histogram indexing, overflow checks, generated code, solver soundness and the operating system remain outside those lemmas.

[All diagnostics and source sizes](evidence/checks.csv) · [Memory samples](evidence/peak.csv) · [Proof controls](proof.sh)

## Defaults and effort

Use source length, required flags and independent checks as reproducible proxies for author effort. No human time or first-attempt success rate was measured. All five invalid safety examples failed with safety checks enabled by default. The task requires `--io` for its effects. The pure checks need no safety switches. Adding a saturation guard took the increment from 15 to 51 bytes. Guarding division and indexing also requires specifying what to return outside the valid domain. Passing those safety checks alone says nothing about whether that fallback is correct for the application.

[The same workload](speed.metl) clamps and measures 4,194,304 distances, checking the sum against a closed form. Ten alternating pairs of default `--io` and `--io --opt` runs gave these [samples](evidence/speed.csv).

| Build | Runtime median | Executable | Peak |
| --- | ---: | ---: | ---: |
| Default | 10.717 ms | 4,503 B | 24 KiB |
| Optimized | 10.515 ms | 4,265 B | 24 KiB |

Default took about 1.9% longer in this microbenchmark. Individual times overlap. Neither build needs unchecked arithmetic or an unsafe memory mode.

## Syntax, tokens and compilation

Ten alternating short/expanded pairs for each of five sources produced **50 byte-identical pairs**. All repeated artifacts within a source matched. Summing the source measurements gives 27,153 tokens with `short` and 27,169 expanded, a 16-token saving. The compiler stage costs two more tokens in short form. Most of these files are unchanged between forms. Byte entropy is the Shannon entropy of individual byte frequencies, not a model's uncertainty or a measure of execution speed.

| Source | Short / expanded tokens | Short / expanded bits per byte | Median compile time in µs, short / expanded |
| --- | ---: | ---: | ---: |
| Speed kernel | 170 / 176 | 4.695 / 4.782 | 326 / 324 |
| Policy comparison | 790 / 796 | 4.864 / 4.882 | 381 / 378 |
| Four-input search | 5,402 / 5,404 | 4.763 / 4.767 | 696 / 657 |
| Three-input trainer | 8,439 / 8,443 | 4.677 / 4.682 | 7,825 / 8,062 |
| Compiler stage | 12,352 / 12,350 | 4.805 / 4.806 | 12,038 / 11,860 |

[Source data](evidence/syntax.csv) · [Compilation samples](evidence/compile.csv) · [Method](syntax.sh)

## Determinism and target count

One tested compiler host, two native CPU architectures, six CPU and OS combinations, and one virtual target. Separate CPU families, output formats and tested environments when counting support.

| Target | Rebuild checks | Local execution |
| --- | --- | --- |
| x86-64 Linux | 5/5 equal, median build 5.910 ms | Native |
| AArch64 Linux | 5/5 equal, 6.732 ms | QEMU |
| Wasm32 | 5/5 equal, 7.034 ms | WABT |
| x86-64 and AArch64, Windows and macOS | Desktop bridge and format checks | ABI emulation only in this run |

Five fresh verified clamp builds per target produced identical bytes within each target, with all 105 outputs correct. Resuming the learner after 10,001 proposals reproduced all 49 non-time fields at proposal 258,211. Timing values themselves vary. The desktop suite separately rebuilt seven programs for all six combinations, with 105 program checks per Linux target. The two suites have different denominators. A separate SM89 [GPU experiment](../../native/gpu) does not provide a general GPU compiler backend.

[Build hashes](evidence/rebuild.csv) · [42 desktop artifacts](evidence/desktop.csv) · [Linux execution](evidence/desktop.log) · [Desktop and bridge tests](evidence/proofs.log)

[Mercury Research via The Register](https://assets.theregister.com/2026/08/21/202612/) puts Arm at 15.3% of the Q2 2026 client market. The chart estimates x86 as the 84.7% remainder in a two-family approximation. Shipments cannot identify a worldwide installed base or distinguish every instruction set variant. [Can I Use](https://caniuse.com/wasm-bigint) reports 97.13% of November 2026 global browser usage supports the Wasm BigInt interface used for signed 64-bit values. That is a compatibility proxy for suitable web programs. A device census would require joint hardware, OS, runtime, feature and policy data. Worldwide native support and the fraction of physical devices that can run Metal are unknown.

## Following other projects

Run `bash evaluation/assurance/peers.sh` to compare public HEADs with the [19 December snapshot](peers.txt) and later observations in `$XDG_STATE_HOME/metal/peers` (default `~/.local/state/metal/peers`). Failures retain the last good observation. The weekly check follows [ZeroLang](https://github.com/vercel-labs/zerolang), [Blood](https://github.com/anomalyco/blood), [Omega](https://github.com/drakestapleton/omega-mv), [H0](https://github.com/h0lang/h0), [Rattle](https://github.com/anthropics/rattle), [ilo](https://github.com/ilo-lang/ilo) and [Gig](https://github.com/UBIDECO/gig). A changed revision triggers review. It conveys no benchmark result on its own.
