"""Check wheel chaining and round-to-even conversion against IEEE binary16."""
from pathlib import Path
from struct import pack, unpack

from rune.harness import programs


def main():
    source = Path(__file__).with_name("table_precision.kn")
    entry = b"""
fn main(mode,limit_,pos_,rtl_,dx_) =
  if mode==0 { md_scroll_move(limit_,pos_,rtl_,dx_) } else {
    if mode==1 { md_scroll_left(limit_,pos_,rtl_) } else {
      if mode==3 { md_scroll_drag_delta(limit_,pos_,rtl_) } else { md_fade_half(limit_) }
    }
  }
"""
    moves, halves = [], []
    for limit in (-1, 0, 1, 32767, 32768, 32769, 65536, 65537, 2**35, 2**42):
        end = min(2199023254528, max(0, limit))
        for position in {0, 32768, 32769, end-32768, end+1}:
            start = min(end, max(0, position))
            for rtl in (0, 1):
                left = end-start if rtl else start
                moves.append(((1, limit, position, rtl, 0), left))
                for dx in (-2**31, -1, 0, 1, 2**31):
                    shift = 1024*min(2147483647, max(-2147483647, dx))
                    room = left if dx > 0 else end-left
                    dest = start
                    if room > 32768:
                        dest = min(end, max(0, start + (shift if rtl else -shift)))
                    moves.append(((0, limit, position, rtl, dx), dest))
    for base in (0, 1024, 9216, 9217, 16383, 16384, 18431, 25137, 31742, 31743):
        value, = unpack("<e", pack("<H", base))
        bits, = unpack("<I", pack("<f", value))
        for delta in (0, 4095, 4096, 4097, 8191):
            x, = unpack("<f", pack("<I", bits+delta))
            want, = unpack("<H", pack("<e", min(x, 65504)))
            halves.append(((2, bits+delta, 0, 0, 0), want))
    points = (-2**63, -2**31, -65, -1, 0, 1, 65, 2**31-1, 2**63-1)
    drag = []
    for press in points:
        for x in points:
            delta = min(2**31-1, max(-2**31, x)) - min(2**31-1, max(-2**31, press))
            for rtl in (0, 1):
                drag.append(((3, x, press, rtl, 0), -delta if rtl else delta))
    for binary in programs(source, main=entry):
        binary.check("wheel", moves)
        binary.check("captured drag", drag)
        binary.check("binary16", halves)
        print(binary.arch, len(moves), "positions and movements,", len(halves), "binary16 cases,",
              len(drag), "drag deltas")


if __name__ == "__main__":
    main()
