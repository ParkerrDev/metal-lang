# Odin port

Module: `evaluation/matched/catalogue/odin.py` (slug `odin`, KEY `odin`).

## Toolchain

- Release: https://github.com/odin-lang/Odin/releases/tag/dev-2026-12a, a normal
  release (not marked as a prerelease) published 2026-12-24. Its notes list
  breaking library changes and a new calling convention.
- Commit of the tag: `0cb00f88951f916d16aa08739f4550b7a975e555`.
  `odin version` prints `dev-2026-12-nightly:0cb00f8`, the same commit.
- Asset: `odin-linux-amd64-dev-2026-12a-christmas.tar.gz`, sha256
  `891edd28dd430925b1d22de0d73e731eb9a74d049bf16ee50244e970b94c00c3`, which
  matches the digest GitHub records.
- Tool: `tools/Odin/odin`, sha256
  `f2ddbeebf2c600a9eee7b316bc81c991676044f484c62241076c48c950d54b81`. The
  folder holds `odin`, `base`, `core`, `shared` and `LICENSE` from the archive.
  `vendor` and `examples` are left out, because the port does not use them.
- License: Zlib.
- Linking uses the system clang.

## Route

`odin build suite.odin -file -o:speed -out:suite`. The compiler offers `none`,
`minimal` (the default), `size`, `speed` and `aggressive`, and marks the last
one "use this with caution", so the port uses `speed`. Bounds checks are on
unless `-no-bounds-check` is given, and they stay on. No CPU is named, so the
code is tuned for generic x86-64.

## Semantics, checked with a probe at -o:speed

- `int` is 64 bits wide. Adding past the largest value wraps.
- `/` and `%` truncate: `-7 / 2` is -3 and `-7 % 2` is -1.
- A bad array index stops the program with a message and exit code 132.

## Conventions

- `:=` at a name's first assignment, `for` with a condition as the while loop,
  and `vtable: [257]int`, which starts zeroed.
- A string kernel takes `vs: string`. `len(vs)` is O(1) and stays inline, and
  `vs[vi]` is a byte, widened with `int(...)`.
- The driver reads `os.args`, parses numbers with `strconv.parse_int` and
  prints through one `bufio.Writer`.
- Odin's compiler has no formatter. `odinfmt` from the OLS project (release
  dev-2026-12) leaves the generated source unchanged.

## Check

`check odin --extra`: built in 2.7 s, 0 failing launches, 18580 answers
checked, slowest launch 0.00 s. The build also passes in the sandbox with no
network and a read-only tools folder.
