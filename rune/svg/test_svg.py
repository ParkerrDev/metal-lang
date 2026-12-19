"""Replay SVG path events and check cubic geometry on both CPUs."""
from itertools import product
from math import cos, sin, tan, pi, isclose, radians
from pathlib import Path
from struct import pack, iter_unpack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent


def build(tmp, arch, draw):
    source = Path(tmp) / ("draw.kn" if draw else "parse.kn")
    program = source.with_suffix("." + arch)
    parts = ["storage", "number", "path"]
    if draw:
        parts[1:1] = ["draw_storage"]
        parts.extend(("angles", "arc", "draw", "draw_driver"))
        header = "task { buf svg_data[65536]; buf svg_ops[1048576];\n"
    else:
        parts.append("driver")
        header = "task { buf svg_data[65536]; buf scratch_[32];\n"
    source.write_text(header + "".join((HERE / f"{part}.kn").read_text() for part in parts))
    run([ROOT / "kern-cross", "build", source, "--target", arch, "--io", "-o", program],
        check=True, timeout=30)
    return program


def event(c, *args):
    return c.encode() + pack(f"<{len(args)}f", *args)


def parser_cases():
    m = event("M", 2, 4)
    yield "", b"", 0
    yield " \r\n\t\f ", b"", 0
    yield "m2 4 1,2 3 4z l2 1", m+event("L", 3, 6)+event("L", 6, 10)+b"Z"+event("L", 4, 5), 0
    yield "M2.0.4e1H4v+1", m+event("L", 4, 4)+event("L", 4, 5), 0
    yield "M2 4ZzT6 8", m+b"ZZ"+event("Q", 2, 4, 6, 8), 0
    yield "M2 4a1 2 0 011 2", m+event("A", 1, 2, 0, 0, 1, 3, 6), 0
    yield "M2 4A0 3 4 1 0 2 4", m+event("L", 2, 4), 0
    yield "M2 4a2 3 4 1 0 0 0", m, 0
    yield "M2 4L5 6e-", m+event("L", 5, 6), 1
    yield "M2 4L5 6,,7 8", m+event("L", 5, 6)+event("L", 7, 8), 0
    yield "M" + "0"*65532 + "2 4", m, 0
    yield "M2 4" + "z"*65532, m + b"Z"*65532, 0
    for source in ("1", "L1 2", "Z", "M", "M,0 0", "m.e0 1", "M1e39 0"):
        yield source, b"", 1
    for suffix in ("?", "L0", "0", "H2e39", "l1e9999999999 1", "a1 2 3 2 0 4 5",
                   "a1 2 3 0.0 4 5", "q1,2,3", "s1 2", "c4 2 3 1 5", "t-"):
        yield "M2 4 "+suffix, m, 1
    for x, y in product((-12, 0, 13), (-7, 2, 11)):
        place = f"M{x} {y}"
        start = event("M", x, y)
        yield place+"C1 2 3 4 5 6s1 2 3 4", (
            start+event("C", 1, 2, 3, 4, 5, 6)+event("C", 7, 8, 6, 8, 8, 10)), 0
        yield place+"q1 2 3 4t2 3", (
            start+event("Q", x+1, y+2, x+3, y+4)+event("Q", x+5, y+6, x+5, y+7)), 0
        yield place+"s0 1 2 3T4 5", (
            start+event("C", x, y, x, y+1, x+2, y+3)+event("Q", x+2, y+3, 4, 5)), 0
        yield place+"h3V4H5v-6", (
            start+event("L", x+3, y)+event("L", x+3, 4)+event("L", 5, 4)+event("L", 5, -2)), 0


def arcs():
    # Points generated from a known center and axes. The implementation
    # instead has to recover that center from the endpoints and flags.
    for rotation, sweep, span, rx, ry in product((0, 31, 90, -47), (-1, 1), (45, 133, 225, 309),
                                                (4, 17), (7, 12)):
        phi = radians(rotation)
        start = radians(13)
        turn = sweep*radians(span)
        steps = 1 + span//90
        delta = turn/steps
        k = 4*tan(delta/4)/3

        def at(t, tangent=0):
            x, y = rx*(cos(t)-tangent*sin(t)), ry*(sin(t)+tangent*cos(t))
            return 2+x*cos(phi)-y*sin(phi), -3+x*sin(phi)+y*cos(phi)

        a, b = at(start), at(start+turn)
        source = f"M{a[0]} {a[1]}A{rx} {ry} {rotation} {int(span>180)} {int(sweep>0)} {b[0]} {b[1]}"
        expected = []
        for j in range(steps):
            t = start+j*delta
            expected.append((*at(t, k), *at(t+delta, -k), *at(t+delta)))
        yield source, expected
    yield "M0 0 A1 1 0 0 1 20 0", [(0, -5.5228475, 4.4771525, -10, 10, -10),
                                    (15.5228475, -10, 20, -5.5228475, 20, 0)]
    yield "M0 0q3 6 9 3", [(2, 4, 5, 5, 9, 3)]


def main():
    with TemporaryDirectory() as tmp:
        for arch, runner in TARGETS:
            parser = build(tmp, arch, False)
            for count, (source, expected, status) in enumerate(parser_cases(), 1):
                p = run([*runner, parser], input=source.encode(), capture_output=True, timeout=5)
                assert (p.returncode, p.stdout, p.stderr) == (status, expected, b""), (arch, source[:80], p.stdout[:80], p.stderr)
            drawing = build(tmp, arch, True)
            for samples, (source, expected) in enumerate(arcs(), 1):
                data = run([*runner, drawing], input=source.encode(), capture_output=True, check=True, timeout=5)
                first, *curves = iter_unpack("<I6f", data.stdout)
                assert first[0] == 77 and len(curves) == len(expected), (arch, source, curves)
                for (c, *points), reference in zip(curves, expected):
                    assert c == 67 and all(isclose(a, b, abs_tol=0.0001) for a, b in zip(points, reference)), (
                        arch, source, points, reference)
            overflow = run([*runner, drawing], input=b"M0 0"+b"Z"*65532, capture_output=True, timeout=5)
            assert overflow.returncode == 2 and b"buffer full" in overflow.stderr and not overflow.stdout
            print(arch, count, "SVG paths,", samples, "curves and one capacity rejection")


if __name__ == "__main__":
    main()
