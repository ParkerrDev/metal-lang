"""Exercise source spans and the exact closing predicate on both targets."""
import argparse
from itertools import product
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.harness import scanner

HERE = Path(__file__).parent
DRIVER = """
  proc main() {
    var n = 0;
    var more = 1;
    while n < len(ar) && more == 1 {
      let got = read(0, ar, n, len(ar) - n);
      if got == 0 { more = 0; }
      n = n + got;
    }
    var p = 0;
    while p < n {
      let next = md_next(p, n);
      check_table();
      if next <= p || next > n { fail("invalid cursor"); }
      if md_kind != 0 {
        let i = putnum(outbuf, 0, md_kind);
        let j = putnum(outbuf, i, md_indent + md_level);
        write(1, outbuf, 0, j);
        write(1, ar, md_start, md_stop - md_start);
        outbuf[0] = 0;
        write(1, outbuf, 0, 1);
      }
      p = next;
    }
    return 0;
  }
}
"""


def cases():
    for a in (b"\r", b"\r\n", b"\n"):
        for b in (b"\r", b"\r\n", b"\n"):
            yield b"# one" + a + b"two" + b + b"===" + a + b"end", b"31one\x0031two\x0010end\0"
            yield b"text" + a + b"***" + b + b"## h", b"10text\x0040***\x0032h\0"
            yield b"~~~" + a + b"body" + b + b"~~~", (
                b"20\0" if a == b"\r" else
                b"20body\r~~~\0" if b == b"\r" else b"20body" + b + b"\0")
    yield b"\r"*65536, b""
    yield b"~~~\nx\n~~~\r# y", b"20x\n\x0031y\0"
    yield b"    a\r    b\r\r# y", b"24    a\r    b\r\r# y\0"
    yield b"```\rx\r```\r# c", b"10```\rx\x0020\0"
    yield b"", b""
    yield b" \t\r\n\n", b""
    yield b"a\nb\n\nc", b"10a\nb\x0010c\0"
    yield b"```a`b\nhi", b"10```a`b\nhi\0"
    yield b"    ~~~\nx", b"24    ~~~\n\x0010x\0"
    yield b"    a\n\n    b\n\nend", b"24    a\n\n    b\n\x0010end\0"
    yield b"\tx\r\n  \ty", b"24\tx\r\n  \ty\0"
    yield b"body\n    more", b"10body\n    more\0"
    yield b"~~~", b"20\0"
    yield b"```\n" + b"a"*65532, b"20" + b"a"*65532 + b"\0"
    yield b"p\n# hi\nq", b"10p\x0031hi\x0010q\0"
    yield b"multi\nline\r\n===\r\nend", b"31multi\nline\x0010end\0"
    yield b"  title  \n  -\t", b"32title\0"
    yield b"p\n\n---\n#\n### ###", b"10p\x0040---\x0031\x0033\0"
    yield b"#no\n####### seven\n    # x", b"10#no\n####### seven\n    # x\0"
    yield b"~~~\n# x\n---\n~~~", b"20# x\n---\n\0"
    yield b"#" * 65536, b"10" + b"#"*65536 + b"\0"
    for marker in (b"*", b"-", b"_"):
        rule = marker + b" \t" + marker * 2
        yield b"a\n  " + rule + b"\nb", b"10a\x0040" + rule + b"\x0010b\0"
    for level in range(1, 7):
        for indent in range(4):
            start = b" " * indent + b"#" * level
            tag = f"3{level}".encode()
            yield start, tag + b"\0"
            yield start + b"\t word ###  \r\n", tag + b"word\0"
            yield start + b" word#", tag + b"word#\0"
    for marker, other in [(b"`", b"~"), (b"~", b"`")]:
        for width in (3, 4, 9, 128):
            for indent in range(4):
                opening = b" " * indent + marker * width + b"lang\r\n"
                body = (marker*(width-1) + b"\n" + other*width + b"\n" +
                        marker*width + b"x\n" + marker*width + b"\t\n    " + marker*width + b"\r\n")
                closing = b"   " + marker*(width+1) + b"  \r\n"
                tag = f"2{indent}".encode()
                yield opening + body, tag + body + b"\0"
                yield (b"p\n" + opening + body + closing + b"q",
                       b"10p\0" + tag + body + b"\x0010q\0")


def reference_blocks(binary, data):
    """Reconstruct contiguous source spans from the pinned parser's events."""
    events = run([binary, "--events"], input=data, capture_output=True, check=True, timeout=5)
    result = bytearray()
    first = None
    for row in events.stdout.splitlines():
        if row == b"EOF":
            break
        offsets, event = row.split(b": ", 1)
        start, end = map(int, offsets.split(b".."))
        if event.startswith(b"Start(Heading"):
            result.extend(b"3" + event.split(b"level: H")[1][:1])
        elif event == b"Start(Paragraph)":
            result.extend(b"10")
        elif event.startswith(b"Start(CodeBlock(Fenced"):
            result.extend(b"20")
        elif event == b"Rule":
            result.extend(b"40" + data[start:end].rstrip(b"\r\n") + b"\0")
        elif event.startswith(b"Text("):
            if first is None:
                first = start
            last = end
        elif event.startswith(b"End("):
            if first is not None:
                result.extend(data[first:last])
                first = None
            result.append(0)
        else:
            assert event == b"SoftBreak", (data, row)
    return bytes(result)


def mixed_endings(binary):
    for a, b, c, d in product((b"\r", b"\n", b"\r\n"), repeat=4):
        for data in (
            b"# title" + a + b"body" + b + b"next" + c + b"===" + d + b"last",
            b"p" + a + b"***" + b + b"## heading" + c + b"para" + d + b"tail",
            b"~~~" + a + b"body" + b + b"~~~" + c + b"# end" + d + b"text",
        ):
            yield data, reference_blocks(binary, data)


def html_blocks(oracle):
    names = ("address article aside base basefont blockquote body caption center col colgroup "
             "dd details dialog dir div dl dt fieldset figcaption figure footer form frame frameset "
             "h1 h2 h3 h4 h5 h6 head header hr html iframe legend li link main menu menuitem nav "
             "noframes ol optgroup option p param search section summary table tbody td tfoot th "
             "thead title tr track ul")
    for tag in names.encode().split():
        for lead in (b"<"+tag.upper()+b">more", b"</"+tag+b">", b"<"+tag+b"/>"):
            body = lead+b"\r\n# hidden\r\n"
            yield b"before\n  "+body+b" \t\r\n# end", b"10before\x0080"+body+b"\x0031end\0"
    pairs = [(b"<PRE>", b"</pre>"), (b"<style type='x'>", b"</style>"),
             (b"<script", b"</script>"), (b"<textarea>", b"</textarea>"),
             (b"<!--", b"-->"), (b"<?xml", b"?>"), (b"<!DOCTYPE", b">"),
             (b"<![CDATA[", b"]]>")]
    for start, stop in pairs:
        for nl in (b"\n", b"\r\n"):
            body = nl.join([start,b"",b"**hidden**",stop+b" tail",b""])
            yield body+b"# end", b"80"+body+b"\x0031end\0"
            for k in range(len(stop)):
                src = start+nl+b"\n# hidden\n"+stop[:k]
                yield src, b"80"+src+b"\0"
    for tag in (b"<widget>", b"</a-b >", b"<span\tx:y.a-b='a > b' disabled />",
                b'<input checked foo = "test">', b"<x-y a=b>", b"<script/>"):
        yield tag+b" \n# hidden\n\nend", b"80"+tag+b" \n# hidden\n\x0010end\0"
        yield b"before\n"+tag, b"10before\n"+tag+b"\0"
    for text in (b"<x> tail", b"<x a=>", b"<tag+>", b"<div-x> tail", b"</a b>",
                 b"<a x='unterminated>", b"<a !>", b"<a _x=\x60>", b"<https://host>"):
        yield text+b"\n# end", b"10"+text+b"\x0031end\0"
    yield b"<pre>\n</PRE>\n# hidden", b"80<pre>\n</PRE>\n# hidden\0"
    yield b"<!--"+b">"*65532, b"80<!--"+b">"*65532+b"\0"
    yield b"~~~\n<div>\n~~~", b"20<div>\n\0"
    yield b"    <div>", b"24    <div>\0"
    if oracle:
        for first, second, nl in product((b"<div>", b"<x>", b"<?a", b"<![CDATA[", b"<pre>"),
                                         (b"", b"\t", b"?>", b"]]>", b"</pre>", b"# hidden"),
                                         (b"\n", b"\r\n", b"\r")):
            src = first+nl+second+nl+b"\n# end"
            lines = run([oracle, "--events"], input=src, capture_output=True, check=True).stdout.splitlines()
            start, end = map(int, lines[0].split(b":")[0].split(b".."))
            assert lines[0].endswith(b"Start(HtmlBlock)") and start == 0, (src, lines)
            rest = src[end:].lstrip(b"\r\n\t ")
            assert rest in (b"", b"# end"), (src, rest)
            yield src, b"80"+src[:end]+b"\0"+(b"31end\0" if rest else b"")


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", help="path to pulldown-cmark 0.13.6")
    oracle = parser.parse_args().oracle
    checks = list(cases()) + list(html_blocks(oracle))
    if oracle:
        checks.extend(mixed_endings(oracle))
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "blocks.kn"
        rules = (HERE / "close.kn").read_text()
        src.write_text(rules + "fn main(w,r,t) = md_closes(w,r,t)\n")
        run([ROOT / "kern", "check", src, "--spec", HERE / "close.spec.kn"], check=True)
        src.write_text(scanner("task { buf ar[65536]; buf outbuf[16];\n", DRIVER))
        for arch, runner in TARGETS:
            binary = src.with_suffix("." + arch)
            run([ROOT / "kern-cross", "build", src, "--target", arch, "--io",
                 "-o", binary], check=True, timeout=30)
            for count, (data, expected) in enumerate(checks, 1):
                result = run([*runner, binary], input=data, capture_output=True,
                             check=True, timeout=5)
                assert result.stdout == expected and not result.stderr, (arch, count, data[:100], expected[:100], result.stdout[:100], result.stderr[:100])
            print(arch, count, "Markdown documents")


if __name__ == "__main__":
    main()
