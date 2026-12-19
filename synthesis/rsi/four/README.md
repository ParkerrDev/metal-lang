# Four-input bitwise synthesis in Metal

The compiler can replace a pure four-argument function with a minimum expression over AND, OR, XOR and NOT. The experiment also trains a separate model to choose the order in which a search tries these operations. The compiler uses the verified recipe directly once the search has been done.

See the [new cache and compiled predictor](../edition/README.md) for current timing, memory and cross-target results.

## Compile and check a function

Use the [same Linux tools as the three-input experiment](../README.md). Run these commands from the checkout root. Choose a fresh output directory for each compilation.

```sh
make solver
make rsi-four
d=synthesis/rsi/four
build/metal-rsi compile4 "$d/example.metl" "$d/example.spec.metl" build/four-demo
build/four-demo/program.x86_64 1 2 3 4
make rsi-four-test
make rsi-four-bench
```

The [example](example.metl) returns `-8`. The [spec](example.spec.metl) states the same function more directly. The driver proves and builds both the input and the synthesized expression, then keeps the smaller artifact on each target, preferring the candidate on ties. The example went from 653 to 590 bytes on x86-64, 792 to 676 bytes on AArch64 and 68 to 53 bytes in Wasm. Only use results from successful runs with a `complete` marker. Keep source and spec files stable while compiling.

The new test target includes the three-input suite. It checks truncated, oversized and corrupt recipe books, rejects broken checkpoints, compares resumed training to uninterrupted training, and checks the compact policy against a saved result. The benchmark recompiles that policy into an independent search program.

## What the compiler proved

**Goal met.** The [256 reserved functions](evidence/panel.kn) used 1,597 gates against a fixed budget of 2,615, a 38.9% reduction. The target was at least 20%. Each function improved. The baseline always expands the last input as `(~w AND low) OR (w AND high)`. It pays four gates plus the minimum three-input tree sizes for both cofactors. A compiler allowed to simplify the expansion or select a different split could be stronger.

[Enumeration](catalog.metl) starts with zero, all ones and the four input words. Bit position `x + 2*y + 4*z + 8*w` in a 16-bit signature holds the output for one assignment. Increasing gate counts cover all 65,536 signatures after 61,993,475 constructor evaluations. The largest minimum tree has nine gates. The score is 16 times the gate count plus the binary gate count, so a smaller tree always wins at these depths.

The separate [checker](check.metl) verifies every expression witness. It checks that no complement or pair of children can produce a result cheaper than its stored score. Sorted child costs allow it to skip pairs whose lower bound already reaches the largest stored score. Induction on expression structure gives a lower bound for every tree. The witnesses attain it. This proof concerns expression trees with those leaves and operations. Shared subexpressions, machine instruction counts and execution time are outside that claim.

For each binary node at least one child has at most four gates. Its signature fits in a 12-bit index into a dictionary of 3,876 entries. The other signature takes 16 bits and the opcode takes two. The checker round-trips all recipes before writing the 270,848-byte packed file, down from 526,336 bytes including the test panel.

The [driver](../compiler.metl) constructs independent disjunctions of minterms and uses Metal's exact word proof with `--spec --order --no-solver` on each target. The proof checks source semantics across 64-bit inputs. The 768 proof and build subprocesses took a summed 527 ms in the saved run. Separately, three execution cases per target cover all truth rows, signed boundaries and repeated bits. All 2,304 executions passed on native x86-64, QEMU AArch64 and WABT. Metal checks array accesses and arithmetic. The proof relies on the checker, compiler and runtime. Execution tests sample the emitted code. No whole-system memory safety or machine-code equivalence theorem is claimed.

## Run and resume the learner

```sh
build/rsi-four-run 60 2601216 1024 >build/start.txt
build/rsi-four-run 60 0 256 <build/start.txt >build/more.txt
build/rsi-four-fit status <build/more.txt
build/rsi-four-run 180 2601216 322078 stable >build/stable.txt
build/rsi-four-neighbors verify <build/stable.txt
build/rsi-four-fit distill <build/stable.txt
```

Arguments are seconds, seed, optional additional edits and optional mode. The maximum is 1,800 seconds per invocation and ten million total edits. Zero seed restores the last complete state from a log on stdin. Use a new file for output. The timer covers the edit loop, including snapshot writes and any stability checks, after initialization. Each invocation writes a header and a complete starting state. Subsequent records carry cumulative elapsed milliseconds, attempts, accepted edits, promotions, both losses, fallback, random state, five trial and gain pairs, 16 parent tokens and 16 selected tokens. The reader recomputes both final scores on the raw data. A checkpoint is a reproducibility aid for local experiments, without authentication.

The default groups identical training inputs and caches edit costs after 512 consecutive rejections. Mode `grouped` keeps direct grouped scoring without the cache. Mode `raw` scores every row individually. Mode `stable` stops when every eligible single edit fails to strictly improve training. Mode `uniform` chooses edit types uniformly after trying each type once. Supply the same mode when resuming to continue the same strategy. Use `status` for development and `score` to evaluate frozen choices. The saved test panel is now public.

### Data and feedback

The split walks `(40503*i + 9823) mod 65536`, skipping functions with unused inputs and previously assigned input permutations. The first 256 representatives form the test panel. Their entire permutation orbits are excluded from training and validation. The next 256 orbits give 5,157 validation rows. The remaining 54,295 essential signatures train the policy. The book checker reconstructs the panel independently. The exact solver covers the entire finite domain by design. Only the policy is evaluated for generalization.

The [policy](policy.metl) chooses one of six permutations of the binary operators after trying complement. A token encodes `256*(order+1) + 8*threshold + feature`. Zero is an empty slot. The first satisfied threshold on one of eight counts selects the action. The fallback is the best fixed order on training, NOT, XOR, OR, AND. Training uses recorded first-hit positions including all smaller layers. A cheaper hit here means fewer constructor comparisons until a minimum-gate tree is found.

The [optimizer](run.metl) edits a token, deletes it, swaps two slots, changes an order or changes a threshold. It tracks cumulative training gain per edit type, exploring one quarter of the time after initialization. A strictly lower training cost changes the parent. A strictly lower validation cost also updates the saved model. This separation matters. The final parent used 3,858,249,734 validation comparisons, worse than the saved model's 3,857,836,688.

### Progress and costs

On 2026-12-16 the [30-minute run](evidence/live.txt) finished 258,211 proposals with 41 training improvements and 11 validation promotions. The [final model and scores](evidence/final.kn) match the longer continuation below. The service consumed 270.328 CPU seconds over 1,802.124 wall seconds including setup, with a reported 7.9 MiB memory peak. A [grouped replay](evidence/grouped.txt) from the original seed reproduced all 49 non-time fields of the last checkpoint, including both rule sets, all edit counters and the random state. It used 8.570 seconds of loop time on CPU 22 without the service quota. Use the matched trials below to compare timings.

The primary experiment ran at niceness 19 on logical CPU 30 with 15% of one CPU, a 64 MiB cap and a 30-minute training limit. It used the original ungrouped Metal executable. To repeat its algorithm with the current build, run `build/rsi-four-run 1800 2601216 10000000 raw` and save stdout. The first checkpoint showing the best validation result came after 61 seconds and 7,549 edits. It improved the fixed score of 3,956,952,766 by 2.50%. Validation stopped improving well before training did.

At [72,078 attempts](evidence/start.txt) a separate process resumed that exact state with grouped rows, then ran [250,000 additional attempts](evidence/extension.txt). Its elapsed column includes the original 541,085 ms plus 91,093 ms of grouped training under a 10% CPU quota. These attempts overlap the primary experiment. They cannot be added to its total. Of 322,078 proposals, 41 improved training and 11 improved validation. Deletion contributed zero gain in 16,210 attempts.

Grouping sums the six losses for each identical eight-byte feature vector, separately per partition. A hash collision always triggers a full key comparison. This leaves 2,004 training and 233 validation groups. In [six paired trials](evidence/training.kn) of 1,024 edits on a busy logical CPU 28, median loop time fell from 15,299 ms to 505 ms. Every pair matched in all 49 non-time checkpoint fields. Host contention was high. These are training-loop wall times, excluding setup, on a shared Intel Core i9-14900HX.

The [stopping run](evidence/stable.txt) reached a fixed point after 115,711 edits. The [histogram scan](sweep.metl) evaluates all 16 deletions, 24,576 replacements and 120 swaps, including no-ops. Changing a threshold or order is a subset of replacement. A [direct enumeration](evidence/direct.kn) agreed that zero moves improve training. The [longer run](evidence/terminal.kn) ended with the same parent and selected model. From the earlier 50,919-edit checkpoint, [two best substitutions](evidence/polish.kn) reached the same parent in three sweeps. Neither substitution improved validation. A different initialization, multiple simultaneous edits or allowing neutral moves could reach different solutions.

For this seed the stopping rule would have skipped 142,500 of the primary run's proposals, or 55.2%. It costs an extra scan on startup and after each accepted edit. The primary run continued to its time limit to check that the apparent plateau held.

### Frozen model

The [held-out scores](evidence/score.kn) use the original seed 2601216. The greedy control fits one rule at a time to rows still reaching the fallback and retains the best validation prefix.

| Search order | Validation probes | Reserved probes | Wins | Ties | Losses |
| --- | ---: | ---: | ---: | ---: | ---: |
| Best fixed on training | 3,956,952,766 | 191,706,327 | 0 | 256 | 0 |
| Evolved | 3,857,836,688 | 190,490,884 | 23 | 224 | 9 |
| Greedy | 3,936,391,150 | 191,042,816 | 12 | 244 | 0 |

[Distillation](distill.metl) preserves the evolved action for **all 65,536 signatures**, including inessential inputs. Dynamic programming over 4,096 subsets searches every deletion and reordering of the 12 active rules. It minimizes rule count, then comparisons. The [compact policy](evidence/distilled.kn) needs five rules and 197,503 threshold tests against 371,501. The first list element is the fallback. AArch64 under QEMU reproduced the exact same output as x86-64.

The [independent replay](replay.metl) rebuilds search layers from the six leaves for each query, alternating method order. Both searches matched the [expected probe counts](evidence/expected.kn) and certified gate count for every query. The learned order saved 1,215,443 probes, or 0.63%. It was faster in seven of eight paired rounds across the [first build](evidence/replay.kn) and [forced rebuild](evidence/repeat.kn) on logical CPU 22. One round regressed. Timing includes feature extraction and search, excludes proof and code generation, and uses the same functions repeatedly. The small timing differences do not establish a reliable end-to-end speedup. Exact synthesis accounts for the gate savings. The learned ordering affects search work.

## Does learning which edit to try help?

Run `make rsi-four-controls` for the matched study. It creates a new directory under `build`, checks each saved state and prints the validation totals. The [16 paired seeds](evidence/trials.kn) run from 2601217 through 2601232. Each pair shares the initialization and edit budget. The random streams diverge after the edit selector starts choosing different actions. The original frozen model and its test split were left alone.

| Method ID | Budget per seed | Validation probes summed over seeds | Wins / ties / losses against learned selection |
| ---: | --- | ---: | ---: |
| 0 | 32,768 uniform proposals | 62,109,880,779 | 5 / 3 / 8 |
| 1 | 32,768 proposals with learned selection | 61,977,366,103 | 0 / 16 / 0 |
| 2 | 1,024 proposals with learned selection | 62,738,550,775 | 0 / 2 / 14 |
| 3 | Method 2 plus exhaustive single edits to convergence | 62,141,374,281 | 4 / 0 / 12 |

The learned selector saved 0.21% against uniform mutation in aggregate. Five paired regressions make this weak evidence for choosing it over random search. The short hybrid improved all 16 short runs. It still lost to longer training on 12 seeds. Its 148 sweeps jointly priced 3,657,376 alternatives through histograms and direct swap tests. These have different costs from individual random proposals. All comparisons here use validation data. No seed was promoted using these results.

The paired jobs alternated method order by seed and used 41.381 CPU seconds in 345.185 wall seconds with a 12% CPU quota on logical CPU 22. The separate short runs and sweeps used 9.671 CPU seconds in 97.297 wall seconds with a 10% quota on logical CPU 24. Both ran at niceness 19 with a 64 MiB cap. These times exclude the subsequent log checks and summary. The [Metal summary](controls.metl) can also reproduce the [saved totals](evidence/summary.kn) directly.

```sh
d=synthesis/rsi/four
cat "$d/evidence/trials.kn" "$d/controls.metl" >build/check-controls.metl
./metal build build/check-controls.metl --io -o build/check-controls
build/check-controls | cmp - "$d/evidence/summary.kn"
```
