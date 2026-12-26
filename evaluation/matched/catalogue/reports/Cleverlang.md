# CleverLang

The [official Linux package](https://pkg.cleverlang.org/releases/clever-0.4.2-linux-x86_64.tar.gz)
is version 0.4.2. Its SHA256 is
`82b28b7fae7463f1cb8c0c39a6be0add281a404849df7d1221b2d78c9f387ec8`.
The version pin names the release tag. The toolchain manifest identifies its own build as
`356a17f5+dirty` with cleverc `e725e96`. The executable digest in the port identifies exactly
which binary ran. The 0.4.3 tag exists, but the Linux package endpoint returned 404.

Unpack the release under `Cleverlang`, with `bin`, `lib` and `toolchain.toml` together.
Build the dependency-free package with `clever build --release --no-lock`. The driver
reads the selector at argument zero and passes a borrowed byte buffer to each string kernel.
The kernels use checked I64 arithmetic, checked index conversions and a fixed array.
`partial fun` allows the same while loops without supplying termination proofs.
