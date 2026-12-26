"""Compare inline link source intervals and exact targets with pulldown-cmark."""
import argparse
from ast import literal_eval
from hashlib import sha256
from html.entities import html5
from itertools import product
import json
from pathlib import Path
import re
from struct import pack, unpack_from
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.test_emphasis import HERE, source

REFERENCE = 'f7f8cbcd6b4238679897766ffaa9897c0f877f42914461be1d6af29504b7fbcd'
DRIVER = """
  proc emit_links() {
    var i=0;
    while i<md_link_count {
      let start=md_links[i].url;
      let size=md_links[i].limit-start;
      store32(record_,0,md_links[i].start);
      store32(record_,4,md_links[i].stop);
      store32(record_,8,size);
      write(1,record_,0,12);
      write(1,md_urls,start,size);
      i=i+1;
    }
    return 0;
  }

  proc main() {
    var n=0;
    var more=1;
    while n<len(ar) && more==1 {
      let got=read(0,ar,n,len(ar)-n);
      if got==0 { more=0; }
      n=n+got;
    }
    var p=0;
    while p<n {
      let e=findbyte(ar,p,n-p,0);
      md_emphasis(p,e,0);
      emit_links();
      p=e+1;
    }
    return 0;
  }
}
"""


def cases():
    labels = ["雪", "**bold**", "_label_", "~~old~~", "a [b] c", r"a\]b", "`a]b`", "", "a *b"]
    urls = ["", "abc", "url(a(b))", r"x\(y\)", "<a b>", "<a\\>b>", "α", "q?a=1&amp;b=2",
            "https://a/**x**", "x&#47;y", r"escape\&amp;", "bad(", "bad)", "<bad", "a b"]
    titles = ["", " 'title'", ' "title"', ' "escaped\\"label"', " (title)", " (bad(nest))", " 'open"]
    for label, url, title in product(labels, urls, titles):
        yield f"[{label}]({url}{title})"
    for name in sorted(html5):
        if name.endswith(";"):
            yield f"[x](u&{name}v)"
    for cp in [0, 1, 31, 32, 127, 128, 256, 2047, 2048, 55296, 65535, 65536, 1114111, 1114112, 9999999]:
        for ref in (f"#{cp}", f"#x{cp:x}", f"#X{cp:X}"):
            yield f"[x](u&{ref};v)"
    for local, domain in product(["x", "a+b", "a_b", "a!b", "a.b", "", "a:b", "a b"],
                                 ["x", "example.org", "a-b.x", "-a", "a-", "a..b", "x"*63, "x"*64]):
        yield f"<{local}@{domain}>"
    for n in range(40):
        yield "[x](" + "("*n + "a" + ")"*n + ")"
        yield "<"+"a"*n+":abc>"
    for s in ("[outer [inner](x)](z)", "[one](x)[two](y)", r"\[escaped](a)", "`[code](c)`",
              "[a](<x> \"t\")", "![image](path)", "[a](u\n 'title')", "x <https://a/b?q=1&amp;x=2>",
              "x <abc+123:雪> [bad](a b) [ok](d)", "~~[x](a)~~", "x [bad](q [inner](foo)"):
        yield s


def oracle(binary, rows, tag="Link", *, titles=False):
    data = b"\n\n".join(rows)
    events = run([binary, "--events", "-S"], input=data, check=True, capture_output=True, timeout=30)
    result = bytearray()
    string = r'"(?:[^"\\]|\\.)*"'
    pattern = (r'^(\d+)\.\.(\d+): Start\(' + tag +
               r' \{ link_type: (Inline|Autolink|Email|Reference|Collapsed|Shortcut), dest_url: ')
    if titles:
        pattern += r'\w+\(' + string + r'\), title: '
    pattern += r'\w+\((' + string + r')\)'

    def inlined(match):
        raw = bytes(literal_eval(match[2]))[:int(match[3])]
        return match[1] + ": Inlined(" + json.dumps(raw.decode(), ensure_ascii=False) + ")"

    decoded = re.sub(r"(dest_url|title): Inlined\(InlineStr \{ inner: (\[.*?\]), len: (\d+) \}\)",
                     inlined, events.stdout.decode())
    for a, b, kind, url in re.findall(pattern, decoded, re.M):
        url = literal_eval(re.sub(r'\\u\{(\w+)\}', lambda m: "\\U"+m[1].zfill(8), url)).encode()
        # Collapsed events omit the consumed empty brackets from their range.
        if kind == "Collapsed":
            assert data[int(b):int(b)+2] == b"[]"
            b = int(b)+2
        result.extend(pack("<III", int(a), int(b), len(url)) + url)
    assert len(result) and events.stdout.count(b"Start("+tag.encode()+b" {") == sum(1 for _ in records(result))
    return result


def records(data):
    p = 0
    while p < len(data):
        a, b, n = unpack_from("<III", data, p)
        p += 12
        yield a, b, data[p:p+n]
        p += n
    assert p == len(data)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    rows = [("P "+s+" Q").encode() for s in cases()]
    # Two zeros keep the global offsets identical to blank-line separated input.
    data = b"\0\0".join(rows)
    assert len(data) < 2097152
    expected = oracle(args.oracle, rows) if args.oracle else None
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"links.kn"
        rules = (HERE/"emphasis_layout.kn").read_text()
        src.write_text(rules + "fn main(c) = md_alpha(c)\n")
        run([ROOT/"kern", "check", src, "--spec", HERE/"scheme.spec.kn"], check=True)
        src.write_text(source(DRIVER).replace("task {", "task { buf record_[12];"))
        for arch, runner in TARGETS:
            binary = src.with_suffix("."+arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", "-o", binary],
                check=True, timeout=30)
            out = run([*runner, binary], input=data, check=True, capture_output=True, timeout=30).stdout
            if expected is not None and expected != out:
                for a, b in zip(records(expected), records(out), strict=True):
                    if a != b:
                        off = min(a[0], b[0])
                        raise AssertionError((data[max(0,off-10):off+80], a, b))
            assert sha256(out).hexdigest() == REFERENCE
            assert len(list(records(run([*runner, binary], input=b"[]()"*16384, check=True,
                                        capture_output=True, timeout=10).stdout))) == 16384
            print(arch, len(rows), "paragraphs", len(list(records(out))), "links and maximum count")


if __name__ == "__main__":
    main()
