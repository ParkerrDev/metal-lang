"""Exact A8 captures from Rune 6310d14246e7 clip_alpha_stops on Intel RPL-S."""

import struct

from .packing import STOP_BIAS as B
from .scene import HEADER, pack
from .scenes import ZERO, _paint, _scene
from .test_coverage import execute

FRAME = (9261087, 12563557)
LOCAL = (5291565, 8102717)
ROW = (0, 0, 17, 1)
FRAME_ALPHA = "52676a6d6f706c59463e3e3e4a545e644a"
LOCAL_ALPHA = "8bc3eab8874f423b3b3a37342f4e8fad77"
FOUR_EDGES = (
    "0c262b2c2d2d2b241c1919191e2226250b1c262728292a28211a1717171b1f232519"
    "181e1f1f20201f1a1412121215181b1d15141a1a1b1c1c1b16110f0f0f1215171912"
    "1b2223242525241e17151414181c1f2118242e2f30313230281f1c1b1b21252a2c21"
    "242d2e3031312f271f1b1b1b2025292c20202b2c2d2f2f2d251d1a1a1a1f23282a1c"
    "0c2428292a2b29221b1818181c2024230b"
)


def rgba(alpha):
    return b"".join(bytes((0, 0, 0, a)) for a in bytes.fromhex(alpha))


def cases():
    ink = _paint(0, ROW, fill=(0, 0, 0, 1), border=ZERO, clip=ROW)
    soft = dict(ink, fade=[B + 19, 0, B + 13, 0], fade_origin=[-2, 0, 18, 1])
    layer = dict(soft, params=[0, 8, 0, 9], fill=[*LOCAL, 0, 1])
    end = _paint(9, ZERO, fill=ZERO, border=ZERO)
    sibling = dict(soft, rect=[0, 1, 17, 1], clip=[0, 1, 17, 2])
    yield _scene(layer, ink, end, sibling, size=(17, 2)), LOCAL_ALPHA + FRAME_ALPHA
    yield _scene(dict(layer, fade=ZERO), soft, end, size=(17, 1)), FRAME_ALPHA
    box = dict(
        ink, rect=[-2, -2, 21, 13], clip=[0, 0, 17, 9], clip_radii=[2] * 4,
        fade=[B + 19, B + 7, B + 13, B + 10], fade_origin=[-2, -1, 18, 10],
    )
    yield _scene(box, size=(17, 9)), FOUR_EDGES


def stop_checks(cmd, paged=False):
    for i, (scene, alpha) in enumerate(cases()):
        if paged:
            scene["pages"] = [dict(width=1, height=1, data=bytes(4))]
        packet = pack(dict(scene, fade_stops=FRAME), cpu=False)
        assert packet[:4] == (b"KRI7" if paged else b"KRI6")
        execute(cmd, packet, rgba(alpha), ("stop curve", i))


def invalid_stops():
    scene, _ = next(cases())
    packet = pack(dict(scene, fade_stops=FRAME), cpu=False)
    start = HEADER.size + 1
    yield packet[:start + 7]
    for offset, fmt, value in (
        (0, "I", 1 << 24), (4, "I", 0xffffff),
        (48, "f", -1), (52, "f", 1.5), (48, "f", float("nan")),
        (52, "f", 1 << 24), (60, "f", 1.25),
    ):
        copy = bytearray(packet)
        struct.pack_into("<" + fmt, copy, start + offset, value)
        yield copy
    for words in ((0,), (True, 1), (0, -1), (0, 0xffffff), (0, 1.5), FRAME):
        try:
            pack(dict(scene, fade_stops=words), cpu=words == FRAME)
        except ValueError:
            continue
        raise AssertionError(("accepted invalid curve", words))
