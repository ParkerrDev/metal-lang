"""Compare Markdown row edges against Rune's variable-height overscan."""
from argparse import ArgumentParser
from pathlib import Path
from random import Random
from struct import pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS, programs

ENTRY = b"""
fn main(edge,pos,view) =
  if edge==2 { md_table_windowed(pos) } else { md_table_before(edge,pos,view) }
"""

DRIVER = """
task {
  buf frame[4096];
  proc main() {
    var i = 0;
    while i < 4096 {
      let got = read(0,frame,0,12);
      if got == 0 { return 0; }
      if got != 12 { fail("short frame"); }
      let view = load32(frame,0);
      let camera = load32(frame,4)-16777216;
      let count = load32(frame,8);
      if count > 512 { fail("too many rows"); }
      var n = 0;
      while n < count*4 {
        let part = read(0,frame,n,count*4-n);
        if part == 0 { fail("short rows"); }
        n = n+part;
      }
      var first = 0;
      var stop = 0;
      var pos = 0-camera;
      var j = 0;
      while j < count {
        stop = stop+md_table_before(1,pos,view);
        pos = pos+load32(frame,j*4);
        first = first+md_table_before(0,pos,view);
        j = j+1;
      }
      number(1,md_table_windowed(count));
      byte(1,32);
      number(1,first);
      byte(1,32);
      number(1,stop);
      byte(1,10);
      i = i+1;
    }
    return 0;
  }
}
"""


def cases():
    rng = Random(6310)
    for count in (1, 31, 32, 33, 34, 65, 180, 511):
        for view in (1, 640, 2208, 4096, 20352, 41088):
            heights = [2208 + 1408*rng.randrange(4) for _ in range(count)]
            for i in (0, count//2, count):
                edge = sum(heights[:i])
                for shift in (-1, 0, 1):
                    for camera in (edge + 2*view + shift, edge - 3*view + shift):
                        yield view, camera, heights


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    packet = bytearray()
    expected = []
    lines = []
    ranges = []
    for view, camera, heights in cases():
        count = len(heights)
        packet.extend(pack(f"<{3+count}I", view, camera+16777216, count, *heights))
        lines.append(" ".join(str(v/64) for v in (view, camera, *heights)))
        pos = first = end = 0
        for h in heights:
            end += pos < camera + 3*view
            pos += h
            first += pos <= camera - 2*view
        ranges.append(f"{first} {end}")
        expected.append(f"{int(count > 32)} {first} {end}")
    if args.oracle:
        reference = check_output([args.oracle.resolve()], input="\n".join(lines).encode(), timeout=10)
        assert reference.decode().splitlines() == ranges
    library = Path(__file__).with_name("table_window.kn")
    for program in programs(library, main=ENTRY):
        program.check("boundary", [((0, -200, 100), 1), ((1, 300, 100), 0),
                                   ((2, 32, 0), 0), ((2, 33, 0), 1)])
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"window.kn"
        src.write_text(library.read_text() + DRIVER)
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("." + arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                result = check_output([*runner, binary], input=packet, timeout=10)
                assert result.decode().splitlines() == expected, (arch, flags)
                print(arch, flags, len(lines), "table windows matched")


if __name__ == "__main__":
    main()
