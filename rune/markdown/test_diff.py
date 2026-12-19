"""Check the renderer's line count and classification against Rune's diff rules."""
from itertools import product
from pathlib import Path
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
HEADER = """task {
  buf ar[65536];
  buf md_tag_name[7];
  buf result[65540];
"""
DRIVER = """
  proc main() {
    var n=0;
    var more=1;
    while n<len(ar) && more==1 {
      let got=read(0,ar,n,len(ar)-n);
      if got==0 { more=0; }
      n=n+got;
    }
    let count=md_diff_rows(0,n);
    store32(result,0,count);
    var p=0;
    var i=0;
    while i<count {
      let lf=findbyte(ar,p,n-p,10);
      var e=lf;
      if e>p && ar[e-1]==13 { e=e-1; }
      result[4+i]=md_diff_line(p,e);
      p=lf+1;
      i=i+1;
    }
    write(1,result,0,4+count);
    return 0;
  }
}
"""


def program():
    return HEADER + (HERE/"diff.kn").read_text() + DRIVER


def classify(line):
    # Rune 6310d14246e7 markdown/render/code.rs, Renderer::diff.
    if line.startswith((b"@@", b"diff ", b"index ", b"--- ", b"+++ ")):
        return 1
    if line.startswith(b"+"):
        return 2
    if line.startswith(b"-"):
        return 3
    return 0


def expected(data):
    lines = data.removesuffix(b"\n").split(b"\n")
    return pack("<I", len(lines)) + bytes(classify(line.removesuffix(b"\r")) for line in lines)


def cases():
    yield b""
    yield b"\n"
    yield b"\n"*65536
    yield b"+"*65536
    yield b"\r\n--- a\r\n+++ b\r\n@@\n-last\n+end"
    prefixes = ["", "@@", "diff ", "index ", "--- ", "+++ ", "Diff ", " +", "💡", "-雪"]
    lines = [prefix[:i]+chr(c) for prefix in prefixes for i in range(len(prefix)+1)
             for c in range(128) if c != 10]
    for ending, tail in product(("\n", "\r\n"), ("", "x")):
        yield (ending.join(lines)+ending+tail).encode()


def main():
    with TemporaryDirectory() as temp:
        source = Path(temp)/"diff.kn"
        source.write_text(program())
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = source.with_suffix("."+arch)
                run([ROOT/"kern-cross", "build", source, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                total = 0
                for data in cases():
                    assert len(data) <= 65536
                    out = run([*runner, binary], input=data, capture_output=True, check=True, timeout=10)
                    assert not out.stderr and out.stdout == expected(data), (arch, flags, len(data))
                    total += len(out.stdout)-4
                print(arch, "optimized" if flags else "direct", total, "diff rows")


if __name__ == "__main__":
    main()
