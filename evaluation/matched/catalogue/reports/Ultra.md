# Ultra port

Module: `evaluation/matched/catalogue/ultra.py` (slug `ultra`, KEY `ultra`).

UltraLang (`.ultra`) is a systems language by Leandro Ostera, written for coding agents. A
program can hold model-checked state machines (`state`, `tx`, `inv`), pure functions (`fn`)
and ordinary procedures (`io`). The kernels are `io` procedures over `i64`.

## Toolchain

- Source: the v0.83.0 release of https://github.com/leostera/ultralang
  (https://github.com/leostera/ultralang/releases/tag/v0.83.0). It is the newest published
  release on 2026-12-23. A v0.84.0 tag exists without a release. Commit
  `53fae9faa2dcff69c7b78df326841ebe537624a0`, from the release's `manifest.json`, which also
  says the tree had uncommitted changes (`dirty: true`).
- License: the repository states none.
- Tool: `tools/Ultra/bin/ultrac`, sha256
  `9ca8a02eb040202811ccba2cbb112cee3261f823265a2fc129e5600a5120b87b`, from
  `ultralang-linux-x86_64-glibc.tar.gz`, which matches the release's `SHA256SUMS.txt`, unpacked
  as shipped. The curl-to-sh install script was not used.

## Route (rule 7)

The release has two compilers. `ultrac build --native` is the self-hosted one. It writes a
static executable with no libc, assembler or linker, and it is the route the project's README
leads with. On the main branch it has since become the only compiler. `ultra build` uses
Cranelift and links libc and zlib. Neither has an optimization switch.

Both were tried on the same source. Both gave every answer right. Over the 96 programs, a
launch took 421 µs with `ultrac` and 681 µs with `ultra`. Startup was 217 µs against 476 µs, so
the compute time is about the same. The entry uses `ultrac`. These figures come from a short
local trial with seven launches per program, not from the edition's collection.

## Build and launch

- Files: `suite.ultra`, one file.
- Build (in the build folder):
  `ultrac build --native suite.ultra --lib-dir <tools>/lib -o suite`. It takes under 0.1 s.
- Launch: `suite <k> <inputs...>`. RUN_ENV is empty. The binary is a static ELF of 58,160 bytes.
  It also holds a compressed copy of its own source, which every Ultra build embeds.

## Check results

- `check ultra --extra` (0.83.0): built in 0.0 s, 0 failing launches, 18580 answers checked.

## Departures from the shared conventions

- Integers: every `io` variable is an `i64` and has no declaration. A tree variable is a plain
  `vx = 0` at its first binding and at every later store.
- `+=`, `-=` and `*=` follow the tree. There is no `/=` or `%=`, so those are `vx = vx / 5`.
- A string kernel takes `vs:bytes`. `len(s)` is `bytes_len vs` and `s[i]` is `vs[vi]`.
- The table is `array i64 257`, which starts zeroed.
- A minus sign is accepted on literals only. The one negated variable is `neg vv`.
- All six comparisons share one level of precedence. No kernel nests one comparison in another.
- The last line of each kernel is its value.
- Layout: two spaces, one statement per line. `ultrac format` prints a numbered intermediate form,
  not source, so there is no formatter layout to follow.
- Driver: a `match` on k that calls `q0` .. `q95`. `arg_ptr` is a bare address, so each argument is
  copied into one reused `bytes` buffer. Numbers use the builtin `parse_i64`, output `println`.

## For a reviewer

- Measured with `ultrac` 0.83.0: `9223372036854775807 + 1` wraps, `1 / 0` gives 0, `-7 % 3` gives
  -1, and an index out of range (table or bytes) reads 0. Nothing stops the program.
- `ultra build` differs in one place: its `%` is Euclidean, so `-7 % 3` gives 2. No kernel depends
  on it.
- `ultrac` rejects `bytes_new` without a capacity, which the manual calls optional, so the driver
  writes `bytes_new 64`.
