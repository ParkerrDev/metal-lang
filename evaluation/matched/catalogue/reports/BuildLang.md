# BuildLang 2.11.2

[Language Index submission 2](https://github.com/ParkerrDev/language-index/pull/2) at 2f1d68978e69dbeb416666c1899604a627c41fbc supplies the [port](../buildlang.py).

Use the [AGPL-3.0-only release](https://github.com/HarperZ9/buildlang/releases/tag/v2.11.2).
The archive `buildlang-v2.11.2-x86_64-unknown-linux-gnu.tar.gz` has SHA-256
`71e39df484b9668d71d6b62dea0f733c778581af02b30dd6d89b08b74438b8f4`.
Install its `buildc` as `$AGENT_TOOLS/BuildLang/bin/buildc`. The port pins the
compiler digest and runs `buildc Suite.bld -O 3 -o suite`.
The driver uses checked signed integers and byte indexing. The Index checker
with extra inputs verified 18,580 answers across 96 programs with zero failing launches.
