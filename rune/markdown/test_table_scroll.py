"""Exercise logical offsets, wheel boundaries and inverse fade steps."""
from pathlib import Path

from rune.harness import programs


def main():
    library = Path(__file__).with_name("table_scroll.kn")
    entry = b"""
fn main(mode,limit_,pos_,rtl_,dx_) =
  if mode==0 { md_wide_move(limit_,pos_,rtl_,dx_) } else {
    if mode==1 { md_wide_left(limit_,pos_,rtl_) } else {
      if mode==2 { md_ramp_mid(limit_,pos_,dx_) } else { md_edge_origin(limit_) }
    }
  }
"""
    moves, edges = [], []
    for limit in (-1, 0, 961, 2**32):
        end = min(2147483647, max(0, limit))
        for pos in (-1, 0, 480, end, end+1):
            start = min(end, max(0, pos))
            for rtl in (0, 1):
                moves.append(((1, limit, pos, rtl, 0), end-start if rtl else start))
                for dx in (-2**31, -64, 0, 65, 2**31):
                    shift = min(2147483647, max(-2147483647, dx))
                    out = start + (shift if rtl else -shift)
                    moves.append(((0, limit, pos, rtl, dx), min(end, max(0, out))))
    for lo, hi in ((0, 65536), (0, 1), (100, 8192), (60000, 65536), (65535, 65536)):
        mid = (lo+hi)//2
        x = mid/65536
        for hidden in (-1, 0, 1, 479, 480, 481, 959, 960, 961):
            step = x*x*(3-2*x) < 1-min(960, max(0, hidden))/960
            edges.append(((2, lo, hi, 0, hidden), mid+1 if step else 0))
    for program in programs(library, main=entry):
        program.check("horizontal offsets", moves)
        program.check("edge fade", edges)
        program.check("packed origin", [((3, n, 0, 0, 0), want) for n, want in (
            (-1, 0), (0, 0), (328, 126), (32768, 64), (32769, 63), (65536, 0), (65537, 0))])


if __name__ == "__main__":
    main()
