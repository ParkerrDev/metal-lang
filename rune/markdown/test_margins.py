"""Check all sibling classes and neutral block edges on both targets."""
from pathlib import Path
from tempfile import TemporaryDirectory

from rune.harness import programs

HERE = Path(__file__).parent
ENTRY = b"""
fn main(mode,prior_,kind_,below_,above_) =
  if mode==0 { md_margin_default(prior_) }
  else { if mode==1 { md_sibling_gap(prior_,kind_,below_,above_) }
         else { if mode==2 { md_margin_max(below_,above_) } else { md_line(kind_) } } }
"""


def cases():
    for level in range(1, 7):
        yield (3, 0, level, 0, 0), 24 if level <= 2 else 20
    for slot, v in enumerate((0, 12, 28, 12, 24, 10, 20, 8, 20, 8, 24, 24,
                              12, 24, 12, 16, 8, 12, 16, 16, 32, 32)):
        yield (0, slot, 0, 0, 0), v*64
    for below, above in ((0, 1), (65536, 0), (511, 511), (128, 2103)):
        yield (2, 0, 0, below, above), max(below, above)
        for prior in range(15):
            for kind in range(1, 15):
                gap = max(below, above) if prior else 0
                if prior in (2, 3, 4, 5) and kind not in (2, 3, 4, 5, 6, 11):
                    gap = below
                yield (1, prior, kind, below, above), gap


if __name__ == "__main__":
    rows = list(cases())
    with TemporaryDirectory() as folder:
        src = Path(folder, "combined.kn")
        src.write_bytes((HERE / "heading.kn").read_bytes() + (HERE / "margins.kn").read_bytes())
        for binary in programs(src, laws=HERE / "margins.laws.kn", main=ENTRY):
            binary.check("block margins", rows)
            print(binary.arch, len(rows), "margin cases")
