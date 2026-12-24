# HolyC port

Module: `evaluation/matched/catalogue/holyc.py` (slug `holyc`, KEY `holyc`).

HolyC is Terry A. Davis's language from TempleOS. This entry measures hcc, James Barford-Evans's
compiler for Linux and macOS, not the TempleOS compiler.

## Toolchain

- Source: https://github.com/Jamesbarford/holyc-lang/releases/tag/v0.0.17-beta-release, commit
  `150c0e4d4059d6433c833c528728f84608ff3d03` (2026-11-01). `hcc --version` prints `hcc v0.0.17-beta`
  and that commit. The project calls every release a beta. This is the newest one.
- Asset: `hcc-v0.0.17-beta-release-linux-x86_64.zip`, sha256
  `a222f3629fcbb5c079684618c1b136429056492ce3779df6dd6109fb26ff31f8`, which matches GitHub's digest.
  `hcc` goes to `tools/HolyC/bin`, `include/` and `lib/` go beside `bin`. The archive's `install.sh`
  was read, not run.
- Tool: `tools/HolyC/bin/hcc`, sha256
  `f754623e63e274487f21ec2626c0e7ae94315de57b57a615a51e761ab5bef83d`.
- License: BSD-2-Clause.

## Route

`hcc -O --install-dir=<tools> suite.HC -o suite`. `-O` is the compiler's optimization switch and is off
by default. hcc writes the object file itself and needs no assembler, but it calls the system `cc` to
link (GCC here) with its own `libtos.a`, the C library and the math library. `--install-dir` is needed
because the release build looks in `/usr/local`. The result is a dynamic executable of about 132 KB.
The build works offline and with the tools folder read-only.

Two builds of the same source have different digests. hcc names its temporary object file after its
process ID (`holyc-obj-<pid>.o`), and the linker records that name in the symbol table. The object
file is identical every time, and so are the executables once symbols and build ID are stripped.

## Check results

- `check holyc --extra`: built in 0.0 s, 0 failing launches, 18580 answers checked, slowest launch
  0.00 s.
- Small programs built the same way confirmed that `3037000500 * 3037000500` wraps, that an index past
  the end of an array is not caught, and that a division by zero ends with SIGFPE. Subtracting from a
  byte gives a signed result, with and without `-O`.

## Departures from the shared conventions

- `StrLen` walks the string and returns a `U64`. A kernel that uses the length in any other way than
  storing it once binds it first as `I64 vlength`.
- The table is `I64 vtable[257]` cleared with `MemSet`: hcc rejects `{0}` for an array of 257.
- Output is HolyC's print statement, `"%ld\n", x;`, which goes through C's buffered output.
- HolyC has no formatter. The layout follows the project's own tests.
- hcc's operator precedence is C's. TempleOS binds shifts and bitwise operators differently, but the
  kernels use neither.
