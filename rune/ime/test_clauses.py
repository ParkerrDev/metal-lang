"""Replay every pair of cursor and middle clause offsets for a mixed UTF-8 mark."""
from hashlib import sha256
from itertools import product
from pathlib import Path
from struct import pack
from subprocess import run
import sys
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from rune.harness import ROOT, TARGETS

DIGEST = "9bbbcf265cf17657da715a3ada7ead8abd6a09a91a8b8c265f78d64f17ea1aec"
DRIVER = """
task {
  buf im_input[53];
  buf im_parts[36];
  var im_count;
  buf reply[12];
include "rune/ime/clauses.kn"

  proc floor_offset(p) {
    if p >= 9 { return ime_floor(9,p,-1,-1,-1); }
    var back = -1;
    var prior = -1;
    if p > 0 { back = im_input[p-1]; }
    if p > 1 { prior = im_input[p-2]; }
    return ime_floor(9,p,im_input[p],back,prior);
  }

  proc next_case() {
    var i = 0;
    while i < len(im_input) {
      let n = read(0,im_input,i,len(im_input)-i);
      if n == 0 {
        if i != 0 { fail("short input"); }
        return 0;
      }
      i = i+n;
    }
    return 1;
  }

  proc main() {
    while next_case() == 1 {
      let a = floor_offset(load32(im_input,45));
      let b = floor_offset(load32(im_input,49));
      let index = ime_parts(9,a,b,3);
      var x = 0;
      var y = 0;
      if index > 0 {
        x = load32(im_parts,12*(index-1));
        y = load32(im_parts,12*(index-1)+4);
      } else {
        if a < b { x = a; y = b; }
        if b < a { x = b; y = a; }
      }
      store32(reply,0,x);
      store32(reply,4,y);
      store32(reply,8,im_count);
      write(1,reply,0,12);
      write(1,im_parts,0,im_count*12);
    }
    return 0;
  }
}
"""


def test_clauses():
    wire = bytearray()
    for x, y, target, a, b in product(range(11), range(11), range(2), range(11), range(11)):
        wire.extend("a日🙂x".encode())
        wire.extend(pack("<11I", 0, 1, 0, x, y, target, 4, 8, 1, a, b))
    with TemporaryDirectory() as tmp:
        source = Path(tmp) / "driver.kn"
        source.write_text((HERE / "cursor.kn").read_text() + DRIVER)
        for arch, runner in TARGETS:
            exe = Path(tmp) / arch
            run([ROOT/"kern-cross", "build", source, "--include", ROOT, "--io", "--target",
                 arch, "-o", exe], check=True, timeout=30)
            result = run([*runner, exe], input=wire, capture_output=True, check=True, timeout=30)
            assert sha256(result.stdout).hexdigest() == DIGEST
            print(arch, len(wire)//53, "Rune clause lists and targets passed")


if __name__ == "__main__":
    test_clauses()
