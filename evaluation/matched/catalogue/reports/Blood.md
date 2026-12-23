# Blood port

Edition 12 runs this port unchanged on 0.0.20 (revision `aca318dd3399d2e5fd63f1c4ac201eb34419c615`, tool
sha256 `f54cf4814a6193ece63b8525ee6fb782a3195273b76768053d1bf0027186eed7`), the official release
build checked against its published digest. The notes below describe 0.0.19, which edition 11 used.

Module: `evaluation/matched/catalogue/blood.py` (slug `blood`, KEY `blood`).

Blood is Anomaly's systems language: native code through LLVM, ownership
checked at compile time, no garbage collector. Edition 11 adds it as a
compiled entry and retires `Blood (bawk)`, which ran the suite's AWK file
through bawk, an AWK interpreter written in Blood. The bawk rows measured an
interpreter. This entry compiles the kernels as Blood.

## Toolchain

- Source: the v0.0.19 release of https://github.com/anomalyco/blood
  (https://github.com/anomalyco/blood/releases/tag/v0.0.19, published
  2026-12-22), tag commit `2d107f137191b2c89b36998034017627a48fbf34`. VERSION
  is `0.0.19`, the newest release on 2026-12-22. `blood --version` prints
  `blood 0.0.19 (#5e13f0cd, store vintage #c0ae8ad1)`. Those two hashes are
  compiler and standard-library identities, not git commits.
- License: MIT.
- Tool: `tools/Blood/blood`, sha256
  `64eca06fd298496edcc7b99600f6f7dbee20939b64cfa46b2c255155e76c573d`, from
  the official `blood-0.0.19-linux-x86_64.tar.gz` (sha256
  `1ed9c1a22f26a5de04901a0cd2ac4e5dc86fc74dc1151231d30cc01f88a1b9c8`, which
  matches the release's `SHA256SUMS.txt`), unpacked as shipped. The compiler
  uses the prebuilt standard library in `std-store` next to it.
- C toolchain: Blood calls the host `clang` (Clang 23.1.7 here) to generate
  and link code. Its README asks for Clang 16 or newer. With no `clang` on
  PATH the build stops with `could not start clang`.

## Route (rule 7)

`blood build` makes a release build unless `--dev` is passed
(`docs/compiler-workflow.md`: "`--dev`, `--release`: No optimization, for a
quick try; or the default, a release build"). The port passes `--release`
to make that explicit, and adds no `--opt`, `--lto` or `--pgo` flags.
Release builds keep Blood's overflow checks: `+ - *` on an `i64` trap
(`blood trap: integer_overflow`, exit 101). Bounds checks also stay on.
Programs target x86-64-v3 (AVX2), Blood's default. `BLOOD_CPU` is not set.

## Build and launch

- Files: `package.blood` (`name: "suite"`, `src: "."`,
  `entry: "suite.main"`, the layout of Blood's own `apps/`) and
  `suite.blood`.
- Build (in the build folder): `blood build --release -o suite`, with `HOME`
  set to `.blood/home` in the build folder. Blood keeps its object cache,
  plan key and toolchain state under `$HOME/.cache/blood` and
  `$HOME/.local/state/blood`, and its package store in `.blood/` beside the
  manifest. Setting `HOME` keeps all of that inside the build folder. A fresh
  build takes about 1.5 s.
- Launch: `suite <k> <inputs...>`. RUN_ENV is empty. The binary is a dynamic
  PIE of 168,832 bytes, linked only against libc.

## Check results

- `check blood --extra` (0.0.19): built in 1.5 s, 0 failing launches, 18580
  answers checked, slowest launch 0.00 s (josephus).
- `blood lint` on the generated package: `ok: 0 lint findings`.
- `suite 1 9223372036854775807` traps with `integer_overflow` at `vn + 1`,
  as the NOTE says.

## Departures from the shared conventions

- Integers: Blood has no default type for an unconstrained integer literal.
  It refuses one as `untyped_literal`. Every tree variable is therefore an
  `i64`, the signed 64-bit type the guide's examples use, and gets the type at
  its first binding: `let vx: i64 = vn`. `let` is mutable in Blood, so no
  name needs a separate keyword when it is stored again.
- Indexes: Blood has no `as` and indexes with a `u64`. An index is written
  `i.to_u64()` (`(i - 1).to_u64()` for a compound index, `0u64` for a
  constant), and a byte read from the argument is widened with `.to_i64()`.
  The conversion is checked, so a negative index traps like an out-of-range
  one. There are 192 `to_u64()` sites in the generated file.
- Strings: a string kernel takes `vs: [u8]`. The driver passes each argument
  `str` directly. `len(s)` is `vs.len().to_i64()` (O(1), inlined at each
  use) and `s[i]` is `vs[i.to_u64()].to_i64()`.
- The scratch table is `let vtable: [i64; 257] = [0; 257]`.
- The final `return` of each kernel is the function's tail value, Blood's
  style. Blood's operator levels match C's (equality binds looser than
  comparison: `compiler/syntax/parse/expr/grammar.blood`), so the port reuses
  Goose's parenthesizer unchanged. `&&` and `||` short-circuit. `/` and `%`
  truncate.
- Layout: Blood has no formatter yet. `blood fmt` answers "formatting is not
  implemented yet". The layout follows the guide and the repository's own
  code: four-space indents, no semicolons, `match` arms ending in commas as
  in `blood guide`.
- Driver: `pub fn main() -> u8` provides `std.sys.Host` and reads
  `std.os.args()` (without the program name). It parses numbers with
  `std.num.parse_i64` inside `run`, which matches on k and calls `q0` ..
  `q95`. The answers are appended to one `std.bytes.Bytes` buffer
  (`push_i64`, `push_byte('\n')`), the guide's idiom for hot output, and
  written once with `std.sys.Stdio.write_out`. The `catch` names the three
  failures it expects (`std.Malformed`, `std.Overflow`, `std.sys.IoError`)
  and exits 1. A catch-all arm would trip the `silent_catch` lint.
- No FFI: the program uses neither `std.os.Libc` nor an `ffi` block, and the
  manifest declares none.

## Logo

`docs/assets/blood.svg` from the repository at v0.0.19
(https://github.com/anomalyco/blood/blob/v0.0.19/docs/assets/blood.svg, the
wordmark at the top of the README). It is part of the MIT-licensed
repository, and the repository has no separate notice for its artwork. A
copy is kept as `blood-logo.svg` in the edition 11 working folder for the
site.

## For a reviewer

- Blood is pre-alpha (the README says so). 0.0.19 is pinned by tag, and its
  newer releases may change syntax.
- Network access is needed only to download the release.
