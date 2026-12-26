"""Exercise Markdown table preset composition on both native targets."""
from pathlib import Path
from rune.harness import programs

ENTRY = b"""
fn main(op_,a_,b_) = if op_==0 { md_card_token(a_,b_) }
  else { if op_==1 { md_card_flags(a_) } else { md_like_outline(a_,b_) } }
"""


def main():
    library = Path(__file__).with_name("table_presets.kn")
    palettes = ((0xf0f1f4ff, 0x00000021, 0xffffffff, 0x606369cc, 0x0000001a, 0x12161f29),
                (0x121314ff, 0xffffff0e, 0x1c1d20ff, 0xa2a5aacc, 0xffffff0d, 0x0000006b))
    cases = [((0, dark, i), color) for dark, palette in enumerate(palettes)
             for i, color in enumerate(palette)]
    cases += [((1, mask, 0), (mask & ~128) | 512)
              for mask in range(0, 8192, 127)]
    cases += [((2, edge, color), -1 if edge < 0 else color + 1)
              for edge in (-1, 0, 1, 0x100000000) for color in (0, 0x123456aa, 0xffffffff)]
    for program in programs(library, main=ENTRY):
        program.check("table presets", cases)
        print(program.arch, len(cases), "table preset checks passed")


if __name__ == "__main__":
    main()
