# Sweat 1.1.2

[Language Index submission 1](https://github.com/ParkerrDev/language-index/pull/1) at f7e1936c496f7d34707decc68167f34fb68474f6 supplies the [port](../sweat.py).

Use the [MIT release](https://github.com/taserob/sweat-lang/releases/tag/v1.1.2).
The archive `sweat-1.1.2-linux-x86_64.tar.gz` has SHA-256
`3f86b7df436eff8bc18a6926e75dcaed9a79a6f4d75952c9308b9bea0f8f4e12`.
Unpack its top directory as `$AGENT_TOOLS/Sweat`. The port pins the digest of
`bin/sweat` and runs `sweat build suite.swt --release --strip -o suite`.
The driver uses checked signed integers. The Index checker with extra inputs
verified 18,580 answers across 96 programs with zero failing launches.
