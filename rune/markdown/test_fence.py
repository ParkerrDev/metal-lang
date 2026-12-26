"""Replay language tags and streamed closure against Rune's pinned parser."""
import argparse
from hashlib import sha256
from html.entities import html5
from itertools import product
from pathlib import Path
from random import Random
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.test_emphasis import HERE, source

# Rune 6310d14246e7 parser/tags.rs and pulldown-cmark 0.13.6.
REFERENCE = "988a8450a6a45e103a46e377c390567f3bcaf5f98ff4150df1b5a25f8fcd9d08"
DRIVER = """
  proc emit_fence(opener,body,stop) {
    record_[0]=md_fence_info(opener,body,stop);
    record_[1]=md_closed;
    store32(record_,2,md_language_n);
    write(1,record_,0,6);
    write(1,md_language,0,md_language_n);
    return 0;
  }

  proc item_fence(i) {
    if md_items[i].block==7 {
      emit_fence(md_item_opener[i],md_items[i].start,md_items[i].stop);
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
      if e-p>65536 || utf8(ar,p,e-p)!=e { fail("invalid document"); }
      md_refs_begin(262144);
      md_begin(p,e,n);
      while md_ref_step(0)==1 {
        check_table();
        if md_kind==1 { md_emphasis(md_start,md_stop,0); }
        if md_level>6 || md_indent>4 || md_keep>md_depth { fail("invalid block"); }
        if md_kind==2 { emit_fence(md_opener,md_start,md_stop); }
        if md_kind==5 {
          var i=0;
          while i<md_count {
            item_fence(i);
            if md_items[i].block==10 {
              md_walk_begin(i);
              var event=md_walk_next(0);
              while event!=0 {
                if event==1 && md_kind==2 { emit_fence(md_opener,md_start,md_stop); }
                if event==4 { item_fence(md_walk_index[md_walk_level]-1); }
                event=md_walk_next(0);
              }
              md_walk_done();
            }
            i=i+1;
          }
        }
      }
      record_[0]=255;
      write(1,record_,0,1);
      p=e+1;
    }
    return 0;
  }
}
"""


def program():
    storage = (HERE / "fence_storage.kn").read_text()
    driver = (HERE / "fence.kn").read_text() + DRIVER
    return source(driver, document=True).replace("task {", "task { buf record_[6];\n" + storage)


def cases():
    tags = ["", " rust,ignore", 'ts title="a.ts"', "dIFf", "PatCH", "mErMaiD",
            "D&#73;FF", "diff&#44;x", "diff&nbsp;x", "patch\\,test", "a\\&amp;",
            "雪\u2003lang", "🦀", "a\rb", "\t\x0b\x0cgo", ",rust", "rust+test"]
    for (prefix, pad), marker, tag, end in product(
            [("", ""), ("  ", ""), ("- ", "  "), ("> ", "> "), ("1. ", "   ")],
            ["```", "~~~~"], tags, ["", "\n", "\n{0}a\n{0}{1}", "\n{0}{1}\t",
                                       "\r\n{0}{1}  \r\n", "\n{0}  > {1}\u2003", "\n{0}{1}x"]):
        yield prefix + marker + tag + end.format(pad, marker)
    for c in range(0x3001):
        if chr(c).isspace():
            yield f"~~~mermaid{chr(c)}label\n~~~"
            yield f"~~~patch&#{c};label\n~~~"
    for name in sorted(html5):
        if name.endswith(";"):
            yield f"~~~a&{name}b\n~~~"
    for marker in ("```", "~~~~"):
        body = f"{marker}diff,example\n+new\n-old\n{marker}{marker}  \n"
        for i in range(1, len(body)+1):
            yield body[:i]
    yield "    text\n\n~~~diff\n~~~\n\n    tail"
    yield "- ~~~rust\n  a\n  ~~~\n- ~~~diff\n  b\n-     code\n"
    yield "~~~" + "x"*65533
    rng = Random(1)
    containers = [("", ""), ("> ", "> "), ("1. ", "   "), ("- ", "  "),
                  ("> - ", ">   "), ("- > ", "  > ")]
    tokens = ["a", "α", "β", "\u2003", "&#44;", "&amp;", ",", "\\", "\t", "\r",
              "🦀", " ", "&nbsp;", "&#xA;", "dIfF"]
    for _ in range(12000):
        prefix, pad = rng.choice(containers)
        marker = rng.choice(["```", "~~~", "~~~~~", "````"])
        tag = "".join(rng.choices(tokens, k=rng.randint(0, 10)))
        end = rng.choice([marker, marker+" ", marker+"\t", " > "+marker, marker+"\r",
                          "    "+marker, marker[:-1], ""])
        yield prefix+marker+tag+"\n"+pad+"x\n"+pad+end+rng.choice(["", "\n", "\n\n", "\nnext"])


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    oracle = parser.parse_args().oracle
    docs = list(cases())
    data = b"".join(doc.encode()+b"\0" for doc in docs)
    assert len(data)+65536 < 2097152
    expected = None
    if oracle:
        expected = run([oracle], input=data, capture_output=True, check=True, timeout=30).stdout
    with TemporaryDirectory() as temp:
        src = Path(temp) / "info.kn"
        src.write_text(program())
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("."+arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags, "-o", binary],
                    check=True, timeout=30)
                got = run([*runner, binary], input=data, capture_output=True, check=True, timeout=30)
                assert not got.stderr
                if expected is not None and got.stdout != expected:
                    pairs = enumerate(zip(got.stdout, expected))
                    offset = next((i for i, (a, b) in pairs if a != b), min(len(got.stdout), len(expected)))
                    raise AssertionError((arch, flags, offset, got.stdout[offset:offset+42], expected[offset:offset+42]))
                digest = sha256(data+got.stdout).hexdigest()
                assert digest == REFERENCE, digest
                print(arch, "optimized" if flags else "direct", len(docs), "fence documents")


if __name__ == "__main__":
    main()
