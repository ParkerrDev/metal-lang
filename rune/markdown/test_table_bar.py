"""Check table scrollbar thresholds and bounded hold timing."""
from itertools import product
from pathlib import Path
from rune.harness import programs

ENTRY = b"""
fn main(op_,a_,b_) = if op_==0 { md_bar_shows(a_,b_) }
 else { if op_==1 { md_bar_ready(a_,b_) }
 else { if op_==2 { md_bar_remaining(a_,b_) }
 else { if op_==5 { md_table_lands(a_) } else { md_bar_follow(a_,b_,int(op_!=3)) } } } }
"""


def main():
    cases = [((0, w, m), int(w >= 2048 and m > 32768))
             for w, m in product((0, 2047, 2048, 2049, 65536), (0, 32767, 32768, 32769, 2**40))]
    cases += [((1, a, h), int(a > 140000 or h > 0))
              for a, h in product((0, 139999, 140000, 140001), (0, 1, 800000))]
    cases += [((2, h, t), max(0, h-t)) for h, t in
              product((0, 1, 140000, 800000), (0, 1, 16000, 799999, 800000, 2**32-1))]
    cases += [((3, t, d), 500000 if abs(d) > 32768 else min(500000, max(0, t)))
              for t, d in product((-1, 0, 1, 499999, 500000, 500001),
                                  (-32769, -32768, 0, 32768, 32769))]
    cases += [((4, 400000, d), 0) for d in (-32769, 0, 32769)]
    cases += [((5, d, 0), int(abs(d) < 2)) for d in range(-3, 4)]
    for program in programs(Path(__file__).with_name("table_bar.kn"), main=ENTRY):
        program.check("scrollbar", cases)
        print(program.arch, len(cases), "scrollbar cases passed")


if __name__ == "__main__":
    main()
