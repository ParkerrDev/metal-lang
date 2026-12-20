# Ultraviolet port

Module: `evaluation/matched/catalogue/ultraviolet.py` (slug `ultraviolet`, KEY
`ultraviolet`).

Ultraviolet is not an agentlanguages.dev entry. It joined by request, through
the same module interface and rules as the catalogue ports. The project calls
itself a public alpha.

## Toolchain

- Source: https://github.com/blacklight-foundation/ultraviolet, release
  `v0.4.0-alpha` (2026-07-03), tag commit
  `2880fdd5255b38ad42462103aa8a7573ee9391ca`. VERSION is `0.4.0-alpha`.
- License: Apache-2.0.
- Release asset: `ultraviolet-linux-x86_64.tar.gz`, sha256
  `244b48c3ba096701748cbd3d6b6357546204b636d0444cb165503b62fae09086`, which
  matches the `.sha256` file published with the release. It holds the
  compiler, the runtime archive, LLVM's `ld.lld`, `llvm-as` and `llvm-ar`, and
  the ICU 72 libraries the runtime links.
- Tool: `tools/Ultraviolet/ultraviolet/uvc`, sha256
  `6620bc6b688706d8841f0eff7a1c185842c4021cfbe656792252b75efd62b671`. The
  unpacked toolchain is 478 MB.

## Route (rule 7)

The documented build is `uvc build <project> --opt-level O3` on a project with
an `Ultraviolet.toml` that declares one `executable` assembly. The port uses
it with `--target-profile x86_64-sysv`, which the compiler requires when the
manifest names no profile. O3 is real: the suite is 375,192 bytes at O3 and
515,608 at O0.

## Build and launch

- Build (in the build folder): `uvc build . --opt-level O3 --target-profile
  x86_64-sysv --build-progress off --out-dir Build`, then `Build/Intermediate`
  is deleted. The project root is the build folder itself (`root = "."`), so
  the source is one file, `Main.uv`.
- Build time: 0.9 s for the 96 kernels and the driver.
- Launch: `Build/Binary/suite <k> <inputs...>`. RUN_ENV is empty. The binary
  loads `libUltravioletRTSupport.so` and ICU from its own folder through a
  `$ORIGIN` runpath, so `uvc` copies them next to it (66 MB per build folder,
  mostly ICU data).

## Check results

- `check ultraviolet --extra`: built in 0.9 s, 0 failing launches, 18580
  answers checked, slowest launch 0.01 s (fibonacci).

## Departures from the shared conventions

- Integers are `i64`. Ultraviolet panics on overflow and on a zero divisor,
  with no wrapping operator in use, so the study's semantics hold with no added
  checks.
- Declarations: `let` with a type at the first assignment, `var` when the name
  is stored again. `while` is `loop <cond> { ... }`, since the language has no
  `while` keyword.
- Every integer literal in a kernel is written with the `i64` suffix (see
  compiler bugs). Index constants stay plain `usize` literals.
- The table is `var vtable: [i64; 257] = [0i64; 257]`. A non-constant index
  into a fixed array is legal only inside `#dynamic`, where a bad index panics
  at run time, so the kernels that use the table are marked `#dynamic`.
- A string kernel takes `text: bytes@View`, the bytes of the argument
  (`bytes::view_string`). `s[i]` is `vs[i as usize] as i64` on the
  `const [u8]` from `bytes::as_slice`, whose index is checked at run time
  without `#dynamic`. `len(s)` is `bytes::length(text) as i64`, O(1).
- `/` and `%` truncate. `&&` and `||` short-circuit.
- Driver: an `if`/`else if` chain on k calls `q0` .. `q95`. The standard
  library has no integer parser or formatter, so the driver parses each decimal
  argument by hand (accumulating downwards so the most negative value parses)
  and appends the digits of each answer to one `string@Managed`, written to
  stdout once. `context.sys~>argument(0)` is the first user word, not the
  program path.

## Compiler bugs found

- An unsuffixed integer literal is typed `i32` in some positions instead of
  taking the type of the other operand.
  - `vx /= 5` and `vx += 5` on an `i64` are rejected with E-SEM-3133
    (assignment type mismatch).
  - `let vd: i64 = 0 - vn` compiles, but the subtraction is done in 32 bits and
    zero-extended: `vn = 2` gives `4294967294`. The same shape inside a kernel
    made the `delta` task print negative answers until every literal carried
    `i64`. `return 0 - vn` and `vn - 2 * vn - 1` were right, so the fault
    depends on the position of the literal. Seen at O0 and O3 alike.

## For a reviewer

- `#dynamic` is used only where the language demands it for a variable index
  into a fixed array. It adds the bounds check and nothing else.
- Results of `write_stdout` and of the allocations in the driver are dropped
  on failure (`let _ = drive(context)`), which only matters if stdout or the
  heap fails.
