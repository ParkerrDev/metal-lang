"""Check Rune's large-table body row selection independently by sorting."""
from pathlib import Path
from random import Random
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
HEADER = """
layout Sample { rows:u32, cols:u32, streaming:u32, unfinished:u32 }
layout Cell { line:u32, column:u32, size_:u32 }
task {
  buf info: Sample[1];
  buf entry: Cell[1];
"""
DRIVER = """
  proc main() {
    if read(0, info, 0, 16) != 16 { fail("short header"); }
    let rows_ = info[0].rows;
    md_sample_begin(rows_, info[0].cols, info[0].streaming, info[0].unfinished);
    var consumed = 0;
    while consumed <= 8388608 {
      var n = read(0, entry, 0, 12);
      if n == 0 {
        md_sample_end();
        if rows_ > 0 { write(1, md_selected, 0, rows_); }
        return 0;
      }
      while n < 12 {
        let got = read(0, entry, n, 12 - n);
        if got == 0 { fail("short sample"); }
        n = n + got;
      }
      md_sample_cell(entry[0].line, entry[0].column, entry[0].size_);
      consumed = consumed + 1;
    }
    fail("too many cells");
  }
}
"""


def cases():
    rand = Random(24)
    for rows in (0, 1, 24, 32, 33, 40, 128, 65536):
        for cols in (0, 1, 3, 128):
            for live, unfinished in ((0, 0), (0, 1), (1, 0), (1, 1)):
                start = max(0, rows-live*unfinished)
                if not live and rows > 32:
                    start = 24
                cells = {}
                keep = set(range(start))
                for j in range(cols):
                    tail = [(rand.randrange(6), i) for i in range(max(start, rows-40), rows) if not live]
                    for n, i in tail:
                        if n:
                            cells[i, j] = n
                    keep.update(i for n, i in sorted(tail, key=lambda x: (-x[0], x[1]))[:8] if n)
                packet = pack("<4I", rows, cols, live, unfinished)
                packet += b"".join(pack("<3I", i, j, n) for (i, j), n in sorted(cells.items()))
                yield packet, bytes(i in keep for i in range(rows))


def main():
    header = pack("<4I", 33, 1, 0, 0)
    cell = pack("<3I", 24, 0, 10)
    bad = [pack("<4I", 65537, 1, 0, 0), pack("<4I", 1, 129, 0, 0),
           header + cell * 2, header + pack("<3I", 33, 0, 1),
           header + pack("<3I", 24, 1, 1), header + pack("<3I", 23, 0, 1)]
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "sample.kn"
        src.write_text(HEADER + (HERE/"sample_storage.kn").read_text()
                       + (HERE/"sample.kn").read_text() + DRIVER)
        for arch, runner in TARGETS:
            binary = src.with_suffix("." + arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io",
                 "-o", binary], check=True, timeout=30)
            for count, (packet, expected) in enumerate(cases(), 1):
                result = run([*runner, binary], input=packet, capture_output=True, timeout=5)
                assert result.returncode == 0 and result.stdout == expected, (arch, count, result.stderr)
            for packet in bad:
                result = run([*runner, binary], input=packet, capture_output=True, timeout=5)
                assert result.returncode == 2 and not result.stdout
            print(arch, count, "table samples", len(bad), "rejections")


if __name__ == "__main__":
    main()
