"""Check Markdown column rules on fractional, mirrored and clipped cells."""
from argparse import ArgumentParser
from collections import Counter
from itertools import product
from json import dumps, loads
from pathlib import Path
from struct import iter_unpack, pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

DRIVER = """
  proc main() {
    var i = 0;
    while i < 65536 {
      var at = 0;
      while at < 20 {
        let n = read(0,block_,at,20-at);
        if n == 0 {
          if at == 0 { return 0; }
          fail("short cell");
        }
        at = at+n;
      }
      let x = from_bits32(u64(load32(block_,0)));
      let w = from_bits32(u64(load32(block_,4)));
      let gap = from_bits32(u64(load32(block_,8)));
      let edge = md_rule_left(x,w,gap,load32(block_,12),load32(block_,16));
      store32(block_,0,i64(to_bits(edge)));
      write(1,block_,0,4);
      i = i+1;
    }
    return 0;
  }
}
"""


def cases():
    for left, width, gap, align, rtl in product(
            (-1600, -.25, 0, .5, 211.75, 8192), (20, 61.5, 80.125, 400),
            (0, 1/64, 7.5, 66, 400.25), range(3), (0, 1)):
        x = left+gap*(2-align if rtl else align)/2
        expected = left+width+gap-.5 if rtl else left
        yield x, width, gap, align, rtl, expected


def documents():
    for first, size, full, widest, alignment in product(
            ("Name", "الاسم"), (240, 500, 600, 1024), (False, True),
            (False, True), (":---", ":---:", "---:")):
        doc = (f"|{first}|Score|Status|\n|:---|{alignment}|---:|\n"
               "|alpha|98|ok|\n|beta|100|done|\n")
        yield doc, size, full, widest, 0x3366ccff


def rune_cases(oracle):
    requests = list(documents())
    payload = "".join(dumps(row)+"\n" for row in requests).encode()
    output = check_output([oracle.resolve()], input=payload, timeout=60)
    for request, line in zip(requests, output.splitlines(), strict=True):
        doc, _, full, widest, _ = request
        rtl = int(doc.startswith("|الاسم"))
        middle = (":---", ":---:", "---:").index(doc.splitlines()[1].split("|")[2])
        elements = loads(line)
        for row in ("th", "r0", "r1"):
            boxes = {key: rect for path, key, rect, _ in elements if f"/{row}/" in path}
            rules = [rect for path, key, rect, _ in elements if f"/{row}/" in path and key == "rule"]
            assert len(rules) == 2, (request, row, elements)
            for j, align in ((1, middle), (2, 2)):
                x, y, width, height = boxes[f"c{j}"]
                gap = 0
                if full and widest:
                    gap = sum(rect[2] for key, rect in boxes.items() if key in (f"g{j}", f"g{j}l", f"g{j}r"))
                left, top, thickness, length = rules[j-1]
                assert (top, thickness, length) == (y, .5, height)
                yield x, width, gap, align, rtl, left


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    data = list(cases())
    exact = len(data)
    fixture = Path(__file__).with_name("table_rules.jsonl")
    pinned = Counter()
    for line in fixture.read_text().splitlines():
        count, *row = loads(line)
        pinned[tuple(row)] = count
    assert sum(pinned.values()) == 576
    if args.oracle:
        assert Counter(rune_cases(args.oracle)) == pinned, "Rune column geometry changed"
    data.extend(pinned.elements())
    payload = b"".join(pack("<3fII", *row[:5]) for row in data)
    source = Path(__file__).with_name("table_rules.kn").read_text()
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"rules.kn"
        src.write_text("task {\n  buf block_[20];\n" + source + DRIVER)
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("." + arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                result = check_output([*runner, binary], input=payload, timeout=30)
                errors = [abs(x-row[-1]) for (x,), row in zip(iter_unpack("<f", result), data, strict=True)]
                assert max(errors[:exact]) == 0
                assert max(errors) <= 1/32, (arch, flags, data[errors.index(max(errors))], max(errors))
                print(arch, flags, exact, "exact cases,", len(data)-exact, "Rune edges, max error", max(errors))


if __name__ == "__main__":
    main()
