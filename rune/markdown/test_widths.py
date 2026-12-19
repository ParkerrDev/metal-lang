"""Verify fixed-width layout against independent bounded bisection."""
from math import isclose
from pathlib import Path
from random import Random
from struct import pack, unpack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
HEADER = """
layout WidthInput { count:u32, available:u32, full:u32, mode:u32 }
layout Limits { natural:u32, low:u32 }
task {
  buf info: WidthInput[1];
  buf limits_: Limits[128];
  buf result[512];
"""
DRIVER = """
  proc main() {
    var steps = 0;
    while steps < 4096 {
      var n = 0;
      while n < 16 {
        let chunk_ = read(0, info, n, 16 - n);
        if chunk_ == 0 {
          if n == 0 { return 0; }
          fail("short header");
        }
        n = n + chunk_;
      }
      let count = info[0].count;
      if count <= 128 && count > 0 {
        var got = 0;
        while got < count * 8 {
          let add_ = read(0, limits_, got, count * 8 - got);
          if add_ == 0 { fail("short limits"); }
          got = got + add_;
        }
        var j = 0;
        while j < count {
          md_natural[j] = from_bits32(u64(limits_[j].natural));
          md_column_floor[j] = from_bits32(u64(limits_[j].low));
          j = j + 1;
        }
      }
      let room_ = from_bits32(u64(info[0].available));
      if info[0].full>=4 {
        let extent_ = md_fixed_table(count,room_,f32(1)/f32(2),info[0].full-4,info[0].mode);
        store32(result,0,i64(to_bits(extent_)));
        write(1,result,0,4);
      } else { md_auto_layout(count,room_,info[0].full,info[0].mode); }
      var i = 0;
      while i < count {
        store32(result, i * 4, i64(to_bits(md_width[i])));
        i = i + 1;
      }
      if count > 0 { write(1, result, 0, count * 4); }
      steps = steps + 1;
    }
    return 0;
  }
}
"""


def reference(high, low, room, full, mode):
    maximum, minimum = sum(high), sum(low)
    if maximum <= room:
        return [w * room / maximum for w in high] if full and maximum else high
    if minimum >= room:
        return low
    if not mode:
        return [a + (b-a)*(room-minimum)/(maximum-minimum) for a, b in zip(low, high)]
    left, right = 0, max(high)
    for _ in range(56):
        middle = (left+right)/2
        widths = [min(b, max(a, middle)) for a, b in zip(low, high)]
        if sum(widths) < room:
            left = middle
        else:
            right = middle
    return widths


def cases():
    yield [80, 120, 600], [40, 50, 60], 500, 0, 1
    yield [110, 96, 400], [110, 20, 20], 300, 0, 1
    yield [120, 80, 400], [120, 20, 20], 300, 0, 1
    for mode in (0, 1):
        yield [100, 300], [40, 60], 600, 1, mode
        yield [200, 400], [150, 200], 300, 0, mode
        yield [0, 0], [0, 0], 300, 1, mode
        yield [], [], 0, 0, mode
    rand = Random(732)
    for j in range(1600):
        low = [rand.randrange(481)/4 for _ in range(rand.choice((1, 2, 3, 5, 16, 128)))]
        high = [a + rand.randrange(1601)/4 for a in low]
        room = rand.choice((sum(low), sum(high), rand.random()*sum(high)*1.3))
        yield high, low, unpack("<f", pack("<f", room))[0], j % 2, j // 2 % 2


def packet(high, low, room, full, mode):
    return pack("<IfII", len(high), room, full, mode) + b"".join(
        pack("<ff", a, b) for a, b in zip(high, low))


def main():
    inputs = list(cases())
    data = b"".join(packet(*case) for case in inputs)
    expected = [w for case in inputs for w in reference(*case)]
    extents = {}
    for high, low, room, full, mode in inputs:
        data += packet(high, low, room, full+4, mode)
        cols = reference(high, low, max(0, room-1), full, mode)
        extents[len(expected)] = len(cols)
        expected.extend([1+sum(cols), *cols])
    bad = [packet([a], [b], c, d, e) for a, b, c, d, e in (
        (0, 1, 2, 0, 0), (1, -1, 2, 0, 0), (1, 0, -1, 0, 0),
        (1, 0, 2, 2, 0), (1, 0, 2, 0, 2), (float("nan"), 0, 1, 0, 0),
        (1, 0, float("inf"), 0, 0))]
    bad.extend((pack("<IfII", 129, 100, 1, 1),
                packet([3e38, 3e38], [1, 1], 8, 0, 1),
                packet([1e-20], [0], 1e30, 1, 0)))
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "widths.kn"
        src.write_text(HEADER + (HERE/"width_storage.kn").read_text()
                       + (HERE/"widths.kn").read_text() + DRIVER)
        for arch, runner in TARGETS:
            binary = src.with_suffix("." + arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io",
                 "-o", binary], check=True, timeout=30)
            output = run([*runner, binary], input=data, capture_output=True, timeout=10)
            assert output.returncode == 0, output.stderr
            actual = unpack(f"<{len(expected)}f", output.stdout)
            for i, (x, y) in enumerate(zip(actual, expected)):
                if i in extents:
                    # Check the exact binary32 sum independently of column tolerances.
                    y = 0.0
                    for col in (*actual[i+1:i+1+extents[i]], .5, .5):
                        y = unpack("<f", pack("<f", y+col))[0]
                    assert x == y, (arch, i, x, y)
                assert isclose(x, y, abs_tol=0.001, rel_tol=1e-6), (arch, i, x, y)
            for invalid in bad:
                result = run([*runner, binary], input=invalid, capture_output=True, timeout=5)
                assert result.returncode == 2 and not result.stdout, invalid
            print(arch, 2*len(inputs), "layouts", len(actual), "widths and extents", len(bad), "rejections")


if __name__ == "__main__":
    main()
