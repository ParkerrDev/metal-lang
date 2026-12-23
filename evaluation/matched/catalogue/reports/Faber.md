# Faber port

Edition 12 runs this port unchanged on 1.42.0 (revision `99042d2082163fd075693d37988b6843fa24ebf2`, tool
sha256 `f54fbc4b5e02f7ed4ae10adc33a8810cbe3604fd4dfcd751c44d5c676372454c`), the official release
build checked against its published digest. The notes below describe 1.41.0, which edition 11 used.

Module: `evaluation/matched/catalogue/faber.py` (slug `faber`, KEY `faber`).

## Toolchain

- Faber 1.41.0, official prebuilt `faber-v1.41.0-x86_64-unknown-linux-gnu` from
  github.com/faberlang/releases (SHA-256 verified against its `.sha256` file).
  Edition 6 used 1.38.0.
- Source: https://github.com/faberlang/faber, tag `faber/v1.41.0`, commit
  `d3782bfd21ee710b0ee4932a9daba01652012ce6`.
- TOOL `bin/faber`, DIGEST `dec413e67480218fee4f4bd9fec4cf9c7de2c902b7dedd3e0a3aae9e1c5ccf28`.
- 1.40.0 retired the `int` type spelling (E1980, commit 6b0c0f83): the same
  integer type is now spelled `signed`, so the emitter writes `signed` wherever
  it wrote `int`. Nothing else changed.
- License: MIT OR Apache-2.0.

## Build and launch

- Build (in the build folder): `faber build --release suite.fab -o .`
  Cranelift AOT, the default `clif` target, linked by `cc`. Builds offline
  (checked under `unshare -rn`) in about 1 to 2 s. Output `suite` (about 17 MB,
  dynamic only on libc, libm, libgcc_s).
- Launch: `suite <k> <inputs...>`, RUN_ENV empty.
- Why this route: `faber build` is the documented native executable route.
  `--release` is the documented release profile flag; for the clif target
  Cranelift always runs at `opt_level=speed` (radix-mir-clif), so it changes
  nothing measurable but is passed as the release mode. `faber run` is the
  in-memory JIT and writes `engine: clif-jit` on stderr, so it is not usable
  under the empty-stderr rule anyway.

## Check results

- `check faber`: 0 failing launches, 15360 answers checked, slowest launch
  0.59 s (edit). A first run reported 1.63 s (partition), which did not
  reproduce (cold start of the freshly linked 17 MB binary).
- `check faber --extra`: 0 failing launches, 18580 answers checked, slowest
  launch 0.49 s (edit).
- The generated `suite.fab` passes `faber check` with no errors or warnings,
  and `faber format suite.fab` reports it already formatted (default
  `preserve` style).

## Departures from the shared conventions

1. Byte reads. Faber strings are Unicode scalar sequences; `s[i]` walks UTF-8
   from the start each time (warning W0039, O(i)) and `s.length()` counts
   scalars. The compiler's own help points to a byte form for O(1) indexing.
   Each string kernel takes `string vs` and starts with
   `let list<b8> bytes ← vs ↦ list<b8>` (the documented UTF-8 encode into a
   byte buffer, once per call, as Hale's ByteView), then reads
   `bytes[i] ↦ int` and `bytes.length()` (O(1), inlined; no `vlength`).
   `bytes` is an emitter temporary.
2. Conversion grouping. A `↦` conversion ends an expression for arithmetic
   (parse error E0388 otherwise), so byte reads under `+ - * / %` or unary
   minus are wrapped `(bytes[i] ↦ int)`; under comparisons they are left bare,
   which is what the formatter produces.
3. Compound assignment. Faber has none. `x += 1` / `x -= 1` on a name become the
   postfix unit-step statements `x ↑` / `x ↓` that the `←` reference
   recommends; every other update is written out as `x ← x op y`. No table
   element is ever augmented in the trees.
4. Tables. `[0] * 257` becomes `mut list<int> vtable ← empty` plus
   `for exclusive 257 { vtable.append(0) }`. Faber has no list fill
   constructor (fill exists only for tensors).
5. Declarations. `let int` for names stored once, `mut int` otherwise, at the
   first store, block-scoped exactly like the C kernels.
6. `while` is `for ∞ while cond`; `else if` chains are `elif`; braces and
   `}` / `else {` on separate lines follow the formatter.
7. Parentheses follow Faber's grammar chain (or < and < equality < comparison
   < additive < multiplicative < unary < conversion/postfix), plus the two
   clarifications `faber format` inserts: `and` under `or`, and a
   multiplicative operand mixed with `%` (`(a * b) % c`, `(a % b) * c`).
8. Driver: `main args args`, `args[0]` is k (Faber drops the program name),
   `switch k` with 96 `case` arms, numbers parsed by `a ↦ signed ⊥ 0` (the
   language's conversion with its documented fallback), output with
   `console.print("§"(r))`.

## Semantics notes

- `signed` (formerly `int`) is signed 64-bit. Integer expressions are computed exactly and the
  default trapping policy checks once at each store (and at return). This is
  the default; no policy was changed. Because intermediates are exact, an
  intermediate that would overflow in C cannot trap mid-expression in Faber;
  the trees keep all values in range, so this does not change any answer.
- Integer `/` floors and `%` takes the divisor's sign (C truncates). All
  fixtures, including the extra audit inputs, agree.

## Compiler bugs found

None.

## For a reviewer

- Confirm the per-call `string ↦ list<b8>` encode is an acceptable reading of
  "byte of the input string" (it mirrors Hale's per-call ByteView; the
  alternative, `s[i]` on `string`, is O(i) per read by the compiler's own
  warning).
- Confirm `x ↑` for `x += 1` is acceptable token-wise (it is the documented
  idiom and the formatter keeps it).
