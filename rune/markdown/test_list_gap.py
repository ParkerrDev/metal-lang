"""Replay Rune's neutral list_item_gap for 52 by 52 adjacent item shapes."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
# Rune 6310d142, first and second item gaps in row-major order.
REFERENCE = "1c32f9533dbf275715d5f67eef31a23ffe8e67fec30c58486d77b606e4c2b594"
DRIVER = """
task {
  # Paragraph, six headings, code, rule, table, image, diff and Mermaid.
  # Each leaf occurs alone, quoted, after prose and in a quoted list.
  proc item_top(id_) {
    let leaf = id_ % 13;
    let shape = id_ / 13;
    if shape==2 { return 0; }
    var edge = 12;
    if leaf==0 { edge=0; }
    if leaf>=1 && leaf<=6 { edge=md_top(leaf); }
    if leaf==8 { edge=32; }
    if leaf==10 { edge=24; }
    if shape!=0 && edge<16 { return 16; }
    return edge;
  }

  proc item_end(id_) {
    let leaf = id_ % 13;
    let shape = id_ / 13;
    var edge = 24;
    if leaf==0 { edge=md_item_bottom(1,1,12); }
    if leaf==0 && shape==2 { edge=md_item_bottom(1,0,12); }
    if leaf>=1 && leaf<=6 { edge=md_bottom(leaf); }
    if leaf==8 { edge=32; }
    if leaf==9 { edge=16; }
    if shape==3 { edge=md_container_bottom(0,edge); }
    if shape==1 || shape==3 { edge=md_container_bottom(1,edge); }
    return edge;
  }

  proc main() {
    if md_line(1)!=24 { return 1; }
    var a=0;
    while a<52 {
      var b=0;
      while b<52 {
        number(1,md_item_gap(1,0,item_top(a)));
        byte(1,10);
        number(1,md_item_gap(0,item_end(a),item_top(b)));
        byte(1,10);
        b=b+1;
      }
      a=a+1;
    }
    return 0;
  }
}
"""


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    reference = check_output([args.oracle.resolve()], timeout=10) if args.oracle else None
    with TemporaryDirectory() as temp:
        source = Path(temp) / "spacing.kn"
        source.write_text((HERE / "heading.kn").read_text()
                          + (HERE / "list_gap.kn").read_text() + DRIVER)
        binary = source.with_suffix(".bin")
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                run([ROOT / "kern-cross", "build", source, "--target", arch,
                     "--io", *flags, "-o", binary], check=True, timeout=30)
                result = check_output([*runner, binary], timeout=10)
                if reference is not None and result != reference:
                    raise AssertionError(f"{arch} {flags} differs from Rune")
                if sha256(result).hexdigest() != REFERENCE:
                    raise AssertionError(f"{arch} {flags} differs from pinned gaps")
                print(arch, flags, len(result.splitlines()), "list gaps matched")


if __name__ == "__main__":
    main()
