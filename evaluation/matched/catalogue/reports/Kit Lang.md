# Kit Lang

Unpack the [Kit 2026.7.12 release](https://gitlab.com/kit-lang/kit-lang/-/releases/v2026.7.12)
with bin and std together in Kit. The Linux x86_64 archive's SHA256 is
`7faf7c75b1fb09961089ad55d869696a7c2d2921d90960f372eaa7e9d1f3e89e`.
Install the matching Zig 0.16.0 distribution in Kit/zig. The build gives Kit a writable
cache with a link to the standard library and runs `kit build --release` offline.

Each while becomes a recursive function. A loop with one live output and no early return
returns that output directly. This lets nested loops reuse their own frames. The first
translation passed control back and forth between loops and exhausted the stack on common.
Other loops pass their live values to the next step. Argument strings in the fixtures
are ASCII, so String.length counts the same number of characters as bytes.
The table uses List.replicate, List.nth and List.set. Division and remainder use
Int.div and Int.mod because this Kit release emits invalid Zig for signed percent.
