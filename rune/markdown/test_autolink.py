"""Exercise Rune prose and inline code URL boundaries independently of Markdown syntax."""
import argparse
from ast import literal_eval
from pathlib import Path
import re
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.test_emphasis import HERE, source

DRIVER = """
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
      p=p+1;
      let e=findbyte(ar,p,n-p,0);
      md_emphasis(p,e,0);
      var q=p;
      while q<e {
        var a=e;
        if ar[p-1]==1 { a=md_code_url(p,q,e); } else { a=md_bare(p,q,e); }
        if a<e {
          store32(record_,0,a-p);
          store32(record_,4,md_bare_end-p);
          store32(record_,8,md_www);
          write(1,record_,0,12);
          q=md_bare_end;
        } else { q=e; }
      }
      store32(record_,0,0);
      store32(record_,4,0);
      store32(record_,8,0);
      write(1,record_,0,12);
      p=e+1;
    }
    return 0;
  }
}
"""


def pinned(root):
    path = root/"crates/rune-kit-core/src/markdown/autolink_tests.rs"
    excerpt = path.read_text().split("fn autolinks_after_quotes_and_ascii_punctuation()", 1)[1]
    excerpt = excerpt.split("fn preserves_explicit_links", 1)[0]
    for values in re.findall(r"for .*? in \[(.*?)\] \{", excerpt, re.S):
        for item in literal_eval("["+values+"]"):
            if isinstance(item, str):
                yield item, []
            else:
                src, label, *dest = item
                yield src, [(label, bool(dest))]


def pinned_code(root):
    path = root/"crates/rune-kit-core/src/markdown/autolink_tests.rs"
    text = path.read_text()
    good = text.split("fn autolink_code_matches_whole_span", 1)[1].split("for (src, want) in [", 1)[1]
    for src, labels in literal_eval("["+good.split("] {", 1)[0].replace("vec![", "[")+"]"):
        yield src[1:-1], [(label, False) for label in labels]
    bad = text.split("fn autolink_code_rejects_placeholders", 1)[1].split("for src in [", 1)[1]
    for src in literal_eval("["+bad.split("] {", 1)[0]+"]"):
        if src.startswith("`") and not src.startswith("```"):
            ticks = 2 if src.startswith("``") else 1
            yield src[ticks:-ticks].strip(), []


def code_cases():
    for addr in ("::", "::1", "1::", "a:b:c:d:e:f:0:1", "::ffff:192.0.2.1", "1:2:3:4:5:6:192.0.2.1"):
        label = f"http://[{addr}]:8080/a(b)"
        yield "fetch("+label+"),", [(label, False)]
    for addr in (":", ":::", "::1::2", "1:2:3:4:5:6:7:8::", "0:1:2", "::00ff:256.0.0.1",
                 "::ffff:001.0.2.1", "1:2:3:4:5:6:7:127.0.0.1", "a:::b", "0:0:0:0:0:0:0:0:"):
        yield f"http://[{addr}]/", []
    yield "http://a<"*5000+">", []
    yield "http://a<"*5000, [("http://a", False)]*5000


def cases():
    for scheme in ("http://", "HTTPS://", "HttPs://", "www."):
        for domain in ("a.b", "a.b.c", "my_host.a.b", "a.b:888", "a.b:0"):
            for prefix in ("", "雪", "«", "(", "url=", "See:"):
                for suffix in (".", "!", ");", "。", "）", "»", "…", "！", "\u200b", "\u2014"):
                    label = scheme+domain+"/a_(b)"
                    yield prefix+label+suffix, [(label, scheme == "www.")]
        for invalid in ("a..b", "a-.b-", "a.b:foo", "a_b.c", "a.b_c", "-a.b", "a.b./x"):
            yield scheme+invalid, []
        for prefix in ("word", "0", "](", "](<"):
            yield prefix+scheme+"a.b", []
    yield "www.example.com https://a.example。https://b.example", [
        ("www.example.com", True), ("https://a.example", False), ("https://b.example", False)]
    yield "http://localhost:9090", [("http://localhost:9090", False)]
    yield "www.example", []
    yield "www.a!"*10000 + "www.a.b", [("www.a.b", True)]
    yield '<a href="https://example.com/">click</a>', []
    yield "<img src=https://example.com>", []
    yield "https://example.com/path&entity;", [("https://example.com/path", False)]
    yield "https://a.b/" + ")"*65000, [("https://a.b/", False)]


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--rune", type=Path)
    args = parser.parse_args()
    rows = list(cases())
    if args.rune:
        rows.extend(pinned(args.rune))
    prose = len(rows)
    rows.extend(code_cases())
    if args.rune:
        rows.extend(pinned_code(args.rune))
    data = b"\0".join(bytes([2 if i < prose else 1])+text.encode()
                      for i, (text, _) in enumerate(rows))
    expected = bytearray()
    for text, links in rows:
        p = 0
        for label, www in links:
            a = text.encode().index(label.encode(), p)
            p = a+len(label.encode())
            expected.extend(pack("<III", a, p, www))
        expected.extend(bytes(12))
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"bare.kn"
        code = source(DRIVER).replace("task {", (HERE/"autolink_layout.kn").read_text()
                                      +"task { buf record_[12];"+(HERE/"autolink_storage.kn").read_text()
                                      +(HERE/"code_url_storage.kn").read_text())
        src.write_text(code.replace(DRIVER, (HERE/"autolink.kn").read_text()
                                    +(HERE/"code_url.kn").read_text()+DRIVER))
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("."+arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags, "-o", binary],
                    check=True, timeout=30)
                out = run([*runner, binary], input=data, check=True, capture_output=True, timeout=20).stdout
                if out != expected:
                    pos = 0
                    for text, links in rows:
                        end = pos + 12*(len(links)+1)
                        assert out[pos:end] == expected[pos:end], (text[:100], links, out[pos:end])
                        pos = end
                    raise AssertionError("trailing URL records")
                print(arch, "optimized" if flags else "direct", prose, "prose and", len(rows)-prose, "inline code URL cases")


if __name__ == "__main__":
    main()
