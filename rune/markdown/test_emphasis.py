"""Check byte styles against pulldown-cmark and exercise reused scratch space."""
import argparse
from hashlib import sha256
from itertools import product
from pathlib import Path
import random
import re
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
# Hash each input and its visible bytes with style bits, in generator order.
# Recorded from the HTML output of pulldown-cmark 0.13.6 with -S.
REFERENCE = "aa3ed694f9c807270fbe65faeb3ccbcd08f09d4d9cfefdb5384c5f449aea0005"
DRIVER = """
  proc main() {
    var n = 0;
    var more = 1;
    while n < len(ar) && more == 1 {
      let got = read(0,ar,n,len(ar)-n);
      if got == 0 { more = 0; }
      n = n+got;
    }
    var p = 0;
    while p < n {
      let end = findbyte(ar,p,n-p,0);
      md_emphasis(p,end,0);
      write(1,md_style,0,end-p);
      p = end+1;
    }
    return 0;
  }
}
"""


def source(driver=DRIVER, *, document=False):
    def part(name):
        return (HERE / (name+".kn")).read_text()

    layout = "".join(block+"\n" for block in part("inline_layout").split("\n\n")
                     if block.startswith(("fn md_punctuation", "layout MarkdownOffset", "fn md_space_char")))
    header = (layout + part("punctuation") + part("emphasis_layout")
              + "task { buf ar[2097152];\n" + part("inline_storage") + part("emphasis_storage"))
    inline = (part("inline").split("  # Normalize into", 1)[0] + part("entities") + part("entity")
              + part("folds") + part("references") + part("inline_html") + part("links") + part("emphasis"))
    if document:
        from rune.markdown.harness import scanner
        return scanner(header + part("walk_storage"), inline + part("reference_document") + driver, stream=True)
    return header + part("run") + part("html_tag") + inline + driver


def inputs():
    for a, b, c in product(range(1, 10), repeat=3):
        for left, mid, right in product("*_", repeat=3):
            yield left*a + "a" + mid*b + "b" + right*c
    chars = ["a", "雪", "!", "。", "💡", " ", "\u00a0", "\u2003", "©", "α"]
    for x, y, marker in product(chars, chars, ["*", "_", "**", "__"]):
        yield x + marker + y + "a" + y + marker + x
    rng = random.Random(913)
    tokens = chars + ["*", "**", "***", "_", "__", "___"] * 4
    for _ in range(10000):
        yield "".join(rng.choices(tokens, k=rng.randrange(3, 36)))

    for x, y, marker in product(chars, chars, ["~", "~~", "~~~"]):
        yield x + marker + y + "a" + y + marker + x
    for a, b, c, d in product(["*", "**", "_", "__", "~", "~~", "~~~"], repeat=4):
        if "~" in a+b+c+d:
            yield a+"a"+b+"b"+c+"c"+d
    tokens.extend(["~", "~~", "~~~"] * 6)
    for _ in range(12000):
        yield "".join(rng.choices(tokens, k=rng.randrange(3, 36)))


def oracle_cases(binary, sources):
    out = run([binary, "-S"], input=b"\n\n".join(sources), check=True, timeout=20, capture_output=True)
    rows = re.findall(rb"<p>(.*?)</p>", out.stdout)
    for raw, row in zip(sources, rows, strict=True):
        bold = italic = strike = 0
        result = []
        for token in re.split(rb"(</?(?:em|strong|del)>)", row):
            if token == b"<em>":
                italic += 1
            elif token == b"</em>":
                italic -= 1
            elif token == b"<strong>":
                bold += 1
            elif token == b"</strong>":
                bold -= 1
            elif token == b"<del>":
                strike += 1
            elif token == b"</del>":
                strike -= 1
            else:
                mask = int(bold > 0)+2*int(italic > 0)+8*int(strike > 0)
                result.extend((b, mask) for b in token)
        yield raw, result


def tag_inputs():
    for name,attr,close in product(("a", "T5", "X-y", "baseX", "/span", "n:tag", "0a"),
                                  ("", " ", " disabled", " :x=2", " a='hi > 雪'", ' a = "x\ny"',
                                   " a=\tbad", " a=b=c", " x=1\ny='2'", " \n more", " a='?", " .b"),
                                  (">", "/>", " />", "")):
        yield ("a <"+name+attr+close+" z").encode()
    for a,b in product(("<!--", "<?", "<![CDATA[", "<!DECL", "<!-", "<!!", "<![cdata["),
                       ("-->", "?>", "]]>", ">", "x]", "x]>","?x>")):
        yield ("a "+a+b+" z").encode()


def expected_tags(binary):
    rows=list(tag_inputs())
    if not binary:
        yield from ((row, None) for row in rows)
        return
    wire=b"\n\n".join(rows)
    events=run([binary,"--events"],input=wire,capture_output=True,check=True,timeout=5).stdout
    masks=bytearray(len(wire))
    for start,end in re.findall(rb"(?m)^(\d+)\.\.(\d+): InlineHtml\(",events):
        masks[int(start):int(end)]=b"\4"*(int(end)-int(start))
    start=0
    for row in rows:
        yield row,bytes(masks[start:start+len(row)])
        start+=len(row)+2


def cases():
    for tag in (b"<name>", b"</span >", b"<x-y :id=2 enabled />", b"<x a='> **'>",
                b"<tag\nvalue = 'snow'>", b"<!-- ** -->", b"<?x?>", b"<!DOCTYPE x>",
                b"<![CDATA[**]]>", b"<!-->", b"<tag a='[x](url)'>"):
        yield b"**left"+tag+b"right**", [(b, 1) for b in b"leftright"]
    for raw in (b"<x:y>", b"<not_valid>", b"<a !>", b"<a x=>", b"<a x='open>",
                b"<!--"*16384, b"<?"*32768, b"<![CDATA["*7200, b"<!x"*21000):
        yield raw, [(b, 0) for b in raw]
    for raw, styles in [(b"", ""), (b"***a***", "4443444"), (b"a_b_c", "00000"),
                        (b"**x", "000"), (b"*a **b** c*", "42244344224"),
                        (b"\\*x*", "0000"), (b"*`**`*", "422224"),
                        (b"_a\nb_", "42224"), (b"**x**", "44144"),
                        (b"~x~", "484"), (b"~~x~~", "44844"), (b"~x~~", "0000"),
                        (b"\\~x~", "0000"), (b"~~`~`~~", "4488844"),
                        (b"~"*65536, "0"*65536),
                        (b"*"*65536, "0"*65536),
                        (b"*"*32767+b"xx"+b"*"*32767, "4"*32767+"33"+"4"*32767)]:
        yield raw, [(b, int(s)) for b, s in zip(raw, styles, strict=True) if s != "4"]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    checks = list(cases())
    tags = list(expected_tags(args.oracle))
    first_tag = len(checks)
    checks.extend((raw, None) for raw, _ in tags)
    local = len(checks)
    sources = [("P "+body+" Q").encode() for body in inputs()]
    if args.oracle:
        checks.extend(oracle_cases(args.oracle, sources))
    else:
        checks.extend((raw, None) for raw in sources)
    data = b"\0".join(raw for raw, _ in checks)
    assert len(data) < 2097152
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "emphasis.kn"
        rules = (HERE / "emphasis_layout.kn").read_text()
        for rule, args_ in (("flanking", "marker,prev,next"), ("decoration", "bold,italic,strike")):
            src.write_text(rules + f"fn main({args_}) = md_{rule}({args_})\n")
            run([ROOT / "kern", "check", src, "--spec", HERE / f"{rule}.spec.kn"], check=True)
        src.write_text(source())
        for arch, runner in TARGETS:
            binary = src.with_suffix("."+arch)
            run([ROOT / "kern-cross", "build", src, "--target", arch, "--io", "-o", binary],
                check=True, timeout=30)
            out = run([*runner, binary], input=data, capture_output=True, timeout=15, check=True)
            pos = 0
            digest = sha256()
            tag_digest = sha256()
            for i, (raw, expected) in enumerate(checks):
                masks = out.stdout[pos:pos+len(raw)]
                actual = [(b, v) for b, v in zip(raw, masks, strict=True) if v != 4]
                if expected is not None:
                    assert actual == expected, (arch, raw[:100], actual[:60], expected[:60])
                if first_tag <= i < local:
                    tag_digest.update(raw+b"\0"+masks)
                    if args.oracle:
                        assert masks == tags[i-first_tag][1], (arch, raw, masks)
                if i >= local:
                    digest.update(raw+b"\0"+bytes(x for pair in actual for x in pair)+b"\0")
                pos += len(raw)
            assert pos == len(out.stdout)
            assert tag_digest.hexdigest() == "93a419d1060dcb4ec41192212c465654d504b863d7171bea17fc4a79b200f4d0", arch
            assert digest.hexdigest() == REFERENCE, arch
            for invalid in (b"*"*65537, b"*\xf0*"):
                bad = run([*runner, binary], input=invalid, capture_output=True, timeout=5)
                assert bad.returncode == 2 and not bad.stdout
            print(arch, len(checks), "emphasis cases and two rejections")


if __name__ == "__main__":
    main()
