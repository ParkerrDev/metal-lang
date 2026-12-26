"""Compare every nonempty range and isolate arrangement on seven bytes to Rune."""
from argparse import ArgumentParser
from hashlib import sha256
from itertools import combinations, product
import json
from pathlib import Path
from struct import pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

REFERENCE = "1cfd96ab9e0b754f002c04de99403f0eec20c1e5bcb137299ad1417b816de979"
HEADER = """
task {
  buf ar[8];
  buf rf[8];
  buf packet_[8];
"""
DRIVER = """
  proc main() {
    let stop = put(ar,1,"abcdefg");
    var batch = 0;
    while batch < 2187 {
      var p = 1;
      while p < stop {
        let n = read(0,rf,p,stop-p);
        if n==0 {
          if p==1 { return 0; }
          fail("partial isolate row");
        }
        p = p+n;
      }
      let size_ = md_project(1,stop-1);
      if size_==0 { fail("expected at least one isolate"); }
      write(1,md_marked,0,size_);
      var a = 0;
      while a<stop-1 {
        var b = a+1;
        while b<stop {
          md_mark_range(1,a,b);
          store32(packet_,0,md_mark_start);
          store32(packet_,4,md_mark_end);
          write(1,packet_,0,8);
          b = b+1;
        }
        a = a+1;
      }
      batch = batch+1;
    }
    return 0;
  }
}
"""


def cases():
    # An address label equal to its destination is a Rune LTR unit.
    text = "abcdefg"
    ranges = list(combinations(range(len(text)+1), 2))
    for kinds in product((0, 128, 192), repeat=len(text)):
        if 192 not in kinds or kinds[0] == 128:
            continue
        if any(a == 0 and b == 128 for a, b in zip(kinds, kinds[1:])):
            continue
        links = []
        for a, kind in enumerate(kinds):
            if kind == 192:
                b = a+1
                while b < len(kinds) and kinds[b] == 128:
                    b += 1
                links.append((a, b, text[a:b]))
        yield bytes(kinds), json.dumps(((text, [], links), ranges))


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    packets, lines = zip(*cases(), strict=True)
    payload = b"".join(packets)
    reference = None
    if args.oracle:
        output = check_output([args.oracle.resolve()], input="\n".join(lines).encode(), timeout=15)
        rows = [json.loads(line) for line in output.splitlines()]
        assert len(rows) == len(lines)
        reference = b"".join(text.encode()+b"".join(pack("<II", *r) for r in ranges)
                             for text, ranges in rows)
        print("Rune", sha256(reference).hexdigest())
    here = Path(__file__).parent
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "project.kn"
        src.write_text(HEADER + (here/"isolate_storage.kn").read_text()
                       + (here/"isolate.kn").read_text() + DRIVER)
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("." + arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                actual = check_output([*runner, binary], input=payload, timeout=30)
                if reference is not None:
                    assert actual == reference, (arch, flags, "Rune mismatch")
                assert sha256(actual).hexdigest() == REFERENCE, (arch, flags)
                print(arch, flags, len(lines), "isolate arrangements matched")


if __name__ == "__main__":
    main()
