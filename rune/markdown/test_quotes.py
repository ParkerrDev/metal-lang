"""Check quote hierarchy, normalized content and source preservation."""
from pathlib import Path
from random import Random
from struct import Struct
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.harness import scanner

EVENT = Struct("<5I")
HEADER = """
layout QuoteEvent { kind:u32, depth:u32, keep:u32, style:u32, amount:u32 }
task {
  buf ar[131072];
  buf original[65536];
  buf event: QuoteEvent[1];
"""
DRIVER = """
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
    var steps = 0;
    while md_step() == 1 {
      check_table();
      steps = steps + 1;
      if steps > n || md_dest > n + n { fail("invalid quote progress"); }
      event[0].kind = md_kind;
      event[0].depth = md_depth;
      event[0].keep = md_keep;
      event[0].style = md_indent + md_level;
      var amount = md_stop - md_start;
      if md_kind == 0 { amount = 0; }
      event[0].amount = amount;
      write(1, event, 0, QuoteEvent.size);
      if amount > 0 { write(1, ar, md_start, amount); }
    }
    if cmpbytes(ar, 0, original, 0, n) != 0 { fail("source changed"); }
    return 0;
  }
}
"""


def event(kind, depth, text=b"", keep=0, style=0):
    return EVENT.pack(kind, depth, keep, style, len(text)) + text


def documents():
    yield b"> \t> x\n", event(1, 2, b"x")
    yield b">>\t> x\n", event(1, 3, b"x")
    yield b">\t\t> x\n", event(2, 1, b"  \t> x\n", style=4)
    yield b"> -\t~~~\n> \tx\n> \t~~~\n", event(5, 1, b"-\t~~~\n\tx\n\t~~~\n")
    yield b">\t- item\n", event(5, 1, b"  - item\n")
    yield b"> \t~~~\n> \tx\n> \t~~~\n", event(2, 1, b"\tx\n", style=2)
    yield b"> - a\r  >   - nested\r  >   ~~~\r\n>> >\r", (
        event(5, 1, b"- a\r  - nested\r  ~~~\r\n") + event(0, 3, keep=1))
    # The raw HTML block owns the entire physical line, including the
    # apparent quote and table delimiter following a lone CR.
    yield b">> - <pre>\r\n>>       ~~~\r> > |-|-|\r\n", event(
        5, 2, b"- <pre>\r\n      ~~~\r> > |-|-|\r\n")
    yield b"> - <pre>\n>> outside\n> - tail", (
        event(5, 1, b"- <pre>\n") + event(1, 2, b"outside", 1) + event(5, 1, b"- tail", 1))
    yield b"> - <div>\n>   > hide\n> - next", event(5, 1, b"- <div>\n  > hide\n- next")
    yield b">     code\n>\r> - x\n> tail", event(2, 1, b"    code\n", style=4) + event(1, 1, b"tail", 1)
    yield b">> - a\n>     ~~~\n>>   ~~~\r>>    - x\r", event(5, 2, b"- a\n    ~~~\n  ~~~\r>>    - x\r")
    yield b">> - a\n> >   > b\r\n  >     ~~~\n>>   ~~~\r>>    - x\r", event(
        5, 2, b"- a\n  > b\r\n    ~~~\n  ~~~\r>>    - x\r")
    yield b">> - a\r>> \n>>     c\r> a\r\n", event(5, 2, b"- a\n\n    c\ra\r\n")
    yield b"> - a\n>   ~~~\n>   > x\n>   ~~~\n", event(5, 1, b"- a\n  ~~~\n  > x\n  ~~~\n")
    # A fence can close at the parent list column after a tabbed child.
    yield b">> - a\r>>   \t- x\r>>     ~~~\n>>   ~~~\r> >   - a\r", event(
        5, 2, b"- a\r  \t- x\r    ~~~\n  ~~~\r  - a\r")
    # A quote marker interrupts prose even after a partial opening tag.
    for name in (b"a", b"T5", b"X-y", b"baseX"):
        first = b"a <"+name+b" "
        yield first+b"\n> z", event(1, 0, first)+event(1, 1, b"z")
    yield b"> <pre>\n> > a\n>\n> </pre>\nend", event(8, 1, b"<pre>\n> a\n\n</pre>\n") + event(1, 0, b"end")
    yield b"> <div>\n>> literal\n>\n> # end", event(8, 1, b"<div>\n> literal\n") + event(3, 1, b"end", 1, 1)
    yield b"> before\n<div>\n# hidden", event(1, 1, b"before") + event(8, 0, b"<div>\n# hidden")
    # Removing the empty quote marker must leave two distinct endings.
    yield b">>a\r>>\n>>     c\r>\n", (
        event(1, 2, b"a") + event(2, 2, b"    c\r>\n", keep=2, style=4))
    # The indented row is part of the table. Its CR ends the row.
    yield b">a|b\r> -|-\n>     c\r> # last", (
        event(7, 1, b"a|b\r-|-\n    c\r") + event(3, 1, b"last", keep=1, style=1))
    yield b"> ~~~\n> a\r> b\n> ~~~\r# c", event(2, 1, b"a\r> b\n") + event(3, 0, b"c", style=1)
    yield b"> ~~~\r> a\r> ~~~\r# c", event(2, 1)
    yield b"> ~~~\n> a\r# c\n> ~~~\n", event(2, 1, b"a\r# c\n")
    yield b">     a\r> b\r# c", event(2, 1, b"    a\r> b\r# c", style=4)
    yield b">", event(0, 1)
    yield b">" * 65536, event(0, 65536)
    yield b">" + b"x" * 65535, event(1, 1, b"x" * 65535)
    yield b"> a\n\n> b", event(1, 1, b"a") + event(1, 1, b"b")
    yield b"> a\n>\n> b", event(1, 1, b"a") + event(1, 1, b"b", 1)
    yield b"> a\n>> b\n>\n> c", event(1, 1, b"a") + event(1, 2, b"b", 1) + event(1, 1, b"c", 1)
    yield b"> ~~~\n> > data\n> ~~~\nend", event(2, 1, b"> data\n") + event(1, 0, b"end")
    yield b">     a\n>\n>     b", event(2, 1, b"    a\n\n    b", style=4)
    yield b"> - x\n> - y", event(5, 1, b"- x\n- y")
    yield b"> # title\nplain", event(3, 1, b"title", style=1) + event(1, 0, b"plain")
    for depth in (1, 2, 3, 5, 15, 40):
        for indent in range(4):
            for ending in (b"\n", b"\r\n", b"\r"):
                prefix = (b" "*indent + b"> ") * depth
                first = prefix + "雪".encode() + ending
                yield first + b"lazy", event(1, depth, "雪".encode() + ending + b"lazy")
                yield first + prefix + b"---", event(3, depth, "雪".encode(), style=2)
                yield first + prefix + b"## title", (
                    event(1, depth, "雪".encode()) + event(3, depth, b"title", depth, 2))
                yield first + b"---", event(1, depth, "雪".encode()) + event(4, 0, b"---")


def mixed_documents(commands, extended=False):
    rng = Random(909121 if extended else 79121)
    prefixes = (b"", b"> ", b">> ", b"> > ", b"  > ")
    lines = (b"", b"a", b"- a", b"|a|b|", b"|-|-|", b"   b", b"    c",
             b"~~~", b"```", b"# head", b"---", b"***", b">", b"1. a")
    if extended:
        lines += (b"- ~~~", b"  ~~~", b"  - nested", b"      code", b"  > quote")
    for index in range(128):
        data = bytearray()
        while len(data) < 65536:
            data.extend(rng.choice(prefixes) + rng.choice(lines) + rng.choice((b"\r", b"\n", b"\r\n")))
        expected = None
        for cmd in commands:
            result = run(cmd, input=data[:65536], capture_output=True, timeout=10)
            assert not result.returncode and not result.stderr, (index, cmd, result.stderr[:100])
            if expected is None:
                expected = result.stdout
            assert result.stdout == expected, (index, cmd)
    print("128 full-size mixed documents agree across targets")


def main():
    with TemporaryDirectory() as tmp:
        source = Path(tmp) / "quotes.kn"
        source.write_text(scanner(HEADER, DRIVER, stream=True))
        commands = []
        for arch, runner in TARGETS:
            binary = source.with_suffix("." + arch)
            run([ROOT / "kern-cross", "build", source, "--target", arch, "--io",
                 "-o", binary], check=True, timeout=30)
            commands.append([*runner, binary])
            for count, (data, expected) in enumerate(documents(), 1):
                result = run([*runner, binary], input=data, capture_output=True, check=True, timeout=5)
                assert result.stdout == expected and not result.stderr, (arch, count, data[:80], result.stdout[:80])
            print(arch, count, "quote documents")
        mixed_documents(commands)
        mixed_documents(commands, extended=True)


if __name__ == "__main__":
    main()
