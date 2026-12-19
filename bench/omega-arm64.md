# Independent ARM64 measurements

18 December 2026 UTC · Drake Stapleton with OpenAI Codex. No benchmark defaults or official rankings change.

## Five unsigned tensor kernels

Omega won all five scalar comparisons against Metal, all five with both loops unrolled by four, and all five with its experimental ARM dot-product primitive. Fire won four of five scalar comparisons against Omega. The Metal translations used --io --opt --target aarch64 --no-solver. Only the compiler ran through emulation.

Each row below uses the **second full session**. Times include startup, reading a regular file, computing and capturing every output word. Fire and Metal columns show their faster scalar or four-term median. Omega dot uses a separate hardware-specific compiler extension. The generated peer programs do not use that instruction directly. These examples exercise integer inference kernels and omit model loading, softmax and token generation.

| Workload | Fire ms | Metal ms | Omega scalar ms | Omega dot ms |
|---|---:|---:|---:|---:|
| Prefill projection | 10.259 | 127.118 | 19.914 | 0.906 |
| Causal attention scores | 5.695 | 64.924 | 27.512 | 1.745 |
| Routed expert projection | 10.909 | 128.765 | 20.668 | 1.487 |
| Batched logits | 11.567 | 131.819 | 21.423 | 2.254 |
| One-token projection | 2.850 | 17.860 | 3.946 | 1.515 |

All seven binaries ran natively on one shared AArch64 Linux CPU. Each session rotated and reversed order over 42 measured blocks per shape after six control and warmup blocks. An independent outer-product implementation checked every output byte. Individual results can vary with CPU load and compiler choices.

[First session](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/tensor/first/medians.tsv) · [Repeat](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/tensor/repeat/medians.tsv) · [All wins and losses](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/tensor/repeat/pairs.tsv) · [Full report and data](https://github.com/drakestapleton/metal-lang/tree/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218) · [SHA-256 manifest](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/SHA256SUMS)

**Reproduction and alternative implementations.** The [program directories](https://github.com/drakestapleton/metal-lang/tree/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/tensor/programs) include the generated Metal sources, exact synthetic inputs and expected answers. Each fixtures.tar.gz contains six input and output pairs. The [protocol](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/tensor/kit/README.md) specifies byte layout, compiler versions, timing and checks. An idiomatic or SIMD Metal implementation that honors the same output contract would make this comparison stronger.

## Earlier suite follow-up

On CPUs 7 and 19, the earlier 12–12 result changed to **24 faster Omega wall medians** over 60 alternating measurements after two warmups. These are specialized implementations for immutable fixtures. The Metal utilities implement broader command languages. Compressed search still favored Metal on CPU time. Peak RSS favored Metal on 13 jobs and Omega on two, with nine ties. The later streaming variant has only six measured rounds. [Wall time](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/cli/confirm60/results.tsv) · [CPU time](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/cli/confirm60/cpu.tsv) · [Peak memory](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/cli/confirm60/rss.tsv) · [All blocks and hashes](https://github.com/drakestapleton/metal-lang/tree/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/cli/confirm60).

The revised Index translation retains the original loops. It recorded 96 faster Omega times against Metal and equal peak RSS on all 96 in the [CPU 19 repeat](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/index/confirm/index.tsv). Fire won pairs on CPU 9 against both the revised build and a compact variant. [Source efficiency, alternative builds and coverage](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/SUITES.md).

[All reruns and caveats](https://github.com/drakestapleton/metal-lang/blob/7ec4acfe53534fa9636f04e6ec1aff86c0244f58/bench/omega-arm64-1218/SUITES.md). The supplemental Linux fields overlap the M2 jobs. Fire was unrun on the separate Metal CLI jobs. Metal did not run on the M2.

---

## Independent ARM64 measurements, 17 December 2026

Drake Stapleton with OpenAI Codex. This report records one experiment comparing pinned builds with specialized seeded Omega kernels. The CLI implementations assume the measured schemas and flags. Results include startup and stdout handling. Wins use lower medians without a significance threshold. Small differences can be noise.

[Full report and data](https://github.com/drakestapleton/metal-lang/tree/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data) · [Artifact checksums](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/SHA256SUMS) · [All earlier comparisons](https://github.com/drakestapleton/metal-lang/tree/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/earlier)

### Metal CLI on Linux AArch64

[Utility revision](https://github.com/ParkerrDev/metal-lang/tree/01bd4902ff8982d2f8c758c2f9fffe61312505b6) with the [joint oracle](https://github.com/ParkerrDev/metal-lang/blob/786c378204ba4b2de024fab3128dd528783c7207/evaluation/cli/joint.py). Both contestants used logical CPUs 7 and 19. Each won 12 operations. The original Metal options were retained. The checks used the archived answers, including ordered digests and path multisets. Each job used two warmups and six alternating measurements, fewer than the published 60.

These native timings are specific to this shared ARM64 host. They should not be combined with published Intel measurements. A separate single-CPU sensitivity run gave Metal six wins and Omega 18. The initial two-CPU build gave Metal 14 wins and Omega 10. Fire was not timed on these 24 jobs.

[Final pair](https://github.com/drakestapleton/metal-lang/tree/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/cli/finalpair) · [Single CPU](https://github.com/drakestapleton/metal-lang/tree/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/cli/solo) · [First build](https://github.com/drakestapleton/metal-lang/tree/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/cli/metal) · [Checks](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/cli/expected.json)

| Operation | Metal ms | Omega ms | Omega outcome |
|---|---:|---:|---|
| alternatives | 81.2498510 | 120.0747255 | loss |
| apparent | 5.1255780 | 7.9756220 | loss |
| compact | 21.0523335 | 38.0012755 | loss |
| compressed | 10.0063700 | 50.3212125 | loss |
| count | 56.3992645 | 17.1151595 | win |
| default | 176.9578740 | 298.2655405 | loss |
| empty | 296.3360830 | 289.6520395 | win |
| entries | 1.5989995 | 0.5192530 | win |
| files | 5.4578610 | 4.7100225 | win |
| first | 25.1135015 | 20.5586090 | win |
| jpg | 147.3164250 | 144.5854145 | win |
| lines | 24.7722665 | 25.5203700 | loss |
| links | 144.2484920 | 143.1954090 | win |
| literal | 41.2702840 | 48.4817780 | loss |
| matching | 13.6920540 | 18.6557665 | loss |
| name | 25.3450320 | 16.0841575 | win |
| paths | 192.4274670 | 310.3687630 | loss |
| project | 39.9077020 | 33.3233580 | win |
| regex | 32.4275975 | 21.1268155 | win |
| sorted | 24.5395760 | 16.3358715 | win |
| status404 | 15.7484665 | 20.6987865 | loss |
| suffix | 160.4364715 | 184.4166770 | loss |
| sum | 23.8075290 | 16.8746370 | win |
| unrestricted | 191.3322945 | 300.8313310 | loss |

### Shared Linux results

The five overlapping field workloads ran separately on one DGX Spark CPU with stdin for all contestants. Fire fawk used an errno symbol adaptation. The native executables ran in rotating order with two warmups and six timed rounds, followed by byte comparison against the reference. Omega was faster in all five. It verified repeated input byte for byte before reusing projected output. This helps on periodic fixtures and may not generalize.

[Fire medians](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/fields/fire.tsv) · [Metal medians](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/fields/metal.tsv) · [Raw field trials](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/fields/trials.tsv)

The [matched programs](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/index/index2/index.tsv) ran on CPU 19 with 160 inputs per process and fresh output checks. Each task used two sessions with a warmup and four timed blocks per session. Randomized order was followed by its reverse. Each score averages the two session medians. Fire was faster than Omega on **pairs and partition**. Omega was faster than Fire on the other 94 and faster than Metal on 96. The median peak RSS comparison favored Omega over Fire and tied Metal on every program.

In a [separate tuning experiment](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/index/index4/index.tsv) and its [repeat](https://github.com/drakestapleton/metal-lang/blob/8b3f69f1e62c97428045c1c6c4e56c0622f0be6f/bench/omega-arm64-data/index/confirm/index.tsv), Omega was faster than both peers on all 96 programs. Two unrolled loops change control flow, so **these results are outside the strict matched design**. All runs used a shared host. The archive includes every measured block, prior versions and the output digests. It supports rescoring, with no claim of a fully reproducible compiler release or an official leaderboard result.

---

## Edition 8 ARM64 rerun and next-edition Omega port

19 December 2026 UTC · Drake Stapleton. No official Edition 8 leaderboard results or defaults change.

This rerun exercises the Edition 8 matched CLI schedule (`96` programs, `24` families, `160` inputs per launch, two sessions with one warmup and four measured blocks per session, reversed odd blocks), the separate startup probe (`2 × 21` launches on `0 123`), and an untimed exact `VmHWM` pass (`ptrace` stopping at `PTRACE_EVENT_EXIT`) on **native AArch64 Linux (DGX Spark, idle CPU 12)**. All `4,392 / 4,392` launches passed byte-exact stdout verification in `11.4 s` with zero `cpu_us == 0` samples.

- Omega compiler: `omega-mv` `83b1deb94` (`seed/out/omc`, SHA-256 `7b9a72400e1e701bb2b5226b144a5683564aa9bf43d580caf181b13bcbe9eae7`; `seed/out/omc-x86_64`, SHA-256 `8c1be04509e56faf54863b5a6c2f2663c5ad8dfce3b0b91f9682349a877a30f8`, identical compiler bytes at `4c2401362`).
- Metal compiler: Edition 8 commit `6b8b66f8` (`metal-cross build Suite.kn --io --opt --target aarch64` via `qemu-x86_64` for cross-compilation only; binary ran natively).
- C baseline: `gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0`, `-O3 Suite.c -o suite_c` (dynamic PIE).

| Entry | Elapsed ms | CPU ms | Startup ms | Exact `VmHWM` KiB (min-max) | Time | Mem | Source\* | Index | Ratio vs C |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| Omega-binsearch (`83b1deb94`) | 0.4001 | 0.2769 | 0.3663 | 56 (48-60) | 63.62 | 96.48 | 53.38 | 71.16 | 0.5938 |
| Omega-linear (`83b1deb94`) | 0.4074 | 0.2814 | 0.3628 | 56 (48-60) | 63.16 | 96.48 | 53.38 | 71.01 | 0.5997 |
| Metal (Ed 8 `6b8b66f8`) | 0.9965 | 0.8718 | 0.9374 | 68 (60-76) | 38.60 | 95.71 | 72.49 | 68.94 | 1.5040 |
| C (`gcc 13.3 -O3`, dynamic) | 0.6939 | 0.5615 | 0.6346 | 1500 (1480-1504) | 50.00 | 50.00 | 50.00 | 50.00 | 1.0000 |

\*Source scores reuse the exact per-task `o200k_base`, `cl100k_base`, and `p50k_base` counts from `docs/matched.csv` because all 96 kernels are unchanged (`pick()` is the driver and excluded from program tokens).

Head-to-head elapsed wins (`96` programs / `24` families):
- `Omega-binsearch` vs `Metal`: **96-0** programs, **24-0** families (`1.51x` to `3.06x` faster across all 96).
- `Omega-linear` vs `Metal`: **96-0** programs, **24-0** families.
- `Omega-binsearch` vs `Omega-linear`: **63-33** programs, **18-6** families (`1.015x`-`1.020x` quartile medians, up to `1.14x` on `q78 catalan`).
- `Omega-binsearch` vs `C`: **92-4** programs, **24-0** families.
- `Metal` vs `C`: **0-96** programs, **0-24** families.

Binary sizes (static ELF except dynamic `suite_c`):
- AArch64: `suite_omega_lin` `30,336 B`, `suite_omega_bin` `30,708 B`, `suite_metal` `47,844 B`, `suite_c` `70,936 B`.
- x86-64 (`target x86linux`, `qemu-x86_64` smoke check `0 123 -> 28` only): `suite_omega_x86_lin` `50,731 B` (down **3.70x** from `187,760 B` at `dbc6fed8c`), `suite_omega_x86_bin` `51,227 B`.

### Next-edition Linux x86-64 Omega compiler setup

`evaluation/matched/omega.py` keeps Edition 5-8 pins unchanged and prepares Edition 9 constants (`NEXT_VERSION = "4c2401362"`, `NEXT_COMMIT = "4c2401362d56e58aaadd6ec9e7e11595bb326adb"`, `NEXT_COMPILER = "8c1be04509e56faf54863b5a6c2f2663c5ad8dfce3b0b91f9682349a877a30f8"`) with binary-search `pick()` dispatch matching `short.py`:

```sh
git clone https://github.com/drakestapleton/omega-mv omega-src
git -C omega-src checkout 4c2401362d56e58aaadd6ec9e7e11595bb326adb
echo "8c1be04509e56faf54863b5a6c2f2663c5ad8dfce3b0b91f9682349a877a30f8  omega-src/seed/out/omc-x86_64" | sha256sum -c
export OMEGA_ROOT="$PWD/omega-src"
```

### Limits

- These timings are an independent AArch64 host run on one shared machine (`host_cpu_spark_a64`). They must not be compared directly with the published x86-64 leaderboard.
- `metal-cross --target aarch64` emitted a `64 KiB`-aligned static PIE executable with `0.9374 ms` startup on Spark (compared to `0.2813 ms` on x86-64 in Edition 8). Its startup syscalls were not traced (`NOT_RUN` due to a transient SSH timeout after the run completed).
- **Native x86-64 hardware timing for Omega `4c2401362` is `NOT_RUN`.** The x86-64 binaries were only size-checked and smoke-checked under `qemu-x86_64`.
