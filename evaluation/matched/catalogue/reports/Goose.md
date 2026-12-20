# Goose port

Module: `evaluation/matched/catalogue/goose.py` (slug `goose`, KEY `goose`).

Goose is Wouter van Oortmerssen's systems language (not Block's Goose agent).
It joined in edition 9 by request, through the same module interface and rules
as the catalogue ports.

## Toolchain

- Source: https://github.com/aardappel/goose at
  `be0d98b28070d8b6538fd9ea295ee9ea14f0747d`, the head of `main` on
  2026-12-19. VERSION is recorded as `be0d98b2`. `goose version` prints
  `goose be0d98b (runtime 266691853d9e)`.
- License: Apache-2.0.
- Tool: `tools/Goose/bin/goose`, sha256
  `d4c15eab9b6dfb30c147c7a05203b100a312b61bcd7e8c73958527f2f6cdd023`. The
  project publishes no binary, so the compiler was built with its documented
  CMake release build (`-DCMAKE_BUILD_TYPE=Release`, then `cmake --install`).
  GCC 16 stopped at `src/typecheck.h`, which uses `INT_MAX` without including
  `<climits>`, so the build added `-include climits` to `CMAKE_CXX_FLAGS`. No
  source file was changed. The build took 1 min 57 s on 24 cores; the
  installed toolchain is 7.6 MB.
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
  executable of 113,760 bytes.

## Check results

- `check goose --extra`: built in 2.1 s, 0 failing launches, 18580 answers
  checked, slowest launch 0.00 s (fibonacci).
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

- The compiler does not build with GCC 16 as shipped: a missing
  `#include <climits>` in `src/typecheck.h` (worked around with a flag).

## For a reviewer

- Overflow is not checked in the release build; the study's values fit in
  signed 64 bits, so no kernel depends on wrapping.
- Network access is needed only to clone the source.
