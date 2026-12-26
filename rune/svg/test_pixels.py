"""Check SVG filter planes against direct Gaussian convolution on both CPUs."""
from math import exp, ceil
from pathlib import Path
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
DRIVER = """
task {
  buf pixels[409600];
  buf header[12];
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
  proc main() {
    if read(0, header, 0, 12) != 12 { return 1; }
    var n = 0;
    var more = 1;
    while n < len(pixels) && more == 1 {
      let got = read(0, pixels, n, len(pixels) - n);
      if got == 0 { more = 0; }
      n = n + got;
    }
    let side = load32(header, 0);
    if side == 0 {
      if svg_premultiply(n) != 0 { return 1; }
    } else {
      n = svg_blur(side, load32(header, 4), from_bits32(u64(load32(header, 8))));
      if n == 0 { return 1; }
    }
    write(1, pixels, 0, n);
    return 0;
  }
}
"""


def reference(side, sigma):
    radius = ceil(3 * sigma)
    stride = side + 2 * radius
    plane = bytes((i * i + i * 27 + 73) % 256 for i in range(stride * stride))
    weights = [exp(-0.5 * (x / sigma) ** 2) for x in range(-radius, radius + 1)]
    norm = sum(weights) ** 2
    expected = []
    for y in range(side):
        for x in range(side):
            value = sum(a * b * plane[(y + j) * stride + x + i]
                        for i, a in enumerate(weights) for j, b in enumerate(weights))
            expected.append(round(value / norm))
    return pack("<IIf", side, radius, sigma) + plane, bytes(expected)


def check(command):
    def process(data, code=0):
        result = run(command, input=data, capture_output=True, timeout=10)
        assert result.returncode == code, result.stderr
        return result.stdout

    rgba = bytes(v for a in range(256) for c in range(256) for v in (c, 255 - c, 13, a))
    expected = bytes(v for a in range(256) for c in range(256)
                     for v in (13 * a // 255, (255 - c) * a // 255, c * a // 255, a))
    assert process(bytes(12) + rgba) == expected
    assert not process(bytes(15), 1)
    for side, sigma in ((9, 0.01), (12, 0.5), (13, 1), (11, 2.75), (7, 7.125), (1, 64)):
        data, expected = reference(side, sigma)
        actual = process(data)
        assert max(abs(a - b) for a, b in zip(actual, expected, strict=True)) <= 1
    for case in ((257, 1, 0.1), (1, 193, 1), (1, 2, 1), (1, 3, 0),
                 (1, 192, 65), (1, 3, float("nan"))):
        assert not process(pack("<IIf", *case), 1)


with TemporaryDirectory() as temp:
    source = Path(temp) / "pixels.kn"
    source.write_text(DRIVER)
    for arch, runner in TARGETS:
        program = source.with_suffix("." + arch)
        run([ROOT / "kern-cross", "build", source, "--io", "--target", arch,
             "--include", ROOT, "-o", program], check=True, timeout=30)
        check([*runner, program])
        print(arch, "65536 channel and alpha pairs, 6 convolutions and 7 refusals passed")
