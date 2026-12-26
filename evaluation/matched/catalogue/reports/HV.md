# HV

Use [hvc 0.1.0](https://github.com/hlangdev/hv-lang/releases/tag/v0.1.0) from
`hv-0.1.0-linux-x86_64.tar.gz` (SHA256
`723a878d6d7c8d08e1616b437d76c811cd68373a1299e01440eafb2c5ff464dc`).
Keep the package's bin and share directories together under HV. The H entry supplies
hlc and the standard library, version 0.5.3 for edition 15. Linking needs cc.

HV and H share their kernel and dispatch generator. HV uses the standard environment API
inside the Target and formats each answer into a stack buffer. The build uses
`hvc build -O3` with its strict default policy. Startup includes the supervisor, worker and
isolation steps. The memory metric follows the launched process and does not add up the
resident memory of both processes.
