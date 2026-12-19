"""Check logical table padding and marker overrides before bidi layout."""
from itertools import product
from pathlib import Path

from rune.harness import programs

ENTRY = b"""
fn main(op_,j,flag_,pad_) = if op_==0 {
  md_table_start(j,flag_,pad_)
} else { md_table_align(j,flag_) }
"""


def main():
    library = Path(__file__).with_name("table_insets.kn")
    pads = [((0, j, flush, pad), 0 if not j and flush else pad)
            for j, flush, pad in product(range(32), range(2), (0, 1, 10, 128))]
    markers = [((1, j, use, 0), j if use and j in (1, 2) else 0)
               for j, use in product(range(-1, 4), range(2))]
    for program in programs(library, main=ENTRY):
        program.check("column insets", pads)
        program.check("alignment markers", markers)
        print(program.arch, len(pads), "insets and", len(markers), "alignments passed")


if __name__ == "__main__":
    main()
