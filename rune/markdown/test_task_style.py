"""Check the shared task geometry against a nearest-parity reference."""
from pathlib import Path
from rune.harness import programs


ENTRY = b"""
fn main(mode,base_,indent_,size_,value_) =
  if mode==0 { md_task_lead(base_,indent_,size_,value_) } else {
    if mode==1 { md_task_gap(base_,size_,value_) } else {
      if mode==2 { md_task_top(size_,value_) } else { md_task_side(size_,value_) }
    }
  }
"""


def cases():
    for size in (0, 64, 128, 256, 576, 800, 832, 864, 1024, 1280, 1536, 65536):
        for base, indent, left in ((32, 32, None), (32, 16, 12), (36, 28, 8), (32, 58, 12)):
            gap = 512 if left is None else max(0, (base-left)*64-size)
            lead = max(0, indent*64-size-gap)
            if left is not None and size+left*64 > base*64:
                lead = left*64
            args = (base*64, indent*64, size, 0 if left is None else left*64+1)
            yield (0, *args), lead
            yield (1, *args), gap
        yield (2, 0, 0, size, 0), max(0, 7168-5*size)
        for mark, weight in enumerate((8, 11, 11)):
            parity = (size+32)//64%2
            side = min(range(parity, 568, 2), key=lambda n: abs(n*1280-weight*size))
            yield (3, 0, 0, size, mark), max(1, side)


if __name__ == "__main__":
    rows = list(cases())
    for binary in programs(Path(__file__).with_name("task_style.kn"), main=ENTRY):
        binary.check("task geometry", rows)
        print(binary.arch, len(rows), "task geometry cases")
