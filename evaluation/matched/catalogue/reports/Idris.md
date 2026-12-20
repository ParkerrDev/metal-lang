# Idris port

Module: `evaluation/matched/catalogue/idris.py` (slug `idris`, KEY `idris`).

Idris 2 is the dependently typed functional language from the Idris project.
It joined in edition 9 by request, through the same module interface and rules
as the catalogue ports. Its board name `Idris` is the same spelling as the
`Idris` entry in the EXTRA list of `evaluation/matched/catalog.py`.

## Toolchain

- Source: the v0.8.0 release of https://github.com/idris-lang/Idris2
  (published 2025-10-31), tag commit
  `15a3e4e70843f7a34100f6470c04b791330788df`, the newest release on
  2026-12-19. The tag archive had sha256
  `7b85226098c5dee96a0a77c892932d2e9fab8e5a5c2d08a0525520e1f4405551`.
  `idris2 --version` prints `Idris 2, version 0.8.0`.
- License: BSD-3-Clause.
- Tool: `tools/Idris/idris2/bin/idris2_app/idris2.so`, sha256
  `ff814cff56d5c428b4b2a6b345bc1cf08858d421d03f0f21636e4b201b935e0b`. This
  is the compiled compiler; `bin/idris2` is a small shell script that starts
  it.
- Backend: Chez Scheme 10.3.0, already built at `tools/Idris/chez`. The
  compiler was bootstrapped from the release with it:
  `make bootstrap SCHEME=<chez>/bin/scheme`, then `make install` with
  `PREFIX=tools/Idris/idris2`. No source file was changed. The bootstrap took
  5 min 5 s at `-j8`. The tools folder is 129 MB in all (Chez and Idris with
  its libraries); the source tree and archive were deleted after install.

## Route (rule 7)

`idris2 --codegen chez -o suite Main.idr` is the documented way to make an
executable with the default backend. It writes Scheme, compiles it with Chez at
`optimize-level 3`, and leaves `build/exec/suite` (a shell launcher) next to
`build/exec/suite_app/suite.so`. The port uses that route with no extra flags.

## Build and launch

- Build (in the build folder): `idris2 --codegen chez -o suite Main.idr`, with
  `CHEZ` set to `tools/Idris/chez/bin/scheme`. Without `CHEZ`, Idris looks for
  `scheme` on PATH.
- Launch: `build/exec/suite <k> <inputs...>`. RUN_ENV is empty. The `.so` that
  the launcher runs starts with a shebang that names the Chez in the tools
  folder, so the launch needs nothing from PATH; it was also checked under
  `env -i`.
- ARTIFACT is `build/exec/suite_app/suite.so` (198,055 bytes).

## Check results

- `check idris --extra`: built in 1.7 s, 0 failing launches, 18580 answers
  checked, slowest launch 0.07 s (edit). It passed on the first run.

## Departures from the shared conventions

- Idris is pure, so each kernel is the statement tree in continuation-passing
  form, statement for statement. An assignment is a typed `let` that shadows
  the name (`let vx : Int64 = vx + 1`; Idris's `let` is not recursive, so the
  right side reads the old value).
- A `while` is a local tail-recursive function whose parameters are the names
  its body stores. The end of the body calls it again; when the test fails it
  runs the rest of the kernel. An `if` whose branches both fall through gets a
  local join function over the names they store, so the rest is written once.
  A `return` is its branch's value. Every call is in tail position, which Chez
  runs in constant stack.
- Integers are `Int64`. Idris wraps them on overflow (checked:
  `9223372036854775807 + 1` gives `-9223372036854775808`). `div` and `mod`
  are Euclidean (`-7 div 2` is `-4`), which agrees with Python's `//` and `%`
  for the positive divisors the study uses.
- A string kernel takes the argument's `String`. `len(s)` is
  `prim__strLength` and `s[i]` is the code point from `prim__strIndex`, both
  O(1) on a Chez string. Every input is ASCII, so a code point is its byte.
- The twelve kernels that use the table (lis, coins, edit, insertion,
  select_k, components, reach, max_degree, partition, unique, mode,
  collisions) run
  in `IO` over a `Data.Buffer` of 257 `Int64`s, zeroed on creation. A read is
  `!(peek vtable i)`. `!` lifts the read to the start of the nearest `do`, so
  when a read sits right of a short-circuit `&&` or `||` that operand is
  wrapped in its own `do` through `andIO` or `orIO`, and the read happens only
  when the left side asks for it (checked with a read that prints).
- The module is `%default partial`: the loops need not terminate, and the
  Prelude's `div` has no case for zero, so `covering` refuses the kernels.
- Driver: `getArgs`, `cast` from `String` to `Int64` for numbers, a `case` on
  k that calls `q0` .. `q95`, and `printLn` for each answer.

## Compiler bugs found

- None. The only snag was the bootstrap's library stage, which runs `scheme`
  from PATH unless `CHEZ` is set as well as `SCHEME`.

## For a reviewer

- At `optimize-level 3` Chez does not check bytevector or string bounds, so a
  bad index would read garbage rather than abort. No kernel indexes out of
  range on the study's inputs.
- The installed `bin/idris2` header says `0.8.0-1b5176dc9`; that suffix comes
  from the bootstrap Scheme shipped in the release. The compiler itself
  reports `0.8.0`.
- Network access is needed only to download the release archive.
