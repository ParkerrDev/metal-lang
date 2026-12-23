# LLMLang port

Edition 12 runs this port unchanged on 2.0.2 (revision `b31b493ba7f7a5fdbd19c15dbf110fed1d3ab8ff`, tool
sha256 `cd3738602d102386bae75ef4ed8e270dc154a6f58700fa688689fdc56f3368da`), the official release
build checked against its published digest. The notes below describe 2.0.0, which edition 11 used.

## Toolchain

- llmlang 2.0.0 (`llmlang --version`, LLVM 22.1.8 built in), the official
  release tarball `llmlang-linux-x86_64.tar.gz` of tag v2.0.0, commit
  `474ecaba20de85639da241d7b2b5b79e8a708dbb` (asset sha256
  `bda1e15115d6ccd508b0bfd1d6b458123fc0decbe0cc439b8741500dcd82f542`,
  checked against the release's digest). Edition 11 moved the entry from
  0.5.0 (`75222b0`, a source build) to this release; 1.0.0, 1.1.0, 1.1.1 and
  2.0.0 all came out on 2026-12-22.
- License: GPLv3 with the llmlang Runtime Exception. LICENSE does not say
  "only" or "or later", so the module records
  `GPL-3.0 WITH AdditionRef-llmlang-runtime-exception`.
- `TOOL = "llmlang"`, sha256 `ead3dc96ed7d594d31fc95a852bf4f4158500280075ec8a7b68bab87ea132678`.
- `tools/LLMLang/` is the tarball as unpacked: `llmlang`, `llm-clang`,
  `llm-mcp`, `runtime/` (the prebuilt `libllm_rt.a`, `libllm_components.a`
  and `native-libs`), `lib/` and `include/`. This is the setup guide's
  "release tarball, no Rust toolchain" route: llm-clang links the prebuilt
  archives with the host clang and never calls cargo.

## Build and launch

- Module: `evaluation/matched/catalogue/llmlang.py`, `INPUT = "stdin"`.
- Build, in the build folder:
  `PATH=<tools>:$PATH <tools>/llm-clang suite.llm -o suite`. This runs
  `llmlang` at its fixed `default<O3>` pipeline for its default CPU,
  x86-64-v3 since 1.0 (`--cpu native` is now opt-in), then links the
  runtime archive and the component archive. No extra flags.
- Launch: `suite`. Its stdin gets k and then the inputs, one per line.

## Check results

- `check llmlang --extra` on 2.0.0: 0 failing launches, 18580 answers,
  slowest launch 0.01 s (common). (On 1.1.1, with the `rem` helper: the
  same, slowest 0.02 s.)

## Departures from the shared conventions, and why

1. **Input on stdin.** llmlang has no argv: no argc/argv reaches `main`
   anywhere in the compiler or runtime. `( @0 stdin` (with `I io stdin`)
   reads one line and returns null at EOF, which is the documented Read
   operator, so stdin is used, not env. Since 1.0 `(` and `)` take an `I io`
   handle and refuse raw descriptors (E024).
2. **Loops.** There is no loop construct. Each `while` becomes a recursive
   function `qNwK` that takes the variables still live. Its exit branch
   carries the rest of the block, which is the spec's canonical loop
   (LLM_SPEC section 8, and how the probe's `adl` ends). So every helper
   returns the kernel's answer, and an early `return` is just that value.
   This avoids returning several values, which would need a shape instance
   allocated at every loop exit. Integer-only helpers compile to loops.
   Helpers that take the `bytes` input cannot be tail calls, because
   llmlang refcounts and drops a string argument after the call. They
   recurse instead, at most about 8.5k frames deep in this field. A test
   in work/LLMLang ran 100k frames of such a helper without trouble.
3. **No mutable locals.** A reassignment is a new `L` binding of the same `v`
   name.
   - An `if` without `return` that changes one live variable becomes
     `L vx ? test a b`.
   - One that changes none (only table writes) becomes `. ? test S... 0`.
   - Any other `if` (one with a `return`, or one that changes two or more
     live variables: root, totient, factors, water, lower_bound, makespan,
     debounce) carries the rest of the block into both branches, as the
     functional emitter does.
4. **Table.** `# Tab v:int` (1.0 requires a type on every shape field) and `L vtable N Tab 257`. Shape storage starts zeroed
   (CHANGELOG, "Shape storage starts zeroed"; `llm_alloc` zeroes), so there
   is no fill loop. Reads are `G $ vtable v i` and writes `S $ vtable v i x`.
   S writes in place, and helpers borrow the instance (`vtable:Tab`).
5. **and/or.** llmlang has only bitwise `&`, `|`, which its own tests use on
   0/1 flags. They evaluate both sides. Every BoolOp operand in the trees is
   a comparison or a BoolOp, so the results are 0/1. Applied mechanically:
   an operand after the first that contains a subscript, call, `//` or `%`
   becomes `? a b 0` (and) or `? a 1 b` (or). The others keep `&` and `|`.
6. **Missing comparisons.** There is no `!=`, `<=` or `>=`, and `>` is the
   move token, so greater-than is `gt` (and `lt` is used for symmetry).
   When an `if` or `while` tests a negated comparison, the emitter tests the
   opposite one and swaps the branches. As a value, the comparison becomes
   `? c 0 1`.
7. **Remainder.** 2.0 added `% a b`, a truncated remainder that traps on a
   zero divisor, and moved money to `💰`; the port uses `%`. (0.5 and 1.x
   had no remainder operator, and the port defined
   `: rem:int a:int b:int - $ a * / $ a $ b $ b`.) `/` is `sdiv`, so both
   match C. A `%` operand still counts as one that can fault (point 5).
8. **Strings.** The input is converted once in the driver with
   `@1 from_str` to `bytes`, because `at` only reads `bytes`. Byte i is
   `@2 at $ vs i`. `@1 len $ vs` is O(1) (a stored length), so it stays
   inline. Numbers and k are parsed with `I num int`.
9. **Typed signatures.** Every helper parameter is typed (`:int`, `:bytes`,
   `:Tab`), and since 1.0 every function also declares its result
   (`: q0:int vn:int`, `: main:int`): the spec makes both mandatory (E022).
10. **Layout.** There is no formatter. I followed the repository's tests:
    four-space bodies, `L` and `.` chains at one level, `?` branches four
    deeper. The 96-way dispatch in `run` is a flat `?` ladder rather than
    96 levels of nesting.
11. **Output.** `) @0 stdout sc str x "\n"` is one write per answer. That is the
    language's own way to print, with no extra buffering.

## Compiler behaviour worth knowing (no bugs found)

- **No implicit parallelism.** 0.5.0 forked a costly operand onto a worker
  thread by default (`--parallel 50`, which hit smoothing, q29). 1.0 removed
  that heuristic and the OpenCL prototype; concurrency is now only the
  explicit `par`/`fan` forms, which these kernels do not use.
- A branch-dependent move of a string (`> vs` on one branch only) is E009, so
  moving the input into each recursive step (which would make the calls
  tail calls) is impossible; borrowing with `$` is the only form that
  compiles.
- I found no compiler bugs. Every program passed on the first build.

## For a reviewer to double-check

- The `&`/`|` choice for and/or (point 5) and the branch swap for negated
  tests (point 6).
- The rest-of-block duplication into both branches for the seven tasks
  listed in point 3, which inflates their token counts a little.
