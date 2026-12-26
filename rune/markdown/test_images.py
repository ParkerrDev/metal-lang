"""Check image boundaries, decoded targets and titles against the pinned parser."""
import argparse
from hashlib import sha256
from itertools import product
from pathlib import Path
from random import Random
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.test_links import DRIVER, oracle, records, source

REFERENCE = "03bdcefdc2df049480100bcaff887a2bb618ccbfec1060ba226aefbf46e632d3"
IMAGES = """
  proc emit_images(s,e) {
    var p = s;
    var count = 0;
    while p < e {
      let k = md_image_at[p-s]-1;
      if k >= 0 {
        let first = md_images[k].FIELD_START;
        let size = md_images[k].FIELD_END-first;
        let close_ = md_images[k].close;
        let stop = md_images[k].stop;
        if md_images[k].start != p || p+2 > close_ || close_ >= stop || stop > e ||
           ar[p] != 33 || ar[p+1] != 91 || ar[close_] != 93 ||
           md_image_at[close_-s] != 0-k-1 || md_style[p-s] != 4 ||
           md_style[close_-s] != 4 { fail("bad image interval"); }
        store32(record_,0,p);
        store32(record_,4,stop);
        store32(record_,8,size);
        write(1,record_,0,12);
        write(1,md_urls,first,size);
        count = count+1;
      }
      p = p+1;
    }
    if count != md_image_count { fail("lost image"); }
    return 0;
  }
"""


def cases():
    for alt, target, title in product(
            ("", "abc", "雪", "**bold**", "a [b]", r"a\]b", "[x](url)", "![nested](n)",
             "<i>text</i>", "line\nbreak", "&amp;"),
            ("", "u", "a&amp;b", "<a b>", "a(b)c", "a b", r"q\)", "bad(", "<open"),
            ("", " 'hint'", ' "title"', " (hint)", " 'open")):
        yield f"![{alt}]({target}{title})"
    for alt in ("abc", r"e\]e", "**styled**", "雪"):
        for left, right in (("[", "](/link)"), ("**", "**"), ("~~", "~~"), ("\\", ""), ("<x a='", "'>")):
            yield f"{left}![{alt}](a){right}"

    rng = Random(44)
    for _ in range(3000):
        label = rng.choice(["a", "!", "é", "[", "[nested]", "x](url)", "[u](url)", "<https://a>",
                            "<em>x</em>", "![nested](b)", r"x\]", "![partial", "abc **", "![inner]()"])
        for _ in range(rng.randrange(1, 6)):
            wrapper = rng.choice(["[{}](/link)", "![{}](image)", "**{}**", "~~~{}~~~", "**x** {} *x*",
                                  "![{}](a 'title')", "[{}]", "{} ![b](c)", "{}[z](x)", "![{}]()",
                                  "![{}](<snow 雪>)"])
            label = wrapper.format(label)
        yield label


def title_cases():
    for i, hint in enumerate(("", "雪 🐈", "&amp; &#x2603; &NotEqualTilde;", r"\&amp; \\ \*",
                              "a\n  b", "a\r\n  b", "a\r\tb", "long"*24)):
        for left, right in (('"', '"'), ("'", "'"), ("(", ")")):
            title = left + hint + right
            key = f"r{i}x{ord(left)}"
            yield f"![a](u {title}) ![plain](p) ![b](<a b> {title})"
            yield f"![x][{key}] ![{key}][] ![{key}]\n\n[{key}]: <a b>\n  {title}"
    yield r"""![a](u 'it\'s') ![b](u "a\"b") ![c](u (a\)b))"""
    yield "![![inner](i 'inside')](o 'outside') [![wrapped](z 'hint')](link)"
    yield "[dup]: one 'first'\n[dup]: two 'second'\n\n![dup] ![none](<> '')"
    yield "[fallback]: x\n'no' junk\n\n![fallback]"


def check_titles(path, binary):
    rows = [row.encode() for row in title_cases()]
    data = b"\0\0".join(rows)
    expected = oracle(binary, rows, "Image", titles=True) if binary else None
    driver = IMAGES.replace("FIELD_START", "limit").replace("FIELD_END", "title_end")
    driver += DRIVER[DRIVER.index("  proc main()"):].replace("md_emphasis(p,e,0);\n      emit_links();", """
      md_refs_begin(262144);
      md_begin(p,e,n);
      while md_ref_step(1)==1 {
        check_table();
        if md_level>6 || md_indent>4 || md_keep>md_depth { fail("invalid block"); }
      }
      md_begin(p,e,n);
      while md_ref_step(0)==1 {
        if md_kind==1 {
          md_emphasis(md_start,md_stop,0);
          emit_images(md_start,md_stop);
        }
      }""")
    path.write_text(source(driver, document=True).replace("task {", "task { buf record_[12];"))
    for arch, runner in TARGETS:
        exe = path.with_suffix("."+arch)
        run([ROOT/"kern-cross", "build", path, "--target", arch, "--io", "-o", exe], check=True)
        out = run([*runner, exe], input=data, check=True, stdout=-1, timeout=10).stdout
        if expected is not None:
            for a, b in zip(records(out), records(expected), strict=True):
                assert a == b, (data[a[0]:a[1]], a, b)
        print(arch, len(list(records(out))), "image titles", sha256(out).hexdigest())
        assert sha256(out).hexdigest() == "9e0775c27d943bdd9f03f9a53fbde0d9333c74fb32a1ec5bdc0afeca3b06bce0"

        # More decoded output than the entire arena. Copies per use would overflow.
        title = b"t"*60000
        repeated = b"![r] "*12 + b"\n\n[r]: u '" + title + b"'"
        full = b"![a](u '" + b"x"*(65536-len(b"![a](u '')")) + b"')"
        result = run([*runner, exe], input=repeated+b"\0"+full, stdout=-1, check=True, timeout=10)
        assert [v for _, _, v in records(result.stdout)] == [title]*12 + [full[8:-2]]


def check_missing_layout(path):
    here = Path(__file__).parent
    rule = (here/"missing_layout.kn").read_text() + "\nfn main(m,n) = md_missing_nodes(m,n)\n"
    check = [ROOT/"kern-cross", "check", path, "--strict", "--laws", here/"missing_layout.laws.kn"]
    path.write_text(rule)
    run(check, check=True, timeout=30)
    for mutant in (rule.replace("3-mode", "3"), rule.replace("amount==0", "amount==1")):
        path.write_text(mutant)
        result = run(check, capture_output=True, timeout=30)
        assert result.returncode == 1 and b"E34" in result.stderr


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    rows = [("P "+text+" Q").encode() for text in cases()]
    expected = oracle(args.oracle, rows, "Image") if args.oracle else None
    emitter = IMAGES.replace("FIELD_START", "url").replace("FIELD_END", "limit")
    driver = emitter+DRIVER[DRIVER.index("  proc main()"):].replace("emit_links();", "emit_images(p,e);")
    with TemporaryDirectory() as tmp:
        check_missing_layout(Path(tmp)/"missing.kn")
        check_titles(Path(tmp)/"titles.kn", args.oracle)
        path = Path(tmp)/"images.kn"
        path.write_text(source(driver).replace("task {", "task { buf record_[12];"))
        for arch, runner in TARGETS:
            exe = path.with_suffix("."+arch)
            run([ROOT/"kern-cross", "build", path, "--target", arch, "--io", "-o", exe], check=True)
            data = b"\0\0".join(rows)
            out = run([*runner, exe], input=data, check=True, capture_output=True, timeout=10).stdout
            if expected is not None and out != expected:
                for a, b in zip(records(out), records(expected), strict=True):
                    if a != b:
                        p = min(a[0], b[0])
                        raise AssertionError((data[p:p+60], a, b))
            print(arch, len(rows), "paragraphs", len(list(records(out))), "images", sha256(out).hexdigest())
            assert sha256(out).hexdigest() == REFERENCE
            dense = b"![]()"*13107
            result = run([*runner, exe], input=dense, check=True, capture_output=True, timeout=10)
            assert len(list(records(result.stdout))) == 13107


if __name__ == "__main__":
    main()
