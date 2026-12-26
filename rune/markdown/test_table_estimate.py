"""Match Rune's zero-shaping Markdown table row estimates bit for bit."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

REFERENCE = "998bb2ea25e201ca5454db1a451704a274920837844777cf8ce24abf36f0d267"
HEADER = """
task {
  buf ar[65536];
  buf packet_[28];
"""
DRIVER = """
  proc receive(n) {
    var at = 0;
    while at < n {
      let got = read(0,packet_,at,n-at);
      if got == 0 { fail("short header"); }
      at = at+got;
    }
    return 0;
  }

  proc points(at):f32 {
    return from_bits32(u64(load32(packet_,at)));
  }

  proc row_height():f32 {
    receive(28);
    let cols = load32(packet_,0);
    if cols > 128 { fail("too many columns"); }
    let flags = load32(packet_,4);
    let size_ = points(8);
    let leading = points(12);
    let x = points(16);
    let y = points(20);
    let bottom = points(24);
    var lines = f32(1);
    var j = 0;
    while j < cols {
      receive(12);
      let n = load32(packet_,8);
      if n > len(ar) { fail("oversized cell"); }
      var at = 0;
      while at < n {
        let got = read(0,ar,at,n-at);
        if got == 0 { fail("short cell"); }
        at = at+got;
      }
      if utf8(ar,0,n) != n { fail("invalid text"); }
      var pad_ = f32(2)*x;
      if j == 0 && flags%2 == 1 { pad_ = x; }
      let value = md_cell_lines(0,n,points(0),points(4),pad_,size_,flags/4%2);
      if value > lines { lines = value; }
      j = j+1;
    }
    return md_row_estimate(lines,leading,y,flags/2%2,flags/8%2,bottom);
  }

  proc main() {
    receive(4);
    let count = load32(packet_,0);
    if count > 4096 { fail("too many rows"); }
    var i = 0;
    while i < count {
      let value = row_height();
      store32(packet_,0,i64(to_bits(value)));
      write(1,packet_,0,4);
      i = i+1;
    }
    return 0;
  }
}
"""


def cases():
    rng = Random(6310)
    texts = ("", "x", "word " * 31, "Q"*71, "a\nb\n", "\n\n", "a\tb",
             "雪だるま", "e\u0301", "🌿🌱", "مرحبا", "a\u00a0b", "a\rb", "a\vb",
             "foo/bar", "a\fb", "字"*219, "x"*65536)
    for flags in range(16):
        for i in range(128):
            cols = 1 if i < len(texts) else rng.choice((0, 1, 2, 4, 12, 128))
            font = rng.choice((12, 13.5, 14, 16, 22.4))
            yield pack("<II5f", cols, flags, font, font*1.55, rng.choice((0, 10, 12)),
                       rng.choice((0, 6, 7.5)), rng.choice((0, .5, 1)))
            for _ in range(cols):
                text = (texts[i] if i < len(texts) else rng.choice(texts[:-1])).encode()
                width = rng.choice((0, 1, 20, 32, 83.25, 120, 256))
                natural = 300 if i < len(texts) else rng.choice((0, width, 280))
                yield pack("<ffI", width, natural, len(text)) + text


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    payload = pack("<I", 2048) + b"".join(cases())
    reference = None
    if args.oracle:
        reference = check_output([args.oracle.resolve()], input=payload, timeout=15)
        assert len(reference) == 8192
        print("Rune", sha256(reference).hexdigest())
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "estimate.kn"
        src.write_text(HEADER + Path(__file__).with_name("table_estimate.kn").read_text() + DRIVER)
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("." + arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                actual = check_output([*runner, binary], input=payload, timeout=30)
                if reference is not None:
                    assert actual == reference, (arch, flags, "Rune mismatch")
                assert sha256(actual).hexdigest() == REFERENCE, (arch, flags)
                print(arch, flags, len(actual)//4, "row heights matched")


if __name__ == "__main__":
    main()
