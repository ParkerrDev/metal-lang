"""Compare neutral hover opacity against Rune frames and the cubic curve."""
from argparse import ArgumentParser
from itertools import product
from json import dumps, loads
from pathlib import Path
from struct import iter_unpack, pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

DRIVER = """
  proc main() {
    var i_ = 0;
    while i_ < 65536 {
      var at_ = 0;
      while at_ < 8 {
        let n_ = read(0,block_,at_,8-at_);
        if n_ == 0 {
          if at_ == 0 { return 0; }
          fail("short hover input");
        }
        at_ = at_+n_;
      }
      let opacity_ = md_hover_alpha(load32(block_,0),load32(block_,4));
      store64(block_,0,to_bits(opacity_));
      write(1,block_,0,8);
      i_ = i_+1;
    }
    return 0;
  }
}
"""


def reference(oracle):
    # Rune 6310d14246e7, full opacity followed by 100 one-ms exit frames.
    if oracle:
        moves = [[20, 50, .016]] + [[20, 90, .001]]*100
        req = ["|A|B|\n|-|-|\n|one|two|\n", 400, True, False, 0xff0000ff,
               False, True, [10, 6, 10, 6], moves]
        raw = check_output([oracle], input=(dumps(req)+"\n").encode(), timeout=10)
        frames = loads(raw)
        assert len(frames) == 101 and all(len(row) <= 1 for row in frames)
        return bytes(round(row[0][1]*255) if row else 0 for row in frames)
    return bytes.fromhex(Path(__file__).with_name("table_hover.hex").read_text())


def cases():
    for ms, alpha in product(range(101), range(256)):
        lo, hi = 0., 1.
        for _ in range(24):
            t = (lo+hi)/2
            if t*t*(174-74*t)/100 < ms/100:
                lo = t
            else:
                hi = t
        yield 100000-ms*1000, alpha, alpha if ms == 0 else (1-hi*hi*(3-2*hi))*alpha


def main():
    parser = ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    recorded = reference(parser.parse_args().oracle)
    assert recorded == reference(None)
    rows = list(cases())
    payload = b"".join(pack("<II", t, a) for t, a, _ in rows)
    source = Path(__file__).with_name("table_hover.kn").read_text()
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"hover.kn"
        src.write_text("task {\n  buf block_[8];\n"+source+DRIVER)
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("." + arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                raw = check_output([*runner, binary], input=payload, timeout=30)
                values = [value for value, in iter_unpack("<d", raw)]
                assert values == [expected for _, _, expected in rows]
                assert bytes(round(a) for a in values[255::256]) == recorded
                print(arch, flags, len(rows), "opacity values and", len(recorded), "Rune frames")


if __name__ == "__main__":
    main()
