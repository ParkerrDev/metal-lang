# A Metal optimizer that compiles part of its own trainer

See the [latest training, policy compilation and measurement results](edition/README.md).

For four arguments, use [the four-input compiler and checkpointed learner](four/README.md). The original three-input workflow follows here.

Run from the checkout root on x86-64 Linux. Install GNU Make, binutils, Clang, QEMU's static AArch64 runner and WABT with single-export execution. Use the repository's solver setup once if Z3 is missing.

```sh
make solver
make rsi
build/metal-rsi compile examples/mask.kn examples/specs/mask.kn build/my-mask
build/my-mask/program.x86_64 5 10 3
qemu-aarch64-static build/my-mask/program.aarch64 5 10 3
wasm-interp build/my-mask/program.wasm --run-export=main -a i64:5 -a i64:10 -a i64:3
make rsi-test
make rsi-bench
```

All three results are 9. Use a fresh output directory. Only consume a run with a successful exit and a `complete` marker. On failure the directory may contain diagnostic artifacts. The driver never edits your source or replaces the installed compiler.

Give the driver a pure three-argument Metal function and its own exact spec. The supported outputs combine corresponding bits using AND, OR, XOR and NOT. Each of the three arguments must affect the function. The driver proves and builds the original, probes eight bit lanes at once, retrieves a minimum expression, then proves and builds it against the same spec. Each target gets the candidate if it is no larger, otherwise the original. The `selection` table records the choice. Other functions or unsupported proofs can fail closed. This is an opt-in compiler for this fragment of Metal.

The [trainer](model.metl), [search](search.metl), [model compiler](learn.metl), [feedback loop](study.metl), [compiler driver](compiler.metl), [timing summary](summary.metl) and [independent checker](../../tests/rsi.metl) are Metal. Make joins the sources and runs the tools. The existing assembly compiler builds the tasks, Z3 checks their pure decision laws, and QEMU and WABT replay foreign targets. No Python model, training framework, inference service or GPU participates. The solver installation target uses uv.

## What improved

The goal was at least 20% fewer candidate comparisons on held-out functions with every minimum solution retained. We used all 256 three-input truth tables. Metal rejects unused arguments, leaving 218 functions for the three-input executable audit. The other 38 still have checked minimum trees. Hold out entire orbits under input permutations. The least signature in an orbit determines its group by `(73 * least % 257) % 5`. Group 0 is test, group 1 is validation and the rest are training. There are 119 training, 62 validation and 37 test functions. This partition prevents variable renaming across sets. Complements and other related functions can cross sets.

| Order and index | Comparisons on 37 test functions | Fewer than fixed |
| --- | ---: | ---: |
| Best fixed order on training | 49,676 | 0% |
| Two-step masked diffusion | 48,461 | 2.4% |
| Boolean network | 47,768 | 3.8% |
| Fixed order with the learned index | 10,557 | 78.7% |
| Network with the learned index | 10,140 | 79.6% |

The learned index accounts for most of the gain. The network saved 417 comparisons on top of that same index, improving nine cases and tying 28. The diffusion control was added after the first test report and had no vote in model selection. These are searches through a precomputed catalog. All lower layers count. There is no claim of a 79.6% wall-time gain or of a new general compiler benchmark record.

**Use direct lookup for this closed domain.** The search already constructs a witness for every signature. Once it has chosen among minimum trees, save the decisions. The resulting compiler needs 512 bytes of recipes and 64 bytes of dictionary data. Its deployment path expands those tokens directly. Running inference on every subsequent build would waste time. The index and model experiments measure how to find a derivation when scanning the catalog, separately from serving the finished table. There is no evidence the learning expense pays for itself against simply retaining the first exhaustive witnesses.

## How the system learns

1. The search builds trees by increasing operation count, with one representative per exact truth signature per completed layer. The five free leaves are zero, all ones and three input words. It tries 12,265 constructors through layer five. It sorts completed layers by signature and records each first hit so training can price different orders without rescanning. Live replay checks the winning prices and the actual indexed hits.
2. A neuron is an eight-bit truth table on a cube vertex's output, a neighboring output and the majority of the three input bits. Sum its responses over 24 directed edges. Eight neurons vote on the AND, OR and XOR order with signed weights. Try complement first. The fixed control searches all 24 permutations including complement and picks NOT, XOR, OR, AND on training.
3. Each of seven methods receives 384 training evaluations for each of seeds 17, 43 and 97. The [history](evidence/learned.kn) saves the start and three checkpoints. One local reconstruction costs eight evaluations. A nonzero activation plus three weights costs four bytes in the compact encoding. The search prefers fewer probes and breaks ties by this payload size. Validation chooses among frozen checkpoints, including their parents.
4. The second model is an online bandit. It estimates reward per edit from accepted reductions in training cost plus one for an accepted edit. It tries each edit and then reserves one in four draws for exploration. It can delete a neuron, change a weight, flip a truth bit, copy a whole neuron, replace a rule or reconstruct a corrupted rule. The learner cannot change the specification, proof flags, data split or acceptance rules.
5. Exhaust all 28 pairs of truth bits for a four-way stable index. The winning pair is bits 0 and 3. A mismatch on either one rules out equivalence. Refit the proposal model against the new indexed costs, then refit the index against that proposal. The bandit retains rewards across three rounds. Failed validation restores both the ranker and the index.
6. Compile the winning layer by distributing the neuron weights over their active truth rows. Subtract the XOR score from every logit. Each remaining coefficient is biased by 128. Two 16-bit lanes suffice because each accumulator is at most 24 × 255. Check both score differences and the final order on all 256 functions. Use the packed ranker to choose recipes. Break minimum-gate ties by minimizing binary operators, which cost more native bytes here.
7. The first compiler rewrites the [majority feature](feature.metl) in its own trainer. Check the original and replacement separately against the [fixed law](feature.laws.metl) using Metal's local word prover. Rebuild the trainer, train again and demand byte-identical training records and compiler executables. The generated feature reduced five operations to four. The trainer shrank from 38,368 to 38,352 bytes. The AArch64 trainer reproduced the same record under QEMU. The experiment changes one real feature and the recipe book. It does not autonomously rewrite the verifier, runtime, parser or arbitrary compiler passes.

### Which edits helped

| History ID | Method | Accepted / attempted edits over three seeds |
| ---: | --- | ---: |
| 1 | Deletion | 16 / 1,152 |
| 2 | Weight mutation | 20 / 1,152 |
| 3 | Random edits from fixed parents | 10 / 529 |
| 4 | Local weight, deletion and truth-bit edits | 26 / 1,152 |
| 5 | Evolution with whole-neuron crossover | 29 / 529 |
| 6 | Corruption and exhaustive one-bit repair | 24 / 144 |
| 7 | Learned edit selection | 33 / 802 |

Method 6, seed 97, epoch 1 won on validation with 70,871 probes against 72,630 for the training-selected fixed order. This local repair method is distinct from the masked diffusion control. The latter erases the suffix and then the first operator, learns empirical reverse conditionals from all tied minimum-probe training orders grouped by density and edge boundary, and decodes the modes. It receives no test labels.

All three recursive challengers reduced indexed training cost from 20,335 to 20,165. Their validation costs were 17,544, 17,544 and 17,182 against 17,182. The last tied at the same size. **No later challenger earned promotion.** The 384 additional evaluations and repeated index fits were real costs. The 898,320,713 training probes in the audit are simulated from first-hit records, including controls and repeat scores. Index fitting actually examined 2,640,238 stream entries. The study does not establish that deeper recursion will keep improving the model.

The local draft-model experiments motivated matched random controls, whole-neuron transfer, pruning, fixed validation and exact distillation. Their projection error and token acceptance are different objectives. No local language model weights or private training records enter this experiment. The [earlier recursive integer study](../../evaluation/recursive/README.md) reported regressions after further training. This study uses a different domain and keeps its rejection rule.

## Timing and deployment

Measured on 2026-12-16, Intel Core i9-14900HX, Linux x86-64, logical CPU 10 at niceness 15 on a shared machine. Base revision `431dbba6`, default native compiler and optimized Metal tasks. QEMU 11.1.4 and WABT 1.0.42. Each search observation averages 128 passes over 37 functions, with 12 rotating-order observations per variant. Inference observations average 65,536 calls, 24 pairs per run in alternating order. The table reports median nanoseconds per query. Repeats are not independent programs.

| ID | Timed operation | First | Repeat |
| ---: | --- | ---: | ---: |
| 0 | Fixed scan | 1,330.53 | 1,403.70 |
| 1 | Neural scan | 1,305.99 | 1,351.83 |
| 2 | Packed neural scan with index | 386.74 | 431.65 |
| 3 | Read one preselected recipe | 8.66 | 10.39 |
| 4 | Original neural scan with index | 397.29 | 447.44 |
| 5 | Fixed scan with index | 414.43 | 439.08 |
| 6 | Original ranker alone | 38.74 | 43.86 |
| 7 | Packed ranker alone | 15.65 | 17.74 |

The packed ranker won all 48 paired samples. Its serialized coefficients occupy 16 bytes against the original 32-byte gene encoding. The timed path expands the coefficients into eight machine words and reads a 2,048-byte activation cache. The original training cache uses 524,288 bytes. Those payloads exclude executable code and working memory. The lookup timing reads an unpacked cached token and includes traversal and checksum work. It excludes tree expansion, proof, linking and process startup.

The three measured phases took 0.97, 42.74 and 20.17 ms in the first run, then 0.65, 40.90 and 20.19 ms. They cover catalog construction and controls, model search, then feedback and specialization. They exclude bootstrap builds, diffusion comparison, final auditing and report output after specialization. The [target audit](evidence/targets.kn) records 169.48 ms summed across 654 proof-and-build subprocesses, excluding execution. Host contention, temperature and scheduling were uncontrolled. No hardware ARM speed, energy or general runtime claims follow.

A [forced rebuild](evidence/rebuild.kn) reproduced the same decisions. Its neural scan alone was slower than fixed order (1,204 versus 1,145 ns). The packed indexed scan still won all 12 pairs against fixed order at a median of 345 ns. Packed inference won another 24 pairs at 14.77 versus 35.88 ns. The small reduction in probes from neural ordering alone is insufficient to predict a latency win.

[First raw timings](evidence/benchmark.kn) · [Repeat](evidence/repeat.kn) · [Search, weights and certificates](evidence/learned.kn)

Recompute sample counts, paired wins, minimum, median and maximum in picoseconds. Replace `benchmark` with `repeat` for the second run.

```sh
d=synthesis/rsi
cat "$d/evidence/learned.kn" "$d/evidence/benchmark.kn" "$d/summary.metl" >build/report.metl
./metal build build/report.metl --io -o build/report
build/report
```

## Proof boundary

The independent [certificate checker](../../tests/rsi.metl) decodes every packed tree. It checks leaf costs and checks that each node realizes its claimed truth signature and cost. It also checks every complement and all 65,536 ordered pairs for all three binary operators. If no constructor gives a lower cost, induction on tree structure bounds every legal tree from below. The witnesses attain those bounds. The scalar cost is 16 times the number of gates plus the binary count. Every witness has at most five gates, so one fewer gate always wins. There is no minimum claim for DAGs, raw instructions or arbitrary algorithms.

The [driver](compiler.metl) independently generates a disjunction of minterms for every three-input function. Each build uses an exact specification with `--order --no-solver`. The proof covers every signed 64-bit input triple for this bitwise fragment. Three triples per target exercise all truth rows, integer boundaries and repeated full-width patterns, totaling 1,962 executions. The test also checks code sizes. At equal gate count, 45 trees lost one binary operation, saving 12 x86-64 bytes and 24 AArch64 bytes each with unchanged Wasm size. The mask example shrank from 590 to 587 bytes on x86-64 and from 676 to 672 bytes on AArch64. Wasm stayed at 49 bytes.

The [alias mutant](../../tests/rsi-wrong.metl) matches the eight probe lanes but changes bit eight. The proof path refuses it. Z3 separately supplies an E34 counterexample. A truncated recipe book traps on a checked read before emitting a feature. A mismatched spec and a reused destination fail. The original local word law also hit an inconclusive solver result when embedded in the effectful trainer. Checking the exact feature source as a standalone pure unit enables the local word prover before linking that same source into the trainer.

Metal checks task array bounds, integer arithmetic and file and process capabilities. The task bodies, compiler implementation, solver and emitted machine instructions remain trusted or empirically tested. Use stable local inputs and trusted tools. There is no formal whole-system memory-safety or termination proof. The fixed finite test panel is now public development evidence. Use a fresh family for any subsequent generalization claim.
