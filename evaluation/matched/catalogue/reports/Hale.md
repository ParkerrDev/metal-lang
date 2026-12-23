# Hale port

## Toolchain

- Hale 0.56.0, prebuilt release `hale-v0.56.0-x86_64-unknown-linux-gnu`
  (LLVM 18 linked in), from https://github.com/hale-lang/hale/releases/tag/v0.56.0
  (published 2026-12-22, sha256 of the tarball matches the release's `.sha256` asset).
  Edition 11 moved from 0.50.0 to it; the emitter did not change.
- Tag `v0.56.0` is the annotated tag object `e1a37d0c1e4068151caca8ec8dbf3905ed7b67c1`,
  which points at commit `e1a9392a4099d6652fb88e9c95b64979f9850f81` (checked with
  `git ls-remote`). The module's REVISION is the commit.
- TOOL `tools/Hale/hale`, sha256 `4ad5093a325f290bf4d7852778322b9665d4c34dbc2b26681b3bfadb65ba0506`.
  The 0.50.0 folder is kept as `tools/Hale.prev-e10`.
- License Apache-2.0.

## Module

`evaluation/matched/catalogue/hale.py` (NAME Hale, KEY hale, ARTIFACT suite, RUN_ENV empty).

- Build: `hale build suite.hl` in the build folder, about 1.5 s (the first
  build after an install takes longer while it extracts the runtime objects). This is the
  documented default: LLVM O3 and `--target-cpu native` ("best speed, for a
  binary that runs where it is built"); `--dev` would be O1. No other flags.
  The build works offline and with an empty HOME (checked under `unshare -rn`;
  it extracts its runtime objects to `~/.cache/hale/runtime`).
- Launch: `<build>/hale/suite k inputs...`. The binary links system libssl,
  libcrypto, libz, libzstd and brotli dynamically (Hale's runtime does this for
  every program).

## Check results

- `check hale` (0.50.0): 0 failing launches, 15360 answers checked, slowest launch 0.00 s.
- `check hale --extra` (0.56.0): 0 failing launches, 18580 answers checked, slowest launch 0.01 s (max_degree).
- `hale fmt --check suite.hl`: no changes. `hale verify suite.hl`: 0 findings.

## How the tree maps, and departures from the shared conventions

- Statements map one to one: `while`, `if` / `else if` / `else`, early `return`,
  `let` at the first assignment in tree order (`let mut` when the name is
  assigned more than once), as the C kernels declare. Scratch table:
  `let mut vtable = [0; 257];` (fixed `[Int; 257]`, bounds-checked).
- Int is 64-bit signed and wraps on overflow (docs/src/basics/math.md); `/`
  truncates, `%` is the C remainder. `and`/`or` become `&&`/`||`, which
  short-circuit.
- Byte reads: Hale refuses `s[i]` on a String. The documented O(1) route
  (docs/src/basics/strings.md, "Walking Large Strings with ByteView") is
  `let view = std::str::bytes_view(vs);` once at the top of each string kernel
  that indexes `s`, then `std::str::byte_at(view, i)`. Note for reviewers:
  `bytes_view` does one strlen and one copy of the text per call (O(n), once),
  and `byte_at` is bounds-checked (returns -1 out of range). The unchecked
  `std::str::byte_at_unchecked` exists but the docs call it the sharp tool; the
  safe default was used.
- `len(s)` is inlined as `len(vs)` at each use: since GH #1947 (CHANGELOG) a
  String parameter or local is measured once per value, so it is O(1) after the
  first read. No `vlength` binding.
- Augmented assignments are written out as `x = x op y`, as all shared emitters
  do, although Hale also has `+=` and friends.
- Parentheses follow Hale's precedence table (spec/precedence.md): only where
  dropping them would regroup the tree (right operands of the same level,
  comparison operands, nested boolean groups). `hale fmt` keeps whatever
  parentheses it is given, so this is the style of the official examples.
- Layout: `hale fmt` (4-space indent, token-level, wraps lines over 100
  columns). The formatter does not touch spacing of the emitted text, but it
  does wrap about a dozen long conditions and sums. The module ports the
  wrapping rules of `crates/hale-syntax/src/fmt.rs` (wrap_line,
  break_segment, greedy_breaks) that these lines reach, so the emitted text is
  exactly `hale fmt` output. Verified: the suite is byte-identical to
  `hale fmt --stdin` of itself, and so is a stress variant with much longer
  names (many more wrapped lines, 0 differences).
- Driver: `std::str::parse_int(std::env::arg(1)) or 0` for k, a `while` over
  `std::env::args_count()`, and `println(match k { 0 -> q0(...), ..., _ -> 0 })`
  per input. Numeric inputs use `std::str::parse_int(a) or 0` (Hale requires
  every fallible call to be disposed with `or`).

## Compiler bugs

None found.

## For a reviewer to double-check

- The host-tuned default build (`--target-cpu native`): fine for collection on
  this host, but the binary is not portable.
- Whether the per-call ByteView copy is the fairest byte access; it is the one
  the docs recommend.
