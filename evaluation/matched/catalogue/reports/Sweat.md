# Sweat 1.2.1

[Language Index PR 6](https://github.com/ParkerrDev/language-index/pull/6) at 1eaae0ec3d724f04d360c267c0ff7d358652b8d5 supplies the [port](../sweat.py).

Use the [MIT release](https://github.com/taserob/sweat-lang/releases/tag/v1.2.1).
The archive `sweat-1.2.1-linux-x86_64.tar.gz` is listed in the signed `sweat-1.2.1.sha256`.
Unpack its top directory as `$AGENT_TOOLS/Sweat`. The port pins the digest of
`bin/sweat` and runs `sweat build suite.swt --release --strip -o suite`.
The driver uses checked signed integers. The Index checker with extra inputs
verified 18,580 answers across 96 programs with zero failing launches.
