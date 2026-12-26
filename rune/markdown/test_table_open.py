"""Compare streamed table body counts with Rune's LF rule and parser."""
from argparse import ArgumentParser
from itertools import product
from pathlib import Path
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.test_emphasis import HERE, source

DRIVER = """
  proc emit_rows(stop) {
    number(1,md_rows-1-md_table_open(stop));
    byte(1,32);
    number(1,md_rows-1);
    byte(1,10);
    return 0;
  }

  proc item_table(i) {
    if md_items[i].block==9 {
      md_item_table(i);
      emit_rows(md_items[i].stop);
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
      md_refs_begin(262144);
      md_begin(p,e,n);
      while md_ref_step(0)==1 {
        check_table();
        if md_kind==1 { md_emphasis(md_start,md_stop,0); }
        if md_level>6 || md_indent>4 || md_keep>md_depth { fail("invalid block"); }
        if md_kind==7 { emit_rows(md_stop); }
        if md_kind==5 {
          var i=0;
          while i<md_count {
            item_table(i);
            if md_items[i].block==10 {
              md_walk_begin(i);
              var event=md_walk_next(0);
              while event!=0 {
                if event==1 && md_kind==7 { emit_rows(md_stop); }
                if event==4 { item_table(md_walk_index[md_walk_level]-1); }
                event=md_walk_next(0);
              }
              md_walk_done();
            }
            i=i+1;
          }
        }
      }
      p=e+1;
    }
    return 0;
  }
}
"""


def cases():
    prefixes = (("", ""), ("> ", "> "), ("- ", "  "), ("- > ", "  > "),
                ("> - ", ">   "), ("1. ", "   "), ("> > ", "> > "),
                ("- > - > ", "  >   > "), ("> - > ", ">   > "))
    tails = ("", "\n", "\r", "\r\n", "\n\nnext", "\r\rnext\n",
             "\r\r  more\n", "\r\r> next\n", "\r\r- next\n")
    for (first, rest), sep, tail, n in product(prefixes, ("\n", "\r\n", "\r"), tails, (0, 1, 3)):
        head = first + "|a|b|" + sep + rest + "|-|-|" + sep
        data = head + (rest + "|i|x|" + sep)*n + rest + "|wide|z|" + tail
        yield data.encode(), f"{n + int(chr(10) in tail)} {n+1}\n".encode()


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    documents = list(cases())
    if args.oracle:
        for data, expected in documents:
            actual = check_output([args.oracle.resolve()], input=data, timeout=5)
            assert actual == expected, (data, actual, expected)
    payload = b"\0".join(data for data, _ in documents)
    expected = b"".join(result for _, result in documents)
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "open.kn"
        driver = (HERE / "table_open.kn").read_text() + DRIVER
        src.write_text(source(driver, document=True))
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("." + arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                actual = check_output([*runner, binary], input=payload, timeout=10)
                assert actual == expected, (arch, flags, len(actual), len(expected))
                print(arch, flags, len(documents), "streamed table counts matched")


if __name__ == "__main__":
    main()
