"""Exercise both suffix modes and the Markdown exclusions on each CPU."""
from hashlib import sha256
from pathlib import Path
from random import Random
from struct import unpack_from
from subprocess import run
from tempfile import TemporaryDirectory
import sys

from rune.harness import ROOT, TARGETS
from rune.markdown.test_emphasis import HERE, source

# Rune 6310d14246e7, parser/math.rs scan on runs with no opaque elements.
REFERENCE = "3461eb5bcde6bb9eda896dc54e845a301e734f8abb3a5559123f7efece31cae2"
DRIVER = """
  proc emit(s,e,suffix) {
    md_math(s,e,0,suffix);
    var p = s;
    while md_math_active == 1 && p < e {
      let stop = md_brackets[p-s];
      if stop > p {
        store32(pair,0,p-s);
        store32(pair,4,stop-s);
        write(1,pair,0,8);
      }
      p = p+1;
    }
    store32(pair,4,0);
    write(1,pair,0,8);
    return 0;
  }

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
      emit(p,end,0);
      emit(p,end,1);
      p = end+1;
    }
    return 0;
  }
}
"""


def generated():
    rng = Random(6310)
    tokens = ["a", "b", "3", " ", "\n", "\t", "$", "$", "$$", "\\", r"\(",
              r"\)", r"\$", "雪", "(", ")", "+", "!"]
    for _ in range(12000):
        yield ("P "+"".join(rng.choices(tokens, k=rng.randrange(1, 60)))).encode()


def main():
    rows = list(generated())
    cases = [
        ("*$a$*", "$a$"), ("$a*b*c$", "$a*b*c$"), ("*a $b* c$", ""),
        ("$a *b$ c*", ""), ("$[x](u)$", "$[x](u)$"), ("[$x$](u)", "$x$"),
        ("$![a](b)$", "$![a](b)$"), ("$a <b> x$", ""), ("$a 'code' b$", "$a 'code' b$"),
        ("$a \x60x\x60 b$", ""), ("$<https://example.org>$", ""), (r"\(x\)", ""),
        (r"p \(x\)", r"\(x\)"), ("$5 and $10", ""), ("$x$3", ""),
        ("$"*65536, ""), (r"x "+r"\("*32767, ""), ("a"*65532+" $x$", "$x$"),
    ]
    data = b"".join(x+b"\0" for x in rows)
    oracle = None
    if len(sys.argv) == 2:
        oracle = run([sys.argv[1]], input=data, capture_output=True, check=True, timeout=10).stdout
        print("Rune", sha256(oracle).hexdigest(), flush=True)
        oracle = oracle.splitlines()
        assert len(oracle) == len(rows)*2
    data += b"".join(x.encode()+b"\0" for x, _ in cases)
    assert len(data) < 2097152
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"math.kn"
        src.write_text((HERE/"math_layout.kn").read_text() +
                       "fn main(solid,next,suffix) = md_math_close(solid,next,suffix)\n")
        run([ROOT/"kern", "check", src, "--strict", "--spec", HERE/"math_close.spec.kn"], check=True)
        driver = (HERE/"display.kn").read_text() + (HERE/"math.kn").read_text() + DRIVER
        inline = source(driver).replace("task {", "task { buf pair[8];", 1)
        src.write_text((HERE/"math_layout.kn").read_text() + inline)
        for arch, runner in TARGETS:
            binary = src.with_suffix("."+arch)
            run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", "-o", binary],
                check=True, timeout=40)
            raw = run([*runner, binary], input=data, capture_output=True, check=True, timeout=30).stdout
            pos = 0
            digest = sha256()
            for i, row in enumerate(rows+[x.encode() for x, _ in cases]):
                for mode in range(2):
                    spans = []
                    while pos < len(raw):
                        a, b = unpack_from("<II", raw, pos)
                        pos += 8
                        if not b:
                            break
                        assert a < b <= len(row)
                        spans.append((a, b))
                    else:
                        raise AssertionError("missing end of row")
                    if i < len(rows):
                        line = "".join(f"{a}:{b}," for a, b in spans).encode()
                        if oracle is not None:
                            assert line == oracle[2*i+mode], (row, mode, line, oracle[2*i+mode])
                        digest.update(line+b"\n")
                    else:
                        expected = cases[i-len(rows)][1].encode()
                        assert [row[a:b] for a, b in spans] == ([expected] if expected else []), (row[:80], spans[:4])
            assert pos == len(raw) and digest.hexdigest() == REFERENCE, digest.hexdigest()
            print(arch, len(rows)+len(cases), "equation inputs in both suffix modes")


if __name__ == "__main__":
    main()
