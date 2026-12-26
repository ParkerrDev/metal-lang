"""Replay flattened subpaths, curve sampling and capacity boundaries."""
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import iter_unpack, pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
HEADER = """
task {
  buf svg_data[65536];
  buf svg_ops[112];
  buf svg_lines[1048576];
  var svg_size;
"""


def cases():
    yield "M0 0M1 2L3 4ZZh1", [(77, 1, 2), (76, 3, 4), (90, 1, 2), (77, 1, 2), (76, 2, 2)], 0
    yield "M3 4zM5 6z", [(77, 3, 4), (90, 3, 4), (77, 5, 6), (90, 5, 6)], 0
    yield "M1 1H4q6", [(77, 1, 1), (76, 4, 1)], 1
    yield "M0 0T0 0", [(77, 0, 0), (76, 0, 0)], 0
    yield "M0 0Q0 0 1 0", [(77, 0, 0), (76, 0.25, 0), (76, 1, 0)], 0
    yield "M0 0C0 0 0 0 1 0", [(77, 0, 0), (76, 0.125, 0), (76, 1, 0)], 0
    yield "M0 0zA0 1 0 1 1 1 1", [(77, 0, 0), (90, 0, 0), (77, 0, 0), (76, 1, 1)], 0


def paths():
    # The reference is a digest of streams independently reconstructed as
    # Rune Paths and checked for exact point equality against Path::from_svg.
    rand = Random(198)
    for j in range(128):
        x, y, w, h, a, b = [rand.randrange(-1000, 1001) for _ in range(6)]
        rotation = rand.randint(-359, 359)
        yield f"M{x} {y}A{w} {h} {rotation} {j%2} {j//2%2} {a} {b}"


def main():
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"flat.kn"
        parts = ("storage", "draw_storage", "number", "path", "angles", "arc", "flat", "flat_driver")
        src.write_text(HEADER + "".join((HERE/f"{part}.kn").read_text() for part in parts))
        for arch, runner in TARGETS:
            exe = src.with_suffix("."+arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", "-o", exe],
                check=True, timeout=30)

            def replay(text, status=0):
                p = run([*runner, exe], input=text.encode(), capture_output=True, timeout=5)
                assert p.returncode == status, (arch, text[:70], p.stderr)
                return p.stdout

            for text, expected, status in cases():
                assert replay(text, status) == b"".join(pack("<Iff", *row) for row in expected)
            digest = sha256()
            exact = 0
            for text in paths():
                result = replay(text)
                if text == "M147 222A16 -939 297 0 1 -752 -123":
                    # Local libm and the nearest binary64 sine differ by
                    # one ulp. Preserve explicit bounds on this ellipse.
                    special = list(iter_unpack("<Iff", result))
                    assert len(special) == 181 and special[-1] == (76, -752, -123)
                    assert abs(special[8][2]-421.721) < 0.0001
                else:
                    exact += 1
                    digest.update(result)
            assert exact == 127
            assert digest.hexdigest() == "d3d15f9532d47952f6331084c88ae300b39ba70a70aeca1f2678a76cc15eb38c", (arch, digest.hexdigest())
            assert len(replay("M0 0Q1e9 0 2 3")) == 257*12
            assert replay("M0 0"+"Q1e9 0 2 3"*350, 2) == b""
            print(arch, exact, "exact arc paths, rotated ellipse, subpaths and point limits")


if __name__ == "__main__":
    main()
