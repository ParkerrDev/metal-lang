"""Check the viewport pool at each row boundary and the paint threshold."""
from pathlib import Path

from rune.harness import programs


def main():
    library = Path(__file__).with_name("table_mount.kn")
    entry = b"""
fn main(mode,rows,h) =
  if mode==0 { md_mount_count(rows,h) } else {
    if mode==1 { md_table_text64(rows) } else {
      if mode==2 { md_table_pts(rows) } else {
        if mode<0 { md_mount_line(rows,h,125,-2-mode) } else { md_mount_padded(rows,h,max(0,mode)-3) }
      }
    }
  }
"""
    cases = []
    for height in (0, 216418, 216419, 223399, 223400, 460000, 720000, 900000, 2160000):
        for count in (0, 1, 32, 33, 34, 68, 69, 1200, 65535):
            expected = min(count, max(33, 2 + (320 * height) // 2234000))
            cases.append(((0, count, height), expected))
    cells = [((1, n, 0), round(22.4*64*max(1, n))) for n in (*range(33), 128, 4096, 65536)]
    pads = [((pad+3, n, h), min(n, max(33, 2 + 320*h//(1000*(1466+pad)))))
            for pad in (0, 1, 63, 64, 125, 448, 768, 1344, 65536)
            for h in (0, 216419, 460000, 720000, 2160000)
            for n in (1, 32, 33, 68, 10000)]
    # Negative modes expose custom leading without changing the three-argument laws.
    # With 125/64 points of padding, probe both sides of the 34th slot boundary.
    leading = []
    for line in (-1, 0, 1, 14*64, 1264, 1434, 30*64, 80*64, 2**35):
        extent = 125 + 32 + min(2**31-1, max(0, line))
        boundary = 32*1000*extent//320
        for height in (0, boundary-1, boundary, 720000, 2160000):
            slots = 2 + 320*min(height, 2**31-1)//(1000*extent)
            for rows in (0, 33, 34, 4096):
                leading.append(((-2-line, rows, height), min(rows, max(33, slots))))
    points = [((2, bits, 0), bits if bits < 0x7f800000 else 0)
              for bits in (0, 1, 0x40c00000, 0x7f7fffff, 0x7f800000, 0x7fffffff,
                           0x80000000, 0xbf800000, 0xff800000, 0xffffffff)]
    for program in programs(library, main=entry):
        program.check("mounted rows", cases)
        program.check("custom padding", pads)
        program.check("custom leading", leading)
        program.check("padding normalization", points)
        program.check("table text heights", cells)


if __name__ == "__main__":
    main()
