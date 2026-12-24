# Dewdrop port

Module: `evaluation/matched/catalogue/dewdrop.py` (slug `dewdrop`, KEY `dewdrop`).

Dew is a statically typed language and Dewdrop its self-hosted compiler, by Joshua Tenner. It joined
in edition 14 at its author's request (language-index issue 10).

## Toolchain

- Source: https://github.com/dewdrop-org/dewdrop/releases/tag/v0.6.0, tag commit
  `16c06df1af6630751ebae176bc8773054f3664ee` (2026-12-24).
- Asset: `dewdrop-linux-x86_64.tar.gz`, sha256
  `7f50cb7e8f01a425a6a1b793873b9e4a6bd83d1ed138d1853f4988f09b547015`, which matches GitHub's digest
  and the release's `SHA256SUMS.txt`. The whole archive is unpacked into `tools/Dewdrop`.
- Tool: `tools/Dewdrop/dewdrop`, the compiler, sha256
  `d96cf7ea9e4b2cea0be715aa65170fb7ef5b17ca2801e372983e0229e58adbcd`. The build starts it through the
  `dew` command beside it (sha256 `af0d2755bef9c3b6b9dad5d2ccf6f2230b88c868025923b6f155614b94059ac2`),
  which also needs `runtime/` and `stdlib/` from the archive.
- License: MITNC-1.0, recorded as `LicenseRef-MITNC-1.0`, the identifier in the license file. It is MIT
  with a clause that excludes Anthropic, PBC and its affiliates. Section 2(c) leaves independent users
  free to use the work with their own tools for their own purposes. The module contains no text from
  the project, and nothing from the archive is in this repository.

## Route

`dew build --opt release -o suite suite.dew`, the command the author gives. `release` is also the
default. It uses Dewdrop's own linker, so no system compiler, assembler or linker is needed. The
result is a static executable of 269,888 bytes without libc. The compiler keeps runtime objects in
`$HOME/.cache/dewdrop`. The build works offline and with the tools folder read-only.

## Check results

- `check dewdrop --extra`: built in 0.3 s, 0 failing launches, 18580 answers checked, slowest launch
  0.00 s.
- `dew fmt` leaves the source unchanged.
- Small programs built the same way confirmed that `3037000500 * 3037000500` wraps, and that a bad
  index, an index too large for a `U32` and a division by zero each stop with exit code 70.

## Departures from the shared conventions

- Array and string indices must be `U32` and Dew has no implicit conversion, so three one-line
  functions, `index`, `byte` and `length`, convert between those types and `I64`. `index` uses the
  checked narrowing. In a probe loop it timed the same as the truncating conversion.
- No compound assignment: `x += y` is written `x = x + y`.
- `let` at a name's only assignment, `var` otherwise. The library uses `var` throughout.
- The table is an empty `Array<I64>` filled with `array_repeat`, because Dew has no `[0; 257]`.
- The answers are collected in one byte array and written once.

## Differences between the documentation and v0.6.0

- `docs/dew-syntax.md` lists `usize_from_isize`, but the compiler does not define it.
- `dewfmt` turns the unsupported `+=` into `+ =` instead of reporting it.
