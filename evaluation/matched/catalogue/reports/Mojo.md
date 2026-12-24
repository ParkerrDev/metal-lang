# Mojo port

Module: `evaluation/matched/catalogue/mojo.py` (slug `mojo`, KEY `mojo`).

## Toolchain

- Release: Mojo 1.3.0, published on PyPI on 2026-12-17. The tag `mojo/v1.3.0`
  of https://github.com/modular/modular is commit
  `10bc34d0f7556a865a901890a862fc7d1e4fe06b`. The binary itself prints
  `Mojo 1.3.0 (421b1046)`, which is not that commit.
- Wheels, each matching the sha256 PyPI lists:
  - `mojo_compiler-1.3.0-py3-none-manylinux_2_34_x86_64.whl`,
    `1859a7c7a5f1e428f87f067067307901668e4a47682f9511d3e7284d0e9c0535`
  - `mojo_compiler_mojo_libs-1.3.0-py3-none-any.whl` (the standard library),
    `2ad093a25f83f4234d7f87ca036c8989e8f8ba85f92348bf05089f725a063287`
- `tools/Mojo` holds the `modular` folder of both wheels. The `mojo` wheel adds
  only the debugger, the language server and GPU tools, so it is not installed.
- Tool: `tools/Mojo/bin/mojo`, sha256
  `04925575ee4a8f7375b4fa11ee053cdf3f063c92e8393e97ea5bc1b18aed51e9`.

## License

The wheels contain no license text. Their metadata names
`LicenseRef-MAX-Platform-Software-License`. The LICENSE file of the tagged
repository says Mojo is under Apache-2.0 with LLVM exceptions and that portions
of MAX and its binary distribution are under the MAX License. The module
records what the wheels declare. The MAX License (last modified 2026-10-21, the
same date on Modular's site) was read in full: it has no clause about
benchmarks or publishing results, and none that limits compiling and running
your own programs. Section 1.4(d) forbids giving MAX to an AI system in order
to produce software that reimplements or substitutes for it. The three license
files are kept in `tools/Mojo/licenses`.

## Route

`mojo build -O3 suite.mojo -o suite`. The documentation gives 3 as the default
level and says a release build needs no special flags. Two defaults matter to a
reader:

- The target CPU is the host CPU unless `--target-cpu` is given.
- `ASSERT=safe` keeps bounds checks on.

`build` sets the paths that the wheel's Python launcher would set, and
`MODULAR_TELEMETRY_ENABLED=false` and `MODULAR_CRASH_REPORTING_ENABLED=false`.
The compiler keeps a cache in `$HOME/.cache/modular`. The program is linked
dynamically against Mojo's runtime libraries in `tools/Mojo/lib`. Loading them
makes one launch take about 10 ms here.

## Semantics, checked with a probe at -O3

- `Int` is 64 bits wide and wraps on overflow.
- `/` truncates (`-7 / 2` is -3), which is the division of the shared trees.
  `//` rounds down (-4), so the port does not use it.
- `%` takes the sign of the divisor (`-7 % 2` is 1). All answers agree with C.
- A bad index into an `Array` or a `Span` stops the program with exit code 132.

## Conventions

- `var` at a name's first assignment (leaving it out is deprecated since 1.0)
  and `Array[Int, 257](fill=0)` for the table.
- A string kernel takes `vs: Span[UInt8, _]`, the bytes of the argument.
  `len(vs)` is O(1) and stays inline, and a byte is widened with `Int(...)`.
- The driver uses `argv()`, `atol` and `match`, and prints one `String`.
- Mojo's formatter (mblack 26.8.0) leaves the generated source unchanged. The
  emitter wraps the few conditions longer than 80 columns the way it does.

## Check

`check mojo --extra`, run without a network: built in 2.5 s, 0 failing
launches, 18580 answers checked, slowest launch 0.02 s (fibonacci). The build
also passes in the sandbox with no network and a read-only tools folder.
