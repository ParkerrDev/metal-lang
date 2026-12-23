# F* port

Module: `evaluation/matched/catalogue/fstar.py` (slug `fstar`, KEY `fstar`,
NAME `FStar`, DISPLAY `F*`).

F* (FStar) is Microsoft Research and Inria's proof-oriented language. Programs
are checked by F* and run once extracted, here to OCaml.

## Toolchain

- F*: the official binary release `v2026.12.20` for Linux x86_64,
  `fstar-v2026.12.20-Linux-x86_64.tar.gz` (sha256
  `332b0cf86a467dc4c1f90ca909fa2cba11f7155ca610d72c96d42329d0e4dcc7`), from
  https://github.com/FStarLang/FStar/releases/tag/v2026.12.20. The tag points
  to commit `5087496e942ff076973b8ce24ef70a2ac4d48fbf`, which is also what
  `fstar.exe --version` prints (`F* 2026.12.20`). This release reports
  `compiler=Cherry (clang-21 21.1.8)` where v2026.12.06 reported
  `compiler=OCaml 5.3.0`; extraction still writes OCaml.
- License: Apache-2.0.
- Tool: `tools/FStar/fstar/bin/fstar.exe`, sha256
  `2f28ebf9ca20eaf83ffee289d92c93b7bfdd8d908cc2ff6ac2f400ee473e471f`.
- The release ships no OCaml compiler, and its prebuilt `fstar.lib` cannot be
  linked by a different build of OCaml 5.3.0 (`stdlib.cmi` and
  `fStar_Int64.cmi` "make inconsistent assumptions over interface Stdlib").
  The machine had no OCaml (`which ocaml ocamlopt` found nothing), so the
  tools folder holds:
  - OCaml 5.3.0, the version F* v2026.12.06 was built with, from the official tarball
    (sha256 `22c1dd9de21bf43b62d1909041fb5fad648905227bf69550a6a6bef31e654f38`),
    configured with `--enable-flambda` and installed in `tools/FStar/ocaml`.
    It built with GCC 16 unchanged in 1 min 22 s.
  - opam 2.6.1 (the official static binary, sha256
    `b533d393a6967150d6ef41cb3d71e147e93ecbabeb59e921aa412c0ae79ebe3d`) with
    `OPAMROOT=tools/FStar/opam` and one switch, `fstar`, on
    `ocaml-system.5.3.0`, holding the libraries that F*'s own dune file for
    `fstar.lib` names: ocamlfind, zarith 1.14, stdint 0.7.2, batteries 3.11.0,
    yojson 3.0.0, pprint 20230830, ppx_deriving 6.2.0 and
    ppx_deriving_yojson 3.10.0.
  - `fstar.lib` itself, compiled from the release's own sources
    (`lib/fstar/lib/app`, unchanged) with the preprocessors and libraries of
    F*'s `stage2/dune/libapp/dune`, at `-O3`, and installed into the switch as
    the findlib package `fstar.lib`. The `lib/fstar/lib/app` sources of
    v2026.12.20 are byte-identical to v2026.12.06, so this library was kept
    when the edition 11 update moved to v2026.12.20.
- Trimmed from the release: karamel, Pulse, the F* compiler library
  (`fstarc`, `compiler`) and the three older Z3 builds; Z3 5.3.0 stays. Also
  removed: `.cmt`/`.cmti` files, OCaml's bytecode tool copies and opam's
  download cache. The toolchain is 698 MB.

## Route (rule 7)

The documented route to an executable: check the module, extract it with
`--codegen OCaml` (the Custard whole-program backend in this release), and
compile the OCaml with the native compiler. Custard writes one file,
`out/Custard.ml`, for every definition reachable from `--custard_main`.

## Build and launch

In the build folder:

1. `fstar.exe --lax --cache_dir cache --cache_checked_modules Main.fst`
   (1.1 s). Custard refuses a module that has not been checked first.
2. `fstar.exe --lax --cache_dir cache --codegen OCaml --custard_main Main.main --odir out Main.fst`
   (0.4 s).
3. `ocamlfind ocamlopt -O3 -package fstar.lib -linkpkg out/Custard.ml -o suite`
   (0.5 s, flambda), with `PATH`, `OCAMLLIB`, `OCAMLFIND_CONF`, `OCAMLPATH`
   and `CAML_LD_LIBRARY_PATH` set to the tools folder's OCaml and switch, so a
   caller's own OCaml setup (the study's environment sets `OCAMLLIB`) cannot
   leak in.

Then `cache` and `out` are removed. Launch: `suite <k> <inputs...>`. RUN_ENV
is empty. The binary is a 7.0 MB dynamic executable that needs only libgmp,
libm and libc.

## Check results

- `check fstar --extra`: built in 2.4 s, 0 failing launches, 18580 answers
  checked, slowest launch 0.01 s (partition).

## Verification (`--lax`)

`FStar.Int64.add`, `sub`, `mul`, `div` and `rem` have preconditions: the
exact result must fit in 64 bits, and the divisor must not be zero. Proving
them needs loop invariants that the shared trees do not carry. Checked
without `--lax`, F* stops at the first obligation, `vv + vx` in `zeros`
("Failed to prove: FStar.Int.size (FStar.Int64.v vv + FStar.Int64.v vx) 64").
So the module is checked with `--lax`: types are checked and the obligations
are admitted. The extracted arithmetic is Stdint's (OCaml's `Int64`). It wraps
on overflow, raises on a zero divisor and raises on a bad index.

## Departures from the shared conventions

- F* has no `while` or assignment. Every assignment is a `let` that shadows
  the old name. A `while` is a local tail-recursive `let rec wN` whose
  parameters are the names the loop body stores. Its `then` is the body
  ending in `wN ...`, and its `else` holds the code after the loop. An `if`
  that falls through to more code first binds that code as a local function
  `kN` (a join point) over the names the branches store, and each branch ends
  by calling it. When one branch always returns, the code after the `if` goes
  into the other branch instead, with no join point. Custard lifts these local
  functions to top level.
- Integers are `FStar.Int64.t` under `open FStar.Int64`, which supplies
  `+ - * / %` (truncating, as in C), `< <= > >=`, and `=^`/`<>^` for equality.
  Parentheses appear only where F*'s precedence (OCaml's) would regroup the
  tree. A negation that is not a literal would be `c0 - x`; the trees only
  negate literals.
- Literals: Custard compiles an `Int64` literal to
  `FStar_Int64.int_to_t (Prims.of_int n)`, a Zarith-to-string-to-Int64
  conversion at every evaluation. So each literal the kernels use is bound
  once at top level (`let c5 : I.t = 5L`, `let cm1 : I.t = -1L`) and the
  kernels name it. The driver's dispatch on `k` keeps inline literals (at most
  96 per input).
- Seven `custard_extern` declarations in the F* source bind OCaml directly,
  the same way ulib's own `-ocaml.fst` realizations (FStar.IO, FStar.Bytes)
  do: the table type (`int64 array`), `table ()` (`Array.make 257 0L`), `get`
  and `set` (`Array.get`/`Array.set`, bounds checked), `byte` and `len` over
  the argument string (OCaml bytes, O(1)), and `argv`
  (`Array.to_list Sys.argv`). ulib has no mutable array for OCaml, no argument
  list, and `FStar.String` counts and indexes in code points through
  Batteries' UTF-8 functions, but 38 inputs are not ASCII. No separate OCaml
  file is used.
- Driver: `run` is an `if` chain on `k`. Numbers are parsed with
  `FStar.Int64.of_string`, and answers are formatted with
  `FStar.Int64.to_string`, joined with `^` and written once with
  `FStar.IO.print_string`.

## Gotchas

- A local open `I.( ... )` shadows locals: `I.(v + x)` read `v` as
  `FStar.Int64.v`. A plain `open FStar.Int64` with `v`-prefixed names avoids
  that.
- `FStar.Ref` is gone from this release's ulib.
- In a then-branch, `let ... in` runs on to swallow the `else`, so every
  branch is parenthesized.

## For a reviewer

- `--lax` admits every proof obligation; nothing about overflow is verified.
- Network access is needed only for the downloads above.
