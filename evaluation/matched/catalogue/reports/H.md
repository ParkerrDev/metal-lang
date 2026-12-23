# H port

Module: `evaluation/matched/catalogue/hlang.py` (slug `hlang`, KEY `hlang`).

H (`.hln`) is a statically typed language by buntatoes that compiles ahead
of time through LLVM. Its blocks are written `def ... end`, it has nil
safety, and it offers four memory tiers: the default GC, `@[nogc]`
functions, a whole-program `--no-gc` mode and `--freestanding`. Edition 11
adds it at the author's request
(https://github.com/ParkerrDev/language-index/issues/5).

## Toolchain

- Source: the v0.5.2 release of https://github.com/hlangdev/h-lang
  (https://github.com/hlangdev/h-lang/releases/tag/v0.5.2, the newest release
  on 2026-12-22). Tag commit
  `fc1475074e590a6a2fd5da4fc08d8455703b57d3`. `hlc --version` prints
  `hlc 0.5.2`.
- License: Apache-2.0.
- Tool: `tools/H/bin/hlc`, sha256
  `004a2709b157ad45beda184736f5db92806cb1d06593930abb450ab0846cfa5f`, from
  the official `h-0.5.2-linux-x86_64.tar.gz` (sha256
  `0ef24da4605c4a290313b82823f7615423e35b57f6161d634aa998975963b8b7`, which
  matches the release's `SHA256SUMS.txt`), unpacked as shipped. The standard
  library and runtimes are in `share/h` (`H_HOME`). The curl-to-sh install
  script was not used.
- The compiler links with the host C compiler driver (`cc`/`gcc`).

## Route (rule 7)

The build is `hlc -O3 --no-gc`. The author recommends it in the issue, and
it is the mode this entry measures. H's default is `-O2` with the garbage
collector linked. `--no-gc` leaves the collector out and links the small
`libhl_runtime_nogc.a`. It also makes the compiler reject any function that
would allocate on a GC heap. H has other memory modes: the default GC and
hybrid `@[nogc]` functions inside a GC program. Neither is measured here,
and a later edition could add them as separate rows. No other flags are
passed. Bounds checks stay on, so an out-of-range table index aborts with
SIGABRT. Signed `I64` arithmetic wraps: `9223372036854775807 + 1` gives a
negative number with no trap.

## Build and launch

- Files: `suite.hln`, one file.
- Build (in the build folder): `hlc -O3 --no-gc suite.hln -o suite`.
  `H_HOME` is set to the toolchain's `share/h` and `HOME` to a folder inside
  the build folder. A fresh build takes about 0.6 s.
- Launch: `suite <k> <inputs...>`. RUN_ENV is empty. The binary is a dynamic
  PIE of 71,400 bytes, linked against libc, libm and libgcc_s.

## Check results

- `check hlang --extra` (0.5.2): built in 0.6 s, 0 failing launches, 18580
  answers checked, slowest launch 0.00 s (edit).
- `hlfmt` leaves the generated file unchanged.

## Departures from the shared conventions

- Integers: unannotated integer literals default to `I64` (SPEC.md, "Signed
  Integers"). A tree variable is a plain `vx = 0` at its first binding, and
  later stores are the same statement. H has no `let` or `var`.
- Strings: a string kernel takes `vs: String`. `len(s)` is `vs.len.to_i64`,
  an O(1) field read inlined at each use, and `s[i]` is `vs[vi].to_i64`. An
  `I64` index is accepted directly, with no conversion.
- The scratch table is `vtable = StaticArray[I64, 257].zero()`, a stack
  array, which is allowed under `--no-gc`.
- The final `return` of each kernel is the function's tail value, H's
  implicit return. H's binding levels match C's (`compiler/parser.hln`:
  equality is looser than comparison, which is looser than shift), so the
  port reuses Goose's parenthesizer unchanged. `and` and `or`, the spelling
  used in H's own examples, short-circuit. `/` and `%` truncate like C
  (LLVM `sdiv`/`srem`).
- Layout: the output of `hlfmt`, with two-space indents, no semicolons,
  `end` closing every block, `elsif`, and `match ... when ... else ... end`
  for dispatch.
- Driver: under `--no-gc` the compiler refuses `std/env.args`,
  `std/process.argc` and `argv` (they build GC strings). It also refuses
  string interpolation. The driver therefore declares `hl_argc` and
  `hl_argv` itself. These are entry points of H's own no-GC runtime, and the
  declarations are the ones `std/process.hln` uses. Each argument is viewed
  as a `String` (`{ ptr, len }`, the layout in SPEC.md) through a
  `@[repr(C)]` struct and `bitcast`, the idiom `std/arena_util` uses for its
  slices. Nothing is copied. Numbers are parsed with `std/str.parse_i64`
  (`?? 0`). Answers are formatted with `std/arena_util`'s `FixedBuf` into
  one 32-byte `StaticArray` and printed with `puts`. H's no-GC `puts` writes
  `len` bytes and a newline.
- No FFI in the kernels: they call nothing. The driver calls no foreign
  library, only the two runtime entry points of H that the compiler already
  links.

## Logo

`logo.png` from the repository at v0.5.2
(https://github.com/hlangdev/h-lang/blob/v0.5.2/logo.png, 1024x1024 PNG,
the image at the top of the README and on https://h-lang.dev). The code is
Apache-2.0, but the logo is not under that licence. The repository's NOTICE
says: "The H logo (logo.png) and H name and wordmarks are trademarks of
buntatoes. All rights reserved." It allows only "reasonable and customary
use in describing the origin of the Work". Showing the logo beside H's own
entry is that kind of use, and the author asked for the entry. A copy is
kept as `h-logo.png` in the edition 11 working folder for the site.

## For a reviewer

- H is pre-1.0. Its README says the syntax, grammar and features are frozen
  against breaking changes. 0.5.2 is pinned by tag.
- The author asks for H's GC modes to be compared. This entry measures only
  `--no-gc`. A default-GC row would use `std/env.args` and interpolated
  `puts`, as in the issue's sample program.
- The v0.5.2 release is dated 2026-12-23T00:20:28Z (UTC), which was still
  2026-12-22 locally when it was installed.
