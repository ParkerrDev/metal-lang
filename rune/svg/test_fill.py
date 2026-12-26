"""Exercise scan conversion independently of the desktop and Cairo."""
from pathlib import Path
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HEADER = """
task {
  buf svg_ops[1048576];
  buf pixels[409600];
  buf svg_field[262144];
  var svg_used;
include "rune/svg/fill_storage.kn"
include "rune/svg/pixel_storage.kn"
include "rune/paint/blur_storage.kn"
  proc floor32(x: f32): f32 {
    let bias = f64(6755399441055744);
    let near = f32(f64(x) + bias - bias);
    if near > x { return near - f32(1); }
    return near;
  }
include "rune/paint/gaussian.kn"
include "rune/svg/pixels.kn"
include "rune/svg/fill.kn"
include "rune/svg/composite.kn"
  proc main() {
    svg_used = 0;
    var more = 1;
    while svg_used < len(svg_ops) && more == 1 {
      let n = read(0, svg_ops, svg_used, len(svg_ops) - svg_used);
      if n == 0 { more = 0; }
      svg_used = svg_used + n;
    }
    if svg_used < 8 { return 1; }
    let side = load32(svg_ops, 0);
    if side == 1 && svg_used == 12 {
      copybytes(pixels, 0, svg_ops, 8, 4);
      if svg_premultiply(4) != 0 { return 1; }
      write(1, pixels, 0, 4);
      return 0;
    }
    if side == 0 {
      let boundary = svg_filtered(8);
      if boundary < 80 { return 1; }
      write(1, svg_field, 0, 256);
    } else {
      sf_scale = f32(1);
      sf_dx = f32(0);
      sf_dy = f32(0);
      sf_left = f32(0);
      sf_top = f32(0);
      sf_right = f32(side);
      sf_bottom = f32(side);
      svg_fill(8, svg_used, side, load32(svg_ops, 4));
      write(1, pixels, 0, side * side);
    }
    return 0;
  }
}
"""


def vertex(verb, x=0, y=0):
    return pack("<I6f", ord(verb), 0, 0, 0, 0, x, y)


def path(*points):
    return b"".join(vertex("L" if i else "M", x, y) for i, (x, y) in enumerate(points))


def cases():
    yield pack("<II4B", 1, 0, 255, 0, 0, 128), bytes((0, 0, 128, 128))
    square = path((0, 0), (8, 0), (8, 8), (0, 8))
    inner = path((2, 2), (6, 2), (6, 6), (2, 6))
    reverse = path((2, 2), (2, 6), (6, 6), (6, 2))
    solid = bytes([255]) * 64
    hole = bytes(0 if 2 <= x < 6 and 2 <= y < 6 else 255 for y in range(8) for x in range(8))
    normal = pack("<II", 8, 0)
    even = pack("<II", 8, 1)
    yield normal + square, solid
    yield normal + square + inner, solid
    yield normal + square + vertex("Z") + reverse, hole
    yield even + square + inner, hole
    yield even + square + square, bytes(64)
    yield normal + path((-9, -9), (10, -9), (10, 10), (-9, 10)), solid
    yield normal + path((0, 0), (8, 0), (0, 8)), bytes(
        255 if x+y < 7 else 128 if x+y == 7 else 0 for y in range(8) for x in range(8))
    yield normal + path((.25, .5), (1.75, .5), (1.75, 1.5), (.25, 1.5)), bytes(
        96 if x < 2 and y < 2 else 0 for y in range(8) for x in range(8))
    yield normal + path((1, 3), (4, 3), (7, 3)), bytes(64)
    yield normal + vertex("M") + pack("<I6f", 67, 2, 0, 6, 0, 8, 0) + vertex("L", 8, 8) + vertex("L", 0, 8), solid

    # A half-covered foreground layer over opaque red. Negligible blur
    # makes the expected source-over values exact.
    mask = pack("<4d4I4d", 0, 0, 8, 8, 2, 0, 0xffffff, len(square), 0, 0, 8, 8) + square

    def layer(drawing, rgb, bounds=(0, 0, 8, 8), sigma=.01):
        return pack("<4I5d", 3, 0, rgb, len(drawing), *bounds, sigma) + drawing

    half = path((0, 0), (3.5, 0), (3.5, 8), (0, 8))
    yield mask + layer(square, 0xff0000) + layer(half, 0x0000ff), (
        bytes((255, 0, 0, 255))*3 + bytes((128, 0, 127, 255)) + bytes((0, 0, 255, 255))*4) * 8
    yield mask + layer(square, 0x112233, (1, 2, 3, 4)), b"".join(
        bytes((51, 34, 17, 255)) if 1 <= x < 4 and 2 <= y < 6 else bytes(4)
        for y in range(8) for x in range(8))
    arch = vertex("M", 0, 8) + pack("<I6f", 67, 0, 0, 8, 0, 8, 8)
    # Symmetric cubic. The independent integral of (8-y) dx is 38.4.
    yield normal + arch, "arch"
    for bad in (normal + vertex("L"), normal + square[:-1], normal + vertex("M", float("nan"), 0),
                normal + vertex("M") + vertex("T"), pack("<II", 641, 0) + square,
                mask, mask + layer(square, 0, sigma=65), mask + layer(square, 0)[:-1]):
        yield bad, None


def main():
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "fill.kn"
        src.write_text(HEADER)
        for arch, runner in TARGETS:
            exe = src.with_suffix("." + arch)
            run([ROOT / "kern-cross", "build", src, "--target", arch, "--io", "--include", ROOT,
                 "-o", exe], check=True, timeout=30)
            for i, (data, expected) in enumerate(cases(), 1):
                p = run([*runner, exe], input=data, capture_output=True, timeout=5)
                assert p.returncode == (2 if expected is None else 0), (arch, i, p.stderr)
                if expected == "arch":
                    assert abs(sum(p.stdout)/255 - 38.4) < .1, (sum(p.stdout)/255, list(p.stdout))
                    for offset in range(0, 64, 8):
                        row = p.stdout[offset:offset + 8]
                        assert row == row[::-1]
                else:
                    assert p.stdout == (expected or b""), (arch, i, p.stdout[:32])
            print(arch, i, "fill, compositing and refusal cases")


if __name__ == "__main__":
    main()
