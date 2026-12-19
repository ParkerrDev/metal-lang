"""Check Markdown physical alignment and first-strong class mapping."""
from pathlib import Path

from rune.harness import programs

ENTRY = b"""
fn main(op_,c,d) =
  if op_==0 { md_physical(c,d) } else {
    if op_==1 { md_strong(c) } else {
      if op_==2 { md_mate(c) } else {
        if op_==3 { md_open_unit(c) } else {
          if op_==4 { md_end_unit(c) } else { md_inherit(c,d) }
        }
      }
    }
  }
"""


def main():
    library = Path(__file__).with_name("direction_rules.kn")
    pairs = dict(zip("([{<)]}>", ")]}>([{<", strict=True))
    opened = "([{\"'«“‘<"
    closed = ".,;:!?)]}\"'»”’،؛؟۔…>"
    cases = [((0, a, d), (2-a if d == 2 else a)) for a in range(3) for d in range(3)]
    cases += [((1, c, 0), {0: 1, 1: 2, 4: 2}.get(c, 0)) for c in range(23)]
    cases += [((5, c, d), c or d) for c in range(3) for d in range(3)]
    for char in sorted(set(opened + closed + "abcdef012+@ /")):
        cases += [((2, ord(char), 0), ord(pairs.get(char, "\0"))),
                  ((3, ord(char), 0), int(char in opened)),
                  ((4, ord(char), 0), int(char in closed))]
    for program in programs(library, main=ENTRY):
        program.check("direction", cases)
        print(program.arch, len(cases), "direction cases matched")


if __name__ == "__main__":
    main()
