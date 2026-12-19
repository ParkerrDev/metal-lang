"""Check streaming and complete tables with original byte offsets."""
from argparse import ArgumentParser
from html.parser import HTMLParser
from itertools import chain, product
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.harness import scanner

HEADER = """
task {
  buf ar[131072];
  buf original[65536];
  buf tag[1];
"""
DRIVER = """
  proc emit_table(head,stop) {
    var p = head;
    var j = 0;
    while j < md_rows {
      let next = md_row_range(p,head,stop);
      if next <= p || next > stop { fail("invalid row"); }
      var k = 0;
      while k < md_columns {
        let s = md_cell_start[k];
        let e = md_cell_stop[k];
        if s < p || e < s || e > next { fail("invalid span"); }
        tag[0] = 48 + md_align(k);
        write(1, tag, 0, 1);
        if e > s { write(1, ar, s, e - s); }
        tag[0] = 0;
        write(1, tag, 0, 1);
        k = k + 1;
      }
      j = j + 1;
      p = next;
    }
    if p != stop { fail("short table"); }
    return 0;
  }

  proc main() {
    var n = 0;
    var more = 1;
    while n < len(original) && more == 1 {
      let got = read(0, original, n, len(original) - n);
      if got == 0 { more = 0; }
      n = n + got;
    }
    copybytes(ar, 0, original, 0, n);
    md_begin(0, n, n);
    while md_step() == 1 {
      check_table();
      if md_level > 6 || md_indent > 4 || md_keep > md_depth { fail("invalid block"); }
      if md_kind == 7 { emit_table(md_start,md_stop); }
      if md_kind == 5 {
        var i = 0;
        while i < md_count {
          if md_items[i].block == 9 {
            md_item_table(i);
            emit_table(md_items[i].start,md_items[i].stop);
          }
          i = i+1;
        }
      }
    }
    if cmpbytes(ar, 0, original, 0, n) != 0 { fail("source changed"); }
    return 0;
  }
}
"""


def cases():
    for prefix, sep, edge, lf, delim in product(
            (b"", b"> ", b">> "), (b"|", b" | "), (b"", b"|"), (b"\n", b"\r\n", b"\r"),
            (b"-", b":-", b":-:", b"-:")):
        def line(a, b):
            return prefix + edge + a + sep + b + edge + lf

        data = line(b"left", b"right") + line(b":-", delim) + line(b"a\\|b", b"c")
        align = {b":-:": b"1", b"-:": b"2"}.get(delim, b"0")
        expected = b"0left\0" + align + b"right\x000a\\|b\0" + align + b"c\0"
        yield data + prefix + b"2. next", expected
        yield data + prefix + b"only", expected + b"0only\0" + align + b"\0"
        yield data + prefix + b"|x|y|extra|", expected + b"0x\0" + align + b"y\0"
    yield b"| a | b |", b"0a\x000b\0"
    yield b"| a | b |\n|:-:|", b"1a\x000b\0"
    yield b"| a | b |\n|:|tail", b""
    yield b"abc\n---", b""
    yield b"a|b\n-|-|-", b""
    yield b"|a|\n|-|\n|x|", b"0a\x000x\0"
    yield b"a|" * 129 + b"\n" + b"-|" * 129, b"0a\0" * 128
    yield b"a|" * 128 + b"\n" + b"-|" * 129, b""
    yield b"|a|b|\n\nother", b""
    yield b"> a|b\n> -|-\nout", b"0a\x000b\0"
    yield b"a|b\n-|-\n" + b"x" * 65528, b"0a\x000b\x000" + b"x" * 65528 + b"\x000\0"


def item_cases():
    for quote, marker, extra, nl, align in product(
            (b"", b"> "), (b"- ", b"1. ", b"23) ", b"- - "), range(4),
            (b"\n", b"\r\n"), (b"-", b":-:", b"-:")):
        pad = b" " * len(marker)
        col = {b"-": b"0", b":-:": b"1", b"-:": b"2"}[align]
        lines = (marker+b"| left | right |", pad+b" "*extra+b"|:-|"+align+b"|",
                 pad+b"| x | y | extra |", pad+b"only", pad+b"# after")
        src = nl.join(quote+line for line in lines)
        yield src, b"0left\0"+col+b"right\x000x\0"+col+b"y\x000only\0"+col+b"\0"
    header = b"0a\x000b\0"
    full = header+b"0c\x000d\0"
    for prefix in (b"- ", b"- intro\n\n  ", b"- # Title\n  ", b"- [x] ", b"-\n  "):
        yield prefix+b"a|b\n  -|-\n  c|d\n- next", full
    for body in (b"c|d", b" c|d", b"  2. child", b"  ***", b"  # header", b"  ~~~"):
        yield b"- a|b\n  -|-\n"+body, header
    for data in (b"- a|b\n-|-", b"- a|b\n -|-", b"- a|b\n      -|-", b"- a|b\n  -|-|-",
                 b"- before\n  a|b\n  -|-", b"- ~~~\n  a|b\n  -|-\n  ~~~", b"-     a|b\n      -|-"):
        yield data, b""
    yield b"- a|b\n\t-|-\n\tc|d", full
    yield b"- a|b\n  -|-\n      c|d", full
    yield b"- a|b\n  -|-\n  c|d\n- a|b\n  -|-", full+header
    yield b"- parent\n  - a|b\n    -|-\n    c|d\n\n  a|b\n  -|-", full+header
    yield b"- a|b\n  -|-\n\n  a|b\n  :-:|-:", header+b"1a\x002b\0"


class Cells(HTMLParser):
    def __init__(self):
        super().__init__()
        self.cell = False
        self.out = bytearray()

    def handle_starttag(self, tag, attrs):
        if tag in ("th", "td"):
            self.cell = True
            style = dict(attrs).get("style", "")
            self.out.extend({ "text-align: center": b"1", "text-align: right": b"2" }.get(style, b"0"))

    def handle_endtag(self, tag):
        if tag in ("th", "td"):
            self.cell = False
            self.out.append(0)

    def handle_data(self, text):
        if self.cell:
            self.out.extend(text.encode())


def verify_oracle(oracle, items):
    for data, expected in items:
        html = Cells()
        result = run([oracle, "-T", "-L"], input=data, capture_output=True, check=True, timeout=5)
        html.feed(result.stdout.decode())
        html.close()
        assert html.out == expected, (data, expected, html.out)


def main():
    parser = ArgumentParser()
    parser.add_argument("--oracle", type=Path, action="append", default=[])
    items = list(item_cases())
    for oracle in parser.parse_args().oracle:
        verify_oracle(oracle, items)
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "tables.kn"
        src.write_text(scanner(HEADER, DRIVER, stream=True))
        for arch, runner in TARGETS:
            binary = src.with_suffix("." + arch)
            run([ROOT / "kern-cross", "build", src, "--target", arch, "--io",
                 "-o", binary], check=True, timeout=30)
            for count, (data, expected) in enumerate(chain(cases(), items), 1):
                result = run([*runner, binary], input=data, capture_output=True, check=True, timeout=5)
                assert result.stdout == expected and not result.stderr, (arch, count, data[:80], result.stdout[:80])
            print(arch, count, "table documents")


if __name__ == "__main__":
    main()
