# Sweat 1.1.5

[Language Index submission 1](https://github.com/ParkerrDev/language-index/pull/1) at f7e1936c496f7d34707decc68167f34fb68474f6 supplies the [port](../sweat.py).

Use the [MIT release](https://github.com/taserob/sweat-lang/releases/tag/v1.1.5).
The archive `sweat-1.1.5-linux-x86_64.tar.gz` has SHA-256
`3ccc5c50a2a8d2cf9ac50eb63434b84fd2376b8d30aef3b238882f8cd1939d89`.
Unpack its top directory as `$AGENT_TOOLS/Sweat`. The port pins the digest of
`bin/sweat` and runs `sweat build suite.swt --release --strip -o suite`.
The driver uses checked signed integers. The Index checker with extra inputs
verified 18,580 answers across 96 programs with zero failing launches.
