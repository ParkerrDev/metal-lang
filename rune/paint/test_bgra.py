"""Check nested clips, sampled rounded rectangles and opaque BGRA blending."""

import struct
import subprocess
import sys
from pathlib import Path
from random import Random
from tempfile import TemporaryDirectory

sys.path.insert(0, str(Path(__file__).resolve().parents[2]))
from rune.harness import ROOT, TARGETS

FULL = (0, 0, 24, 20)
CENTERS = (32, 96, 160, 224)


def cases():
    # Exact sample thresholds and one unit on each side of every threshold.
    for center in CENTERS:
        for shift in (center - 1, center, center + 1):
            for line in (0, 1, 127, 256, 1536):
                for alpha in (1, 127, 254, 255):
                    yield (-384 + shift, shift, 4352 + shift, 3584 - shift, 1024,
                           line, 0xB1389900 + alpha, *FULL, *FULL)
    rng = Random(32451)
    for i in range(256):
        width, height = (rng.randrange(1, 8400) for _ in range(2))
        radius = rng.choice((0, 4096, rng.randrange(min(width, height) // 2 + 1)))
        line = rng.choice((0, 128, 256, 512, rng.randrange(1, 3920)))
        clips = [(rng.randrange(-6, 26), rng.randrange(-6, 24),
                  rng.randrange(33), rng.randrange(27)) for _ in range(2)]
        if i % 2:
            clips = [FULL, FULL]
        yield (rng.randrange(-1800, 5000), rng.randrange(-1800, 5000),
               width, height, radius, line, rng.getrandbits(32), *clips[0], *clips[1])


def inside(x, y, width, height, radius):
    if not (0 <= x < width and 0 <= y < height):
        return False
    dx = max(0, radius - min(x, width - x))
    dy = max(0, radius - min(y, height - y))
    return dx * dx + dy * dy <= radius * radius


def reference(index, row):
    x, y, w, h, r, line, rgba, x1, y1, w1, h1, x2, y2, w2, h2 = row
    x, y = x - line // 2, y - line // 2
    w, h = w + line, h + line
    r = min(r + line // 2, min(w, h) // 2)
    background = (index * 1221 % 16777216).to_bytes(3, "little")
    pixels = bytearray((background + b"\xff") * 480)
    source = (rgba >> 8).to_bytes(3, "little")
    for py in range(max(0, y1, y2), min(20, y1 + h1, y2 + h2)):
        for px in range(max(0, x1, x2), min(24, x1 + w1, x2 + w2)):
            count = 0
            for a in CENTERS:
                for b in CENTERS:
                    u, v = px * 256 + a - x, py * 256 + b - y
                    if not inside(u, v, w, h, r):
                        continue
                    if line and inside(u - line, v - line, w - 2 * line,
                                       h - 2 * line, max(0, r - line)):
                        continue
                    count += 1
            alpha = (count * (rgba & 255) + 8) // 16
            for channel, (fg, bg) in enumerate(zip(source, background)):
                value = (fg * alpha + bg * (255 - alpha) + 127) // 255
                pixels[(py * 24 + px) * 4 + channel] = value
    return pixels


def main():
    rows = list(cases())
    packet = b"".join(struct.pack("<6iI8i", *row) for row in rows)
    expected = b"".join(reference(i, row) for i, row in enumerate(rows))
    with TemporaryDirectory() as directory:
        source = Path(__file__).with_name("bgra_test.kn")
        for arch, runner in TARGETS:
            binary = Path(directory) / arch
            subprocess.run(
                [ROOT / "kern-cross", "build", source, "--target", arch,
                 "--opt", "--io", "--include", ROOT, "-o", binary],
                check=True, timeout=30,
            )
            output = subprocess.check_output([*runner, binary], input=packet, timeout=15)
            if len(output) != len(expected):
                raise AssertionError((arch, len(output), len(expected)))
            if output != expected:
                offset = next(i for i, pair in enumerate(zip(output, expected))
                              if pair[0] != pair[1])
                case, byte = divmod(offset, 1920)
                raise AssertionError((arch, rows[case], byte, output[offset], expected[offset]))
            print(arch, len(rows), "BGRA frames match scalar coverage and blending")


if __name__ == "__main__":
    main()
