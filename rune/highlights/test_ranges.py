"""Check alias lookup, case folding and UTF-8 ranges against native Rune."""
import argparse
from hashlib import sha256
from pathlib import Path
import re
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from .table import HERE, MODULE
from .test_highlights import samples

REFERENCE = "df58cc2593d37bdeb816921a74c8a51af4b3b752aa4d905479bcf53909236fa5"
DRIVER = """
  proc main() {
    var p=0;
    while p<len(hl_table) {
      let got=read(0,hl_table,p,len(hl_table)-p);
      if got<=0 { fail("missing table"); }
      p=p+got;
    }
    if hl_checked()==0 { fail("wrong table"); }
    while 1==1 {
      if read(0,ar,0,1)==0 { return 0; }
      md_language_n=ar[0];
      if read(0,md_language,0,md_language_n)!=md_language_n { fail("short tag"); }
      if read(0,ar,0,4)!=4 { fail("short header"); }
      let n=load32(ar,0);
      var at=0;
      while at<n {
        let got=read(0,ar,at,n-at);
        if got==0 { fail("short source"); }
        at=at+got;
      }
      copybytes(rf,0,hl_zero,0,n);
      let lang=hl_language();
      if lang>0 {
        if hl_run(lang,0,n)==0 { fail("highlight"); }
        if hl_ranges(0,n)>32768 { fail("range limit"); }
      }
      write(1,rf,0,n);
    }
    return 0;
  }
}
"""


def cases():
    source = (MODULE.parents[1]/"src/langs.rs").read_text()
    names = re.findall(r'\("([^"]+)", \d+\)', source)
    assert len(names) == 211
    texts = list(samples())
    for i, name in enumerate(names):
        for text in (texts[1], texts[3], texts[6], texts[9], texts[-1], texts[i % len(texts)]):
            yield name.upper().encode(), text.encode()
    for name in (b"rust", b"python", b"javascript", b"cpp"):
        for text in ("a"*65536, "let x = '雪';\n"*3500, "/*😀*/"*7000):
            yield name, text.encode()


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    rows = list(cases())
    payload = b"".join(bytes([len(tag)])+tag+pack("<I", len(body))+body for tag, body in rows)
    table = (HERE/"lexer.bin").read_bytes()
    expected = None
    if args.oracle:
        native = run([args.oracle], input=payload, capture_output=True, check=True, timeout=30)
        assert not native.stderr
        expected = native.stdout.translate(table[73600:73673]+bytes(183))
        print("native", len(expected), sha256(expected).hexdigest(), flush=True)
    with TemporaryDirectory() as temp:
        path = Path(temp)/"ranges.kn"
        path.write_text("task { buf ar[65536]; buf rf[65536]; buf md_language[64]; var md_language_n;\n"
                        + "".join((HERE/x).read_text() for x in ("storage.kn", "lexer.kn", "ranges.kn"))
                        + DRIVER)
        for arch, runner in TARGETS:
            binary = path.with_suffix(".bin")
            run([ROOT/"kern-cross", "build", path, "--io", "--opt", "--target", arch,
                 "-o", binary], check=True, timeout=30)
            result = run([*runner, binary], input=table+payload, capture_output=True, timeout=120)
            at = 0
            for name, data in rows:
                end = at+len(data)
                assert end <= len(result.stdout), (name, len(data), at, result.stderr)
                if expected is not None:
                    assert result.stdout[at:end] == expected[at:end], (name, data[:60], at)
                at = end
            assert at == len(result.stdout) and result.returncode == 0 and not result.stderr
            print(arch, len(rows), "fences", at, "bytes", flush=True)
            assert sha256(result.stdout).hexdigest() == REFERENCE


if __name__ == "__main__":
    main()
