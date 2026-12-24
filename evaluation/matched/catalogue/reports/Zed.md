# Zed port

Module: `evaluation/matched/catalogue/zed.py` (KEY `zed`).

Zed is Luke Hutchison's reactive dataflow language from ZedPL. It is not the
Zed editor.

## Toolchain

- Release: https://github.com/ZedPL/zedc/releases/tag/v0.9.0 (2026-12-23), tag
  commit `80902a24f4fb14fc40489aad342b9ab6f00a4d36`. License: MIT.
- Tool: `tools/Zed/bin/zedc`, from `zedpl-v0.9.0-x86_64-linux.tar.xz`. The
  archive's sha256 matches GitHub's digest and `SHA256SUMS.txt`:
  `ccdee2291320df527b0623984023f7c52887cdb8e519c90be397b5683f0a1f31`. zedc's is
  `c6e2fe4a0c2be3b0300652653b7dd4cb5a8204857aef3591bbd20670b2797164`.
- `zedc build` links a static runtime, `libzed_aot_rt.a`. The Linux tarball
  and the Arch package were checked and do not contain it. Without it zedc
  needs Rust, cargo and its own source tree, and stops with
  "AOT I/O error: No such file or directory".
- The runtime in `tools/Zed/lib/zed/libzed_aot_rt.a` was built by this zedc
  itself from the tag's sources, offline, with `ZED_WORKSPACE_ROOT` naming the
  source tree and Rust 1.100.1 in place of the pinned nightly-2026-11-18 (the
  project says any edition 2024 toolchain works). Its sha256 is
  `3e2c1a11c1a66d8367376df046e414fa60e66a8b87dc784df9277029cf421b2b`, which the
  build checks. zedc looks in `lib/zed` beside its `bin` folder by itself.
- The host supplies the linker (`ld.lld` and `cc`).

## Build and launch

- Build: `zedc fmt --check suite.zed`, then `zedc build suite.zed -o ./suite`.
  The default is `--opt release`. No other flag is given. It takes about 1 s
  and two folders give the same bytes.
- Launch: `./suite <k> <inputs...>`. RUN_ENV is empty. The binary needs only
  libc and libgcc_s.
- It passes `zedc check --deny-warnings`.

## One CPU

The program ran with one thread, pinned to one CPU or free on 24, and took the
same time (0.61 s for 3,000 `partition` inputs). `ZED_THREADS=1` and
`--single-core` change neither time nor size, so neither is used.

## Check results

`check zed --extra`: 0 failing launches, 18580 answers checked, slowest launch
0.01 s (partition). Peak memory in a long `partition` run is 3.3 MB.

## Choices

- Each `while` is Zed's `loop` with carried values. `vx` is the previous
  step's value and `vx'` this step's, stored at most once on a path.
- An earlier store in the same step binds `vx1`, `vx2` and so on.
- `return` does not jump. An early exit from a loop sets `vdone'` and
  `vresult'`, as the style guide advises. In `ipv4` and `jumps` the closing
  `vi' = vi + 1` still runs in the step that sets the flag. It has no effect
  on the answer.
- `int` is exact and moves to a big integer instead of overflowing.
- An index can fail with `#outOfBounds`, which must be handled. The helpers
  `at`, `get` and `put` keep the bounds check. A bad read would give 0 and a
  bad write would change nothing, so an index error would not abort.
- The table is an `[int]` updated in place while it has one owner.
- Kernels take the argument's `Bytes`, converted in the driver.

## Compiler bug found

zedc 0.9.0 gives a wrong answer, without a message, when an `else` arm stores
`vx'`, only that arm stores it, and the arm reads `vx'` again. The read gets
the previous step's value, at `--opt release`, `debug` and `off`:

```
if vx < vy {
    vlo' = vx;
    vv' = vv + vlo';
} else {
    vhi' = vy;
    vv' = vv + vhi';
};
```

The documentation says a `vx'` read sees the new value. It first showed as two
wrong launches of `water`. The port binds such a value to a local first in
every arm that reads it again. Not reported upstream.
