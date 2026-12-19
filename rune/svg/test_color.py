"""Independent color packets for gradients, alpha masks and viewport fitting."""
from pathlib import Path
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

SOURCE = """
task {
  buf svg_ops[65536];
  buf svg_color[1638400];
  buf pixels[409600];
  var svg_used;
include "rune/svg/fill_storage.kn"
  proc floor32(x: f32): f32 {
    let bias = f64(6755399441055744);
    let near = f32(f64(x) + bias - bias);
    if near > x { return near - f32(1); }
    return near;
  }
include "rune/svg/fill.kn"
include "rune/svg/color.kn"
  proc main() {
    var more = 1;
    svg_used = 0;
    while more == 1 && svg_used < len(svg_ops) {
      let got = read(0, svg_ops, svg_used, len(svg_ops) - svg_used);
      if got == 0 { more = 0; }
      svg_used = svg_used + got;
    }
    svg_render(4, 4, 2);
    write(1, svg_color, 0, 64);
    return 0;
  }
}
"""


def rect(x, y, w, h):
    return b"".join(pack("<I6f", verb, 0, 0, 0, 0, u, v) for verb, u, v in
                    ((77, x, y), (76, x+w, y), (76, x+w, y+h), (76, x, y+h)))


def cases():
    view = pack("<4d", 0, 0, 4, 4)
    path = rect(0, 0, 4, 4)
    red = bytes((0, 0, 255, 255))
    blue = bytes((255, 0, 0, 255))
    blank = bytes(4)
    solid = pack("<4I", 0, 0, 0xff0000, len(path))
    yield view + solid + path, red * 16
    yield pack("<4d", -1, 2, 4, 2) + solid + rect(-1, 2, 4, 2), blank*4 + red*8 + blank*4
    yield pack("<4d", 0, 0, 2, 4) + solid + rect(0, 0, 2, 4), (blank + red*2 + blank)*4
    top = pack("<4I", 0, 0, 255, len(path)) + rect(0, 0, 1.5, 4)
    yield view + solid + path + top, (blue + bytes((128, 0, 127, 255)) + red*2)*4

    def gradient(ends, stops):
        return (view + pack("<4I4d", 1, 0, len(stops), len(path), *ends)
                + b"".join(pack("<dI", offset, color) for offset, color in stops) + path)

    stops = [(0, 0xff0000), (1, 255)]
    ramp = [bytes((v, 0, 255-v, 255)) for v in (32, 96, 159, 223)]
    yield gradient((0, 0, 4, 0), stops), b"".join(ramp)*4
    yield gradient((0, 4, 0, 0), stops), b"".join(color*4 for color in reversed(ramp))
    yield gradient((0, 0, 0, 0), stops), blue*16
    yield gradient((0, 0, 4, 0), [(0, 0xff0000), (.5, 0xff0000), (.5, 255), (1, 255)]), (red*2+blue*2)*4
    mask = view + pack("<4I4d", 2, 0, 0xffffff, len(path), 0, 0, 4, 4) + path
    yield mask + (red + blue)*2, (red + bytes((64, 0, 191, 255, 191, 0, 64, 255)) + blue)*4
    yield mask + bytes((30, 20, 10, 42))*4, bytes((30, 20, 10, 42))*16
    for bad in (view, view + solid + path[:-1], view + solid + path + b"x", mask + red*3,
                view + pack("<4I", 1, 0, 9999, len(path)) + path, bytes(32)+solid+path,
                view + pack("<4I", 3, 0, 0, len(path)) + path, pack("<4d", 0, 0, 1, float("nan")) + solid + path):
        yield bad, None


def main():
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "color.kn"
        src.write_text(SOURCE)
        for arch, runner in TARGETS:
            exe = src.with_suffix("." + arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", "--include", ROOT,
                 "-o", exe], check=True, timeout=30)
            for i, (data, expected) in enumerate(cases(), 1):
                p = run([*runner, exe], input=data, capture_output=True, timeout=5)
                assert p.returncode == (2 if expected is None else 0), (arch, i, p.stderr)
                assert p.stdout == (expected or b""), (arch, i, p.stdout[:16])
            print(arch, i, "color icon and invalid packet cases")


if __name__ == "__main__":
    main()
