# Foundation port

Module: `evaluation/matched/catalogue/foundation.py` (slug `foundation`, KEY `foundation`).

Foundation is Mirko Brombin's compiled language for services and applications.

## Toolchain

- Source: https://github.com/mirkobrombin/foundation-lang/releases/tag/v1.7.0, commit
  `ad5136ed413ef9b4bd2da9b3e0205ce4ff9bd38e` (2026-12-24).
- Asset: `foundation-1.7.0-linux-x86_64.tar.gz`, sha256
  `9b36146b12d924527717c405848928e4ccb78192c2661c18985088f8823301a5`, which matches GitHub's digest.
  The whole archive is unpacked into `tools/Foundation`.
- Tool: `tools/Foundation/bin/foundationc`, sha256
  `174eaedeb95637244ebb4301a0b12b4b71984e80567814d0c8c860d7a4a3fe7d`.
- License: MIT or Apache-2.0, at the user's option.

## Route

`foundationc build suite.fn -o suite`. The compiler has no optimization switch. LLVM is its default
backend. The Forge backend, new in this release, is called experimental by the project, so this entry
does not use it. The build works offline and with the tools folder read-only.

## Check results

- `check foundation --extra`: built in 8.2 s, 0 failing launches, 18580 answers checked, slowest launch
  0.01 s.
- `foundationc format` leaves the source unchanged.

## Departures from the shared conventions

- A string is read with `text.ByteAt`, as the project's compiler reads its source, and nothing converts
  implicitly. Three short functions, `index`, `byte` and `length`, make the conversions with the checked
  `From`.
- An array literal lists every element, so one function returns the zeroed table.
- The right side of a compound assignment cannot read the name it updates. Those statements are plain
  assignments.
- There is no `else if`, so an `if` goes inside the `else`.
- `match` has no integer patterns, so the driver selects a program with a chain of `if`.
- The formatter prints a last line `-1` as `- 1`, so a function that ends in a negative value uses `return`.
