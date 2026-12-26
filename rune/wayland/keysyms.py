"""Pack canonical key names at build time. The client reads fixed 64-byte records."""

import ctypes
from itertools import chain
from struct import pack


def bank():
    xkb = ctypes.CDLL("libxkbcommon.so.0")
    name = ctypes.create_string_buffer(128)
    rows = {}
    for key in chain(range(65536), range(0x1008ff00, 0x10090000)):
        n = xkb.xkb_keysym_get_name(key, name, len(name))
        if n <= 0 or name.value.startswith(b"0x"):
            continue
        if n > 48:
            raise ValueError(name.value)
        for token in (name.value, hex(key).encode("ascii")):
            rows[token] = pack("<4I48s", key, xkb.xkb_keysym_to_utf32(key),
                               xkb.xkb_keysym_to_upper(key), len(token), token)
    data = b"".join(rows[k] for k in sorted(rows))
    if len(data) > 262144:
        raise ValueError("keysym bank full")
    return data
