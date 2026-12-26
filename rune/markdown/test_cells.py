"""Check grapheme width policy and every ICU4X 2.3.0 width class."""
from hashlib import sha256
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
# One byte per code point, including class zero for the surrogate range.
ICU = "e692e8f0945cb19c89d1a20139211df4e6548817007c9e703a065d13ea590cd1"
DRIVER = """
  proc main() {
    var first=0;
    while first<1114112 {
      var i=0;
      while i<len(result_bytes) {
        result_bytes[i]=md_cell_class(first+i);
        i=i+1;
      }
      write(1,result_bytes,0,len(result_bytes));
      first=first+len(result_bytes);
    }
    return 0;
  }
}
"""


def main():
    rules = (HERE / "cell_width.kn").read_text()
    lookup = (HERE / "cell_scan.kn").read_text().split("  # One complete")[0]
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "cells.kn"
        src.write_text(rules + "\nfn main(k,r,v) = md_cell_count(k,r,v)\n")
        run([ROOT / "kern", "check", src, "--spec", HERE / "cell_width.spec.kn"], check=True)
        src.write_text(rules.split("# A regional pair")[0] +
                       "task { buf result_bytes[4096];\n" + lookup + DRIVER)
        for arch, runner in TARGETS:
            binary = src.with_suffix(f".{arch}")
            run([ROOT / "kern-cross", "build", src, "--target", arch, "--io", "-o", binary],
                check=True, timeout=30)
            result = run([*runner, binary], capture_output=True, check=True, timeout=15)
            assert not result.stderr and sha256(result.stdout).hexdigest() == ICU, arch
            print(arch, len(result.stdout), "width classes matched ICU4X")


if __name__ == "__main__":
    main()
