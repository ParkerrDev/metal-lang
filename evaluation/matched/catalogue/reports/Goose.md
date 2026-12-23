# Goose port

Module: `evaluation/matched/catalogue/goose.py` (slug `goose`, KEY `goose`).

Goose is Wouter van Oortmerssen's systems language (not Block's Goose agent).
It joined in edition 9 by request, through the same module interface and rules
as the catalogue ports.

## Toolchain

- Source: https://github.com/aardappel/goose at
  `6a4acbf24437950c4b6351f7839840149f2415c6`, the head of `main` on
  2026-12-22 (committed 2026-12-21). VERSION is recorded as `6a4acbf2`.
  `goose version` prints `goose v2026.6-385-g6a4acbf2 (runtime 946b329085cc)`.
- This is an untagged head on purpose. The project now tags releases, but the
  newest tag, v2026.6 (commit `052dc6ff`, 2026-12-08), is 135 commits older
  than the edition 9 pin `be0d98b2`, and the edition keeps every entry at or
  past its previous version. Edition 11 moved from `be0d98b2` to this head
  (250 commits newer). The emitter did not change. The `be0d98b2` build is
  kept as `tools/Goose.prev-e10`.
- License: Apache-2.0.
- Tool: `tools/Goose/bin/goose`, sha256
  `1698168ffa6c75bd1553b6ee9f94a67ce731e1803161981b9d4792d411ad61d6`. Built
  the same way as the edition 9 pin: the documented CMake release build of the
  core compiler (`-DCMAKE_BUILD_TYPE=Release`, then `cmake --install` into
  `tools/Goose`). GCC 16 still stops at `src/typecheck.h`, which uses `INT_MAX`
  without including `<climits>`, so the build again added `-include climits`
  to `CMAKE_CXX_FLAGS`. No source file was changed. The build took 2 min 36 s.
- C compiler: the system `cc` (GCC 16.2.1), which `goose build` picks when no
  `--cc`, `GOOSE_CC` or configured compiler is given.

## Route (rule 7)

`goose build file.goose -o exe` is the documented way to make an executable.
It writes one C file and compiles it at `-O2`, linking the Goose runtime
object; `--debug` is the only switch away from that. In the release build
signed overflow wraps, and division by zero and a bad index abort. The port
uses the plain release build with no extra flags.

## Build and launch

- Build (in the build folder): `goose build suite.goose -o suite`, with
  `GOOSE_HOME` set to `tools/Goose/home`. Goose keeps the runtime object it
  builds once per compiler under `GOOSE_HOME` (by default `~/.goose`); the
  port keeps it in the tools folder.
- Launch: `suite <k> <inputs...>`. RUN_ENV is empty. The binary is a dynamic
  executable of 118,704 bytes.

## Check results

- `check goose --extra` (`6a4acbf2`): built in 2.5 s, 0 failing launches, 18580
  answers checked, slowest launch 0.00 s (josephus).
- Release builds at `6a4acbf2` still wrap on signed overflow (`3037000500 * 3037000500`
  prints -9223372036709301616), as the NOTE says.
- The compiler prints warnings that some `as i64` widenings are redundant (it
  would widen those bytes itself). They are kept so every byte read has one
  spelling.

## Departures from the shared conventions

- Integers are `i64`. A string kernel takes `vs: u8[:]`, the bytes of the
  argument, so `len(s)` is `vs.len` (an `i64`, O(1)) and `s[i]` is
  `vs[i] as i64`. The widening is needed: arithmetic on a `u8` stays eight
  bits wide (`s[0] * 31` gives 198 for `z`, not 3782).
- Declarations: `let` with a type at a name's only assignment, `var` when the
  name is stored again. The scratch table is `var vtable: i64[257] = [0; 257];`.
- The final `return` of each kernel is the function's tail value.
  Parentheses appear only where Goose's precedence would regroup the tree. It
  is Rust's, except that `as` is postfix and comparison binds tighter than
  equality.
- `/` truncates, as in C. `%` is Euclidean, which matches Python's `%` for the
  positive divisors the study uses. `&&` and `||` short-circuit.
- Driver: `import os;` for `args()`, a `match` on k that calls `q0` .. `q95`,
  numbers parsed with the builtin `parse_int`, answers printed with `print`.

## Compiler bugs found

- The compiler does not build with GCC 16 as shipped, at `be0d98b2` or at
  `6a4acbf2`: a missing `#include <climits>` in `src/typecheck.h` (worked
  around with a flag).

## For a reviewer

- Overflow is not checked in the release build; the study's values fit in
  signed 64 bits, so no kernel depends on wrapping.
- Network access is needed only to clone the source.
