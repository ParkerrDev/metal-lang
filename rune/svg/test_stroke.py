"""Round-line, closed-path, coverage and refusal checks on both CPUs."""
from pathlib import Path
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

SOURCE = """
task {
  buf svg_ops[65536];
  buf pixels[409600];
  buf head_[12];
  var svg_used;
include "rune/svg/fill_storage.kn"
include "rune/svg/stroke_storage.kn"
  proc floor32(x: f32): f32 {
    let bias = f64(6755399441055744);
    let near = f32(f64(x) + bias - bias);
    if near > x { return near - f32(1); }
    return near;
  }
include "rune/svg/fill.kn"
include "rune/svg/stroke.kn"
  proc main() {
    if read(0, head_, 0, 12) != 12 { return 1; }
    let side = load32(head_, 0);
    let view_ = from_bits32(u64(load32(head_, 4)));
    let width_ = from_bits32(u64(load32(head_, 8)));
    svg_used = 0;
    var more = 1;
    while svg_used < len(svg_ops) && more == 1 {
      let n = read(0, svg_ops, svg_used, len(svg_ops) - svg_used);
      if n == 0 { more = 0; }
      svg_used = svg_used + n;
    }
    if width_ == f32(0) {
      sf_scale = f32(1);
      sf_right = f32(side);
      sf_bottom = f32(side);
      svg_fill(0, svg_used, side, 0);
    } else { svg_stroke(side, view_, width_); }
    write(1, pixels, 0, side * side);
    return 0;
  }
}
"""


def vertex(op, x=0, y=0):
    return pack("<I6f", ord(op), 0, 0, 0, 0, x, y)


def check(command):
    def render(path, width=2, side=8, view=8, bad=False):
        data = pack("<Iff", side, view, width) + path
        p = run(command, input=data, capture_output=True, timeout=5)
        assert p.returncode == (2 if bad else 0), (command, p.stderr)
        assert len(p.stdout) == (0 if bad else side*side)
        return p.stdout

    line = vertex("M", 2, 4) + vertex("L", 6, 4)
    expected = bytes(24) + bytes([0, 202, 255, 255, 255, 255, 202, 0])*2 + bytes(24)
    assert render(line) == expected
    assert render(vertex("M", 6, 4) + vertex("L", 2, 4)) == expected
    assert render(vertex("M", 4.5, 4.5) + vertex("L", 4.5, 4.5), 1) == bytes(36) + b"\xff" + bytes(27)
    assert render(vertex("M", 4, 4)) == bytes(64)
    assert render(vertex("M", -2, 4) + vertex("L", 10, 4)) == bytes(24) + bytes([255])*16 + bytes(24)
    # Reversing a closed contour or drawing it twice must preserve the union.
    a, b, c = (2, 2), (6, 2), (6, 6)
    path = vertex("M", *a) + vertex("L", *b) + vertex("L", *c)
    closed = path + vertex("Z")
    mask = render(closed)
    assert mask == render(path + vertex("L", *a)) == render(closed*2)
    assert mask == render(vertex("M", *a) + vertex("L", *c) + vertex("L", *b) + vertex("Z"))
    assert mask[36] > 200 and render(path)[36] == 0
    assert 1900 < sum(render(closed, 0)) < 2200
    # A horizontal hairline with two independent subpaths has no implicit bridge.
    thin = vertex("M", 1.5, 1.5) + vertex("L", 6.5, 1.5)
    thin += vertex("M", 1.5, 6.5) + vertex("L", 6.5, 6.5)
    row = bytes([0, 64, 128, 128, 128, 128, 64, 0])
    assert render(thin, .5) == bytes(8) + row + bytes(32) + row + bytes(8)
    curve = vertex("M", 1, 6) + pack("<I6f", 67, 1, 1, 7, 1, 7, 6)
    reverse = vertex("M", 7, 6) + pack("<I6f", 67, 7, 1, 1, 1, 1, 6)
    assert render(curve, 1.65, side=32) == render(reverse, 1.65, side=32)
    assert sum(render(curve, .75)) > 1000
    assert render(curve, 1.65, side=32)[31*32+16] == 0
    for bad in (b"", line[:-1], vertex("L"), line + vertex("T"), vertex("M", float("nan"), 1)):
        render(bad, bad=True)
    for side, view, width in ((0, 8, 2), (641, 8, 2), (8, 0, 2), (8, 8, -1), (8, 8, float("inf"))):
        render(line, width, side, view, True)


def main():
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "stroke.kn"
        src.write_text(SOURCE)
        for arch, runner in TARGETS:
            exe = src.with_suffix("." + arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", "--include", ROOT,
                 "-o", exe], check=True, timeout=30)
            check([*runner, exe])
            print(arch, "round stroke masks, hairlines, curves, winding, clipping and refusals")


if __name__ == "__main__":
    main()
