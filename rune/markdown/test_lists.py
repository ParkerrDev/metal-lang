"""Check list source slices, structure and numbering on both CPU targets."""
from argparse import ArgumentParser
from html.parser import HTMLParser
from pathlib import Path
import re
from struct import Struct
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.harness import scanner

ITEM = Struct("<IIIIiiHHBBBB")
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
      if md_indent > 4 || md_level > 6 { fail("invalid block"); }
      if next <= p || next > n { fail("invalid cursor"); }
      if md_kind == 5 {
        if md_count == 0 { fail("empty list"); }
        write(1, md_items, 0, md_count * MarkdownItem.size);
      }
      p = next;
    }
    return 0;
  }
}
"""


def cases():
    yield b"-\tx\n\t- y\n- z", [(-1,-1,0,"x"),(0,-1,0,"y"),(-1,-1,0,"z")]
    for ending in (b"\r", b"\n", b"\r\n"):
        yield ending.join((b"- one", b"- two", b"# end")), [
            (-1, -1, 0, "one"), (-1, -1, 0, "two")]
    for mark in ("-", "+", "*", "1.", "12)", "000000007.", "0)", "999999999."):
        initial = int(mark[:-1]) if len(mark) > 1 else -1
        for indent in range(4):
            for prefix, state in (("", 0), ("[ ] ", 1), ("[X] ", 2), ("[x] ", 2), ("[~] ", 3)):
                body = "雪"
                if state == 3 and initial >= 0:
                    body, state = prefix + body, 0
                line = " "*indent + mark + " "
                data = f"intro\n\n{line}{prefix}雪\r\n{line}next".encode()
                yield data, [(-1, initial, state, body), (-1, initial+1 if initial>=0 else -1, 0, "next")]
    yield b"- a\n  + b\n    * c\n  + d\n- e", [(p,-1,0,c) for p,c in zip([-1,0,1,0,-1],"abcde")]
    yield b"- - child", [(-1,-1,0,""),(0,-1,0,"child")]
    yield b"- a\n  3. b", [(-1,-1,0,"a\n  3. b")]
    yield b"- a\n\n  3. b", [(-1,-1,0,"a"),(0,3,0,"b")]
    yield b"- [~]no\n- [~]\n- [x]", [(-1,-1,0,s) for s in ("[~]no","[~]","[x]")]
    yield b"- [x]\n- [ ]\n", [(-1,-1,2,""),(-1,-1,1,"")]
    yield b"1. a\n39. b\n6) c", [(-1,1,0,"a"),(-1,2,0,"b"),(-1,6,0,"c")]
    yield b"abc\n1. y", [(-1,1,0,"y")]
    yield b"1. a\n2. b\n\n- [x] c", [(-1,1,0,"a"),(-1,2,0,"b"),(-1,-1,2,"c")]
    for data in (b"abc\n2. y", b"1000000000. no", b"-no", b"***", b"- - -", b"    - x", b"~~~\n- hidden\n~~~"):
        yield data, []


class ListHTML(HTMLParser):
    def __init__(self):
        super().__init__()
        self.items = 0
        self.active = False
        self.code = []

    def handle_starttag(self, tag, attrs):
        if tag == "li":
            self.items += 1
        if tag == "code":
            self.active = True
            self.code.append("")

    def handle_endtag(self, tag):
        if tag == "code":
            self.active = False

    def handle_data(self, data):
        if self.active:
            self.code[-1] += data


def strip_columns(line, limit):
    at = 0
    while at < len(line) and line[at] in b" \t":
        width = len(line[:at].expandtabs(4))
        if width >= limit:
            break
        at += 1
    return b" " * max(0, len(line[:at].expandtabs(4))-limit) + line[at:]


def tab_examples():
    for marker in ("-", "9.", "22)", "123."):
        for indent in range(4):
            prefix = " "*indent+marker
            for sep in ("\t", " \t", "\t ", " \t ", "\t\t", "  \t\t", " \t  \t", "\t    "):
                start = prefix+sep
                col = len(start.expandtabs(4))
                if col > len(prefix)+4:
                    pad = " "*(len(prefix)+5)
                    raw = start+"[x] *literal*\n"+pad+"- y\n"+marker+" next"
                    literal = strip_columns((" "*len(prefix)+sep).encode(),len(pad)).decode()+"[x] *literal*\n- y\n"
                    yield raw.encode(), (2, [literal])
                else:
                    for pad in (" "*col, "\t"*((col+3)//4), " "*col+"\t"):
                        raw = start+"~~~py\n"+pad+"[x] *literal*\n"+" "*col+"~~~\n"+marker+" next"
                        literal = strip_columns(pad.encode(),col).decode()+"[x] *literal*\n"
                        yield raw.encode(), (2, [literal])
    for indent in range(4):
        for pad in ("\t", " \t", "  \t", "   \t", "\t\t"):
            line = pad+"\tx\n"
            raw = "- go\n"+" "*(indent+2)+"~~~\n"+line+"  ~~~"
            yield raw.encode(), (1, [strip_columns(line.encode(),indent+2).decode()])


def code_examples():
    yield from tab_examples()
    for marker in ("- ", "+ ", "9. ", "22) "):
        for indent in range(4):
            prefix = " "*indent + marker
            pad = " "*len(prefix)
            for extra in (None, 0, 1, 2, 3):
                start = prefix if extra is None else prefix+"intro\n"+pad+" "*extra
                for fence in ("~~~", "```"):
                    for ending in ("\n", "\r\n"):
                        body = ["- inside", "  keep", "> literal", "", "*x*", fence[:2], "雪 & <x>"]
                        lines = [start+fence+"lang", *(pad+" "*(extra or 0)+s for s in body),
                                 pad+fence+fence[0], prefix+"next"]
                        data = "\n".join(lines).replace("\n", ending).encode()
                        expected = (2, ["\n".join(body)+"\n"])
                        yield data, expected
            for spaces in (4, 5, 6, 8):
                for ending in ("\n", "\r\n"):
                    lines = [prefix+" "*spaces+"[x] **raw**", pad+"    - literal", prefix+"next"]
                    yield ending.join(lines).encode(), (2, [" "*(spaces-4)+"[x] **raw**\n- literal\n"])


def fences(oracle):
    for data, expected in code_examples():
        if oracle:
            result = run([oracle], input=data, capture_output=True, check=True, timeout=5)
            html = ListHTML()
            html.feed(result.stdout.decode())
            html.close()
            assert (html.items, html.code) == expected, (data, html.code)
        yield data, expected


def blocks(scan, corpus):
    for data, expected in corpus:
        rows = scan(data)
        code = []
        for row in rows:
            if row[10] == 7:
                raw = data[row[0]:row[1]].replace(b"\r\n", b"\n")
                lines = raw.splitlines(True)
                first = b" "*(row[11]-5)+lines.pop(0) if row[11] >= 5 else b""
                limit = row[3] + min(row[11], 4)
                stripped = [strip_columns(line, limit) for line in lines]
                code.append((first+b"".join(stripped)).decode())
        actual = (sum(row[8] != 0 for row in rows), code)
        assert actual == expected, (data, actual)
    for data, expected in (
        (b"- a\n\n  b\n  - c\n\n  d\n- e", [(-1,0,b"a"),(0,0,b"b"),(0,0,b"c"),(0,0,b"d"),(-1,0,b"e")]),
        (b"- ## Hi ##\n  text\n- end", [(-1,2,b"Hi"),(0,0,b"text"),(-1,0,b"end")]),
        (b"- ~~~\n  raw\n- next", [(-1,7,b"  raw\n"),(-1,0,b"next")]),
        (b"- a\n\n      b\n\n      c\n\n  d", [(-1,0,b"a"),(0,7,b"      b\n\n      c\n"),(0,0,b"d")]),
    ):
        rows = scan(data)
        assert [(r[5],r[10],data[r[0]:r[1]]) for r in rows] == expected, (data, rows)
        assert rows[0][7] == (len(rows)-1 if rows[-1][8] else 0)


def separators():
    for marker in (b"- ", b"+ ", b"1. ", b"23) "):
        for extra in range(4):
            pad = b" " * (len(marker) + extra)
            for nl in (b"\n", b"\r\n"):
                for token, kind in ((b"=", 1), (b"===", 1), (b"-", 2), (b"--", 2), (b"---", 2)):
                    data = nl.join((marker+b"Title  ", pad+token+b" \t", marker+b"Next"))
                    yield data, [(-1, kind, b"Title"), (-1, 0, b"Next")]
                for token in (b"___", b"***", b"- - -"):
                    data = nl.join((marker+b"Text", pad+token, pad+b"After", marker+b"Next"))
                    yield data, [(-1, 0, b"Text"), (0, 8, token), (0, 0, b"After"), (-1, 0, b"Next")]
    yield b"- a\n  b\n  ===", [(-1, 1, b"a\n  b")]
    yield b"- a\n\n  ---", [(-1, 0, b"a"), (0, 8, b"---")]
    yield b"- a\n  - b\n    ---\n  ***\n  c", [
        (-1, 0, b"a"), (0, 2, b"b"), (0, 8, b"***"), (0, 0, b"c")]
    yield b"- a\n  - b\n  ---", [(-1, 0, b"a"), (0, 0, b"b"), (0, 8, b"---")]
    yield b"- a\n  - b\n  ===", [(-1, 0, b"a"), (0, 0, b"b\n  ===")]
    yield b"- a\n      ===", [(-1, 0, b"a\n      ===")]
    yield b"- a\n---", [(-1, 0, b"a")]
    yield b"- ***", [(-1, 8, b"***")]
    yield b"1. ---", [(-1, 8, b"---")]
    yield b"- # a\n  ---", [(-1, 1, b"a"), (0, 8, b"---")]
    yield b"- a\n\n  b\n  ---", [(-1, 0, b"a"), (0, 2, b"b")]
    yield b"- a\n\t===\n\t___", [(-1, 1, b"a"), (0, 8, b"___")]


class ListBlocks(HTMLParser):
    def __init__(self):
        super().__init__()
        self.stack = []
        self.events = []
        self.count = 0

    def handle_starttag(self, tag, attrs):
        if tag == "li":
            self.stack.append(self.count)
            self.count += 1
        if self.stack and tag in ("h1", "h2", "hr"):
            self.events.append((self.stack[-1], {"h1": 1, "h2": 2, "hr": 8}[tag]))

    def handle_endtag(self, tag):
        if tag == "li":
            self.stack.pop()


def check_separators(oracle):
    for data, rows in separators():
        html = None
        if oracle:
            html = ListBlocks()
            html.feed(run([oracle], input=data, capture_output=True, check=True, timeout=5).stdout.decode())
            html.close()
        yield data, rows, html


def compare_blocks(rows, html, data):
    owners = {}
    events = []
    for i, row in enumerate(rows):
        if row[8]:
            owners[i] = len(owners)
        if row[10]:
            owner = i if row[8] else row[5]
            events.append((owners[owner], row[10]))
    assert (html.count, html.events) == (len(owners), events), (data, html.events, events)


def raw_html(oracle):
    pairs = [(b"<pre>", b"</pre>"), (b"<style>", b"</style>"),
             (b"<script>", b"</script>"), (b"<textarea>", b"</textarea>"),
             (b"<!--", b"-->"), (b"<?xml", b"?>"), (b"<!DOC", b">"),
             (b"<![CDATA[", b"]]>"), (b"<div>", b""), (b"<widget>", b"")]
    for marker in (b"- ", b"1. ", b"23) "):
        pad = b" "*len(marker)
        for nl in (b"\n", b"\r\n"):
            for start, close in pairs:
                for lead in (b"", b"before"+nl+nl+pad):
                    prefix = marker+lead
                    raw = start+nl+pad+b"[hidden](target)"+nl
                    if close:
                        raw += pad+close+nl
                    src = prefix+raw+nl+pad+b"after"+nl+marker+b"tail"
                    expected = [(len(prefix), len(prefix)+len(raw))]
                    if oracle:
                        events = run([oracle, "--events"], input=src, capture_output=True,
                                     check=True, timeout=5).stdout
                        spans = re.findall(rb"(?m)^(\d+)\.\.(\d+): Start\(HtmlBlock\)", events)
                        assert [(int(a), int(b)) for a, b in spans] == expected, (src, events)
                    yield src, expected


def replay(command, corpus, special, opaque):
    def scan(data):
        result = run(command, input=data, capture_output=True, timeout=10, check=True)
        assert not result.stderr
        return list(ITEM.iter_unpack(result.stdout))

    for n,(data,expected) in enumerate(cases(),1):
        actual = []
        for start,stop,bracket,column,number,parent,group,last,marker,state,block,extra in scan(data):
            assert block == extra == 0
            assert 0 <= start <= stop <= len(data) and column > 0 and marker in b"-+*.)"
            if state:
                assert data[bracket:bracket+3] in (b"[ ]",b"[x]",b"[X]",b"[~]")
            else:
                assert bracket == 0
            actual.append((parent,number,state,data[start:stop].decode()))
        assert actual == expected, (data,expected,actual)
    rows = scan(b"-\n"*32768)
    assert len(rows) == 32768 and rows[0][7] == 32767 and rows[-1][6] == 0
    rows = scan(b"+ "*32767 + b"ok")
    assert len(rows) == 32767 and rows[-1][5] == 32765 and rows[-1][0:2] == (65534,65536)
    blocks(scan, corpus)
    for data, expected in opaque:
        rows = scan(data)
        assert [(r[0], r[1]) for r in rows if r[10] == 11] == expected, (data, rows)
        assert [data[r[0]:r[1]] for r in rows if r[10] == 0][-2:] == [b"after", b"tail"]
    assert not any(r[10] == 11 for r in scan(b"- text\n  <widget>\n  after"))
    assert [r[10] for r in scan(b"- <pre>\n  data\n- tail")] == [11, 0]
    for data, expected, html in special:
        rows = scan(data)
        actual = [(r[5], r[10], data[r[0]:r[1]]) for r in rows]
        assert actual == expected, (data, expected, actual)
        if html:
            compare_blocks(rows, html, data)
        for row in rows:
            if row[10] in (1, 2):
                assert row[11] == int(b"#" not in data)
    print(n+8+len(corpus)+len(special)+len(opaque), "list documents")


def main():
    parser = ArgumentParser()
    parser.add_argument("--oracle", type=Path, help="pulldown-cmark executable")
    oracle = parser.parse_args().oracle
    corpus = list(fences(oracle))
    special = list(check_separators(oracle))
    opaque = list(raw_html(oracle))
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"lists.kn"
        src.write_text(scanner("task { buf ar[65536];\n", DRIVER))
        for arch,runner in TARGETS:
            binary = src.with_suffix("."+arch)
            run([ROOT/"kern-cross","build",src,"--target",arch,"--io","-o",binary], check=True,timeout=30)
            print(arch,end=" ")
            replay([*runner,binary], corpus, special, opaque)


if __name__ == "__main__":
    main()
