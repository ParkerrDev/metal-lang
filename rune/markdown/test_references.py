"""Replay independent documents through both passes of the Markdown scanner."""
import argparse
from hashlib import sha256
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.test_links import DRIVER, HERE, oracle, records, source


REFERENCE = "27507534bb5a80a93252d180aaca081e58049e5291ba2f6890790a79eb7801a0"


def program():
    driver = DRIVER.replace("md_emphasis(p,e,0);\n      emit_links();", """
      if e-p>65536 || utf8(ar,p,e-p)!=e { fail("invalid document"); }
      copybytes(source_copy,0,ar,p,e-p);
      md_refs_begin(262144);
      md_begin(p,e,n);
      while md_ref_step(1)==1 {
        check_table();
        if md_level>6 || md_indent>4 || md_keep>md_depth { fail("invalid block"); }
      }
      md_begin(p,e,n);
      while md_ref_step(0)==1 {
        if md_kind==5 {
          var i=0;
          while i<md_count {
            emit_task(i,p);
            if md_items[i].block==10 {
              md_walk_begin(i);
              var step=md_walk_next(0);
              while step!=0 {
                if step==4 { emit_task(md_walk_index[md_walk_level]-1,p); }
                if step==5 { emit_task(md_walk_row[md_walk_level],p); }
                step=md_walk_next(0);
              }
              md_walk_done();
              let size=md_items[i].stop-md_items[i].start;
              store32(record_,0,md_item_depth[i]);
              store32(record_,4,md_items[i].extra);
              store32(record_,8,size);
              write(1,record_,0,12);
              write(1,ar,md_items[i].start,size);
            }
            if md_items[i].block==9 {
              md_item_table(i);
              let start=md_items[i].start;
              let stop=md_items[i].stop;
              var row=start;
              while row<stop {
                row=md_row_range(row,start,stop);
                var k=0;
                while k<md_columns {
                  md_emphasis(md_cell_start[k],md_cell_stop[k],0);
                  emit_links();
                  k=k+1;
                }
              }
            }
            i=i+1;
          }
        }
        if md_kind==1 || md_kind==3 {
          md_emphasis(md_start,md_stop,0);
          emit_links();
        }
      }
      if cmpbytes(source_copy,0,ar,p,e-p)!=0 { fail("document changed"); }
    """)
    driver = """
  proc emit_task(i,base_) {
    if md_items[i].state==0 { return 0; }
    let at_=md_task_source(md_items[i].bracket);
    store32(record_,0,at_-base_);
    store32(record_,4,md_items[i].state);
    store32(record_,8,0);
    write(1,record_,0,12);
    return 0;
  }
""" + driver
    return source(driver, document=True).replace("task {", "task { buf record_[12]; buf source_copy[65536];")


def documents():
    yield ("[full][a] [A] [a][] [a][unknown] [a](inline) [a][a] [**x**][a] "
           "\\[a] `[a]` [a] [empty]\n\n[a]: <a b&amp;c> 'title'\n[A]: ignored\n[empty]: <>")
    yield "[a] [b] [c] [d]\n\n[b]: /b\nremaining [b]\n\n[c]: /c junk\n\n```\n[d]: /d\n```"
    yield "[a] [x][a] [a][]\n\n[z]: /z\n\n[z]"
    yield "[A B] [X][a\tb] [a\nb] [x][ a    b ] [a\\]]\n\n[ a  B ]: ab\n[a\\]]: /close"
    yield "[a]: /a\n===\n\n[a]\n\n[b]: /b\n---\n\n[b]\n\n[c]: /c\nHeading [c]\n===\n"
    yield "# [a]: /fake\n\n[a] [b]\n\n[b]: /real"
    for title in ("", ' "title"', " (note)", " 'a\\'b'", '\n  "title"', '\n"bad', ' "bad', " junk"):
        for target in ("x", "<a b>", "a(b(c))", "a\\)b", "a&amp;b", "\n   /other", "<>"):
            yield f"[x] [fallback]\n\n[x]: {target}{title}\n\n[fallback]: f"
    for n in (499, 500, 998, 999, 1000):
        key = "é"*n
        yield f"[{key}] [fallback]\n\n[{key}]: /limit\n\n[fallback]: f"
    yield "["+"a"*12000+"]\n\n["+"a"*12000+"]: /long"
    rows = (HERE/"folds.kn").read_text().split('"')[1::2]
    pairs = []
    for row in rows:
        for i in range(0, len(row), 24):
            c, *fold = [int(row[j:j+6]) for j in range(i, i+24, 6)]
            pairs.append((f"[{c} {''.join(chr(x) for x in fold if x)}]", f"[{c} {chr(c)}]: /{c}"))
    assert len(pairs) == 1580
    for start in range(0, len(pairs), 200):
        labels, defs = zip(*pairs[start:start+200])
        yield " ".join(labels)+"\n\n"+"\n".join(defs)


def task_offsets(replay):
    count = 0
    for prefix in (b"", b"> ", b">> ", b">\t", b"- > ", b"> - > ", b"- > - > ", b"- > "*64):
        for marker, state in ((b"[ ]", 1), (b"[X]", 2), (b"[~]", 3)):
            for newline in (b"\n", b"\r\n"):
                doc = "雪 [x]".encode()+newline*2+prefix+b"- "+marker+b" test"+newline
                result = [(at, value) for at, value, payload in records(replay(b"noise\0"+doc)) if not payload]
                assert result == [(doc.index(marker), state)], (doc, result)
                count += 1
    return count


def item_quotes(replay, oracle_path):
    count = 0
    for marker in (b"- ", b"+ ", b"1. ", b"23) ", b"- - "):
        pad = b" "*len(marker)
        for nl in (b"\n", b"\r\n", b"\r"):
            for depth in (1, 2, 4):
                prefix = b">"*depth+b" "
                for second in (b"", prefix):
                    doc = marker+prefix+b"one"+nl+pad+second+b"two"+nl+b"- next"
                    expected = [(depth, 0, b"one"+nl+b"two"+nl)]
                    actual = list(records(replay(doc)))
                    assert actual == expected, (doc, actual)
                    if oracle_path:
                        html = run([oracle_path, "-T", "-L"], input=doc, capture_output=True,
                                   check=True, timeout=5).stdout
                        assert html.count(b"<blockquote>") == depth, (doc, html)
                        assert b"one\ntwo" in html.replace(b"\r", b""), (doc, html)
                    count += 1
    for doc, expected in (
        (b"- > a\n  >> b\n  >\n  > c", [(1, 0, b"a\n"), (2, 1, b"b\n"), (1, 1, b"\nc")]),
        (b"- >\t\tcode", [(1, 0, b"\tcode")]),
        (b"1. >\t\tcode", [(1, 0, b"   \tcode")]),
        (b"> - >\ttext", [(1, 0, b"  text")]),
        (b"> 123. >\ttext", [(1, 0, b"   text")]),
        (b"- > # title\n  outside", [(1, 0, b"# title\n")]),
        (b"- > a\n\n  > b", [(1, 0, b"a\n"), (1, 0, b"b")]),
        (b"> - > first\n>   > second\n> - next", [(1, 0, b"first\nsecond\n")]),
        (b"- > ~~~\n  > > literal\n  > ~~~\n- end", [(1, 0, b"~~~\n> literal\n~~~\n")]),
        (b"- > a|b\n  > -|-\n  > c|d\nout", [(1, 0, b"a|b\n-|-\nc|d\n")]),
        (b"- > x\n"*9000, [(1, 0, b"x\n")]*9000),
        (b"- "+b">"*65533+b"x", [(65533, 0, b"x")]),
    ):
        actual = list(records(replay(doc)))
        assert actual == expected, (doc[:80], actual[:5])
        count += 1
    doc = b"- > [id]: /target\n\n[id]"
    assert list(records(replay(doc))) == [(1, 0, b"[id]: /target\n"), (len(doc)-4, len(doc), b"/target")]
    # Nearly the whole message is one line of alternating containers.
    # Replaying the next document at the same offsets must scan fresh bytes.
    doc = b"- > "*16380+b"[id]: /x\n\n[id]"
    assert list(records(replay(doc))) == [(1, 0, doc[4:-5]), (len(doc)-4, len(doc), b"/x")]
    count += 1
    for depth in (2, 3, 8, 64, 256):
        for marker in (b"- > ", b"1. > ", b"+ >> "):
            doc = marker*depth+b"[id]: /inner\n\n[id]"
            result = list(records(replay(doc)))
            assert result == [(marker.count(b">"), 0, doc[len(marker):-5]),
                              (len(doc)-4, len(doc), b"/inner")], (depth, marker, result)
            if oracle_path and depth <= 8:
                html = run([oracle_path], input=doc, capture_output=True, check=True).stdout
                assert html.count(b"<blockquote>") == depth*marker.count(b">")
                assert b'href="/inner"' in html
            count += 1
    for doc, target in (
        (b"- > - > [a]: /first\n  > - [a]: /second\n\n[a]", b"/first"),
        (b"- > - [a]: /first\n  > - > [a]: /second\n\n[a]", b"/first"),
        (b"- > - > ~~~\n  >   > [a]: /code\n  >   > ~~~\n\n[a]: /real\n\n[a]", b"/real"),
        (b"> - > - > [a]: /quote\r\n\r\n[a]", b"/quote"),
    ):
        result = list(records(replay(doc)))
        assert result[-1] == (len(doc)-3, len(doc), target), (doc, result)
        count += 1
    return count+1


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    rows = [s.encode() for s in documents()]
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"references.kn"
        src.write_text(program())
        for arch, runner in TARGETS:
            binary = src.with_suffix("."+arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", "-o", binary],
                check=True, timeout=30)

            def replay(data):
                return run([*runner, binary], input=data, check=True, capture_output=True, timeout=15).stdout

            print(arch, task_offsets(replay), "task source mappings")
            print(arch, item_quotes(replay, args.oracle), "quoted list documents")
            digest = sha256()
            total = 0
            for row in rows:
                out = replay(row)
                if args.oracle:
                    expected = oracle(args.oracle, [row])
                    assert out == expected, (row[:100], len(out), len(expected),
                                             list(records(out))[:5], list(records(expected))[:5])
                digest.update(out)
                total += len(list(records(out)))
            assert digest.hexdigest() == REFERENCE
            for doc in (b"- [id]: /foo\n  ---", b"- [id]: /foo\n  ===",
                        b"- [id]: /foo\n  title\n  ===", b"> - [id]: /foo\n>   ---"):
                sample = doc + b"\n\n[id]"
                result = replay(sample)
                assert [url for _, _, url in records(result)] == [b"/foo"], sample
                if args.oracle:
                    assert result == oracle(args.oracle, [sample]), sample
            for marker in (b"- ", b"1. ", b"- - "):
                pad = b" " * len(marker)
                doc = marker+b"[id]: /foo\n"+pad+b"a|b\n"+pad+b"-|-\n"+pad+b"[id]|d"
                pos = doc.rindex(b"[id]")
                assert list(records(replay(doc))) == [(pos, pos+4, b"/foo")]
            doc = b"- [id]: /foo\n  a|b\n  -|-\n  [id]|d\n[id]"
            assert [url for _, _, url in records(replay(doc))] == [b"/foo", b"/foo"]
            for doc in (b"- [id]: /foo\n  a|b\n  -|-\n  [id]|d\noutside\n- next",
                        b"- parent\n  - [id]: /foo\n    a|b\n    -|-\n    [id]|d\n  tail",
                        b"> - [id]: /foo\n>   a|b\n>   -|-\n>   [id]|d\n> outside"):
                assert [url for _, _, url in records(replay(doc))] == [b"/foo"]
            assert not replay(b"- before\n  a|b\n  -|-\n  [id](skip)|d")
            repeated_tables = b"- [id]: /foo\n  a|b\n  -|-\n  [id]|d\nout\n"*1600
            assert [url for _, _, url in records(replay(repeated_tables))] == [b"/foo"]*1600
            assert not replay(b"- <pre>\n  [id]: /hidden\n  </pre>\n\n[id]")
            doc = b"- > - <div>\n  >   [id]: /hidden\n\n[id]: /shown\n\n[id]"
            assert list(records(replay(doc)))[-1] == (len(doc)-4, len(doc), b"/shown")
            assert not replay(b"- # [id]: /foo\n\n[id]")
            assert len(list(records(replay(b"[x]\n\n[x]: a\0[x]")))) == 1
            large = b"[x] "*9000 + b"\n\n[x]: " + b"u"*29000
            assert len(list(records(replay(large)))) == 262144//29020
            assert not replay(b"[x]: a\n"*9362)
            # Shared image references do not spend the clickable-link budget.
            repeated = b"![x] "*6000 + b"[visit][x]\n\n[x]: /"+b"a"*8000
            assert list(records(replay(repeated))) == [(30000, 30010, b"/"+b"a"*8000)]
            print(arch, len(rows), "documents,", total, "links, scope and expansion limits")


if __name__ == "__main__":
    main()
