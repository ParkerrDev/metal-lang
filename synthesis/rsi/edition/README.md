# Compiling the learned search policy

On 19 December 2026 the goal was to at least halve training time for the recorded 258,211 proposals, preserve all 49 non-time checkpoint fields and compile a smaller predictor without changing a single prediction. All three checks passed. [Raw results](evidence) accompany the [safety, proof and target report](../../../evaluation/assurance/README.md).

## What learns

The [three-input trainer](../README.md) compares seven methods, including weight edits, crossover, deletion, learned operator choice, exhaustive local repair and a masked diffusion control. Its compiler emits a replacement for the trainer's own majority function. The rebuild has to reproduce both the learned weights and the compiler bytes. The [current run](evidence/three.kn) retained the same model. No recursive challenger beat the indexed incumbent on validation.

The [four-input learner](../four/README.md) evolves a decision list over truth-table features. A second learner allocates proposals among five kinds of edit using the accumulated gain. The [distiller](../four/distill.metl) checks 4,096 subsets and reduces the winning policy from 12 rules to five. A new [Metal generator](emit.metl) then turns those tokens into a [short procedure](evidence/policy.metl). It shares a population count, computes later features only when needed and removes an unconditional final test. The output has four conditional branches. The generator accepts bounded integers, writes only fixed pieces of source and validates even unused tokens. No proposal is allowed to rewrite its checker, its objective or a test case.

This is bounded recursive improvement of a trainer and its search policy. The compiler executable, correctness rules and benchmark harness remain fixed. A cheaper search does not imply better answers. For this closed grammar the fastest deployment strategy remains the verified recipe table. The predictor is useful for searching without the table.

## Where the time went

The [price calculation](../four/sweep.metl) computes losses for all 16 deletions, 24,576 substitutions and 120 swaps from the current parent. For each position, sum the costs with that position deleted. Only rows reaching the position can change. A histogram accumulates each action's savings by feature value. A prefix sum gives the exact saving at each threshold. Accepted edits invalidate the cache. The [training loop](../four/run.metl) waits for 512 consecutive non-improvements before paying this cost. It rescores cached improvements against the ungrouped rows. The [direct checker](../four/neighbors.metl) compares every cached price against a direct evaluation at the reference stopping point.

| Workload | Control median | New median | Ratio |
| --- | ---: | ---: | ---: |
| [258,211 proposals](evidence/pairs.kn), six alternating pairs | 8,317.5 ms | 417 ms | 19.95× |
| [32,768 proposals](evidence/seeds.kn), 16 additional seeds | 912 ms | 227.5 ms | 4.01× |
| [65,536 predictions](evidence/inference.kn), eight alternating pairs | 12.016 ms | 0.668 ms | 17.98× |

Ratios divide the two medians. Training compares the grouped evaluator with the cached evaluator, excluding setup. The long run used seed 2601216. Two completed pairs survived an interruption. One partial attempt ended at proposal 69,475 and was excluded. Four further complete pairs finished the set. Every pair matched all non-time fields. The loop accepted 41 improvements, with 11 validation promotions. A separate [congested run](evidence/cache.txt) is retained outside the timed pairs. Peak memory increased from 7,988 to 8,228 KiB. CPU load varied. Report these as local observations.

The 16 extra seeds 2601233 through 2601248 kept all 49 non-time fields equal between modes. Caching won on each seed. The earlier [16-seed controls](evidence/trials.kn) separately compared proposal strategies. Learned selection beat uniform choice eight times, tied three times and lost five times on validation. [The aggregate](evidence/summary.kn) matches the prior edition. Keeping scoring and proposal choice separate avoids confusing a cheaper evaluator with a better learner.

### Smaller executable, same decisions

| Linux predictor | Interpreter | Generated | Reduction |
| --- | ---: | ---: | ---: |
| x86-64 | 2,443 B | 1,335 B | 45.4% |
| AArch64 | 3,320 B | 1,944 B | 41.4% |

The [standalone builds](evidence/predictors.csv) emit a 65,536-byte vector. Both builds on both CPUs emitted identical bytes. Native x86-64 used 84 and 88 KiB peak including the output buffer. AArch64 ran under QEMU, so no comparable native memory figure is given. Executable size and peak resident memory are different quantities.

The [independent search](evidence/compiled.kn) rebuilt the reachable layers on 256 reserved queries. It took 190,490,884 probes with the generated policy against 191,706,327 with the training-selected fixed order, a reduction of 0.634%. The [earlier interpreter](evidence/replay.kn) produced the same counts. The measured full-search medians were 461.4 and 465.1 ms in the paired comparison. The difference is small relative to timing variability. Inference speedup does not carry through to all of search.

## Reproduce

Use the [Linux prerequisites](../README.md). Run these targets from the checkout root. The default tests include malformed books, invalid checkpoints, five additional generated policies, four invalid token streams and the direct price check. The comparison targets write fresh results below `build/`.

```sh
make solver
make rsi-four-test rsi-bench
make rsi-specialize rsi-targets rsi-four-bench
make rsi-assurance rsi-proof rsi-syntax
make rsi-paired rsi-seeds
make rsi-four-controls
```

For exact replay on a particular CPU, prefix the measurement commands with `taskset -c CPU`. The recorded comparisons used logical CPU 10 on an i9-14900HX. The two primary learners, their policy generator, search and inference are written in Metal. Make and shell launch the programs. The compiler, native hosts, proof systems and external measurement tools use their existing implementations.

## Limits and capability map

| Area | Evidence here | Boundary |
| --- | --- | --- |
| Genetic synthesis and ML | [Seven methods](../learn.metl), typed mutations, online feedback, distillation and regenerated code | Fixed grammars and splits. No general language model or unrestricted compiler rewrite |
| Chip design | [Minimum Boolean expression trees](../four/check.metl) | No gate library, routing, power or timing closure |
| Compression | [Packed recipes](../four/README.md) and the [compressed search study](../../../evaluation/cli/README.md) | Application-specific formats and hosts |
| 3D | [Native geometry](../../../docs/language.md#native-geometry) and [homepage renderer](../../../docs/effects/header.metl) | Renderer and browser host tested separately |
| Tables and databases | [Integer tables](../../../docs/language.md#native-integer-tables), keyed results and queries | No transactional database guarantee |
| Systems and parallel workloads | [Native tasks](../../../docs/tasks.md), [desktop builds](../../../native/desktop) and [GPU experiments](../../../native/gpu) | Different CPU, ABI and accelerator scopes |

Rust and C are relevant systems baselines, Lean is a proof baseline, Bend, Mojo and CUDA are relevant to parallel workloads, and ZeroLang and Blood are among the [monitored languages](../../../evaluation/assurance/README.md). These runs establish no head-to-head victory or drop-in replacement claim. A comparison needs the same inputs, output contract, resource limits, target and proof obligations for each entry.
