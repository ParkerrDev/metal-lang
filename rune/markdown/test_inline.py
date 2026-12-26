"""Replay variable backtick runs, normalized literals and reused scratch."""
import argparse
import html
from itertools import product
from pathlib import Path
import re
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
DRIVER = """
  proc spans(s, e) {
    md_ticks(s, e);
    var p = s;
    while p < e {
      if md_escape(p, e) == 1 {
        p = p + 2;
      } else {
        if ar[p] == 96 {
          let width = md_run(p, e, 96);
          let q = md_closer(s, p, e);
          if q == e {
            p = p + width;
          } else {
            let stop = md_literal(p + width, q, 65536);
            write(1, ar, 65536, stop - 65536);
            ar[stop] = 0;
            write(1, ar, stop, 1);
            p = q + width;
          }
        } else { p = p + 1; }
      }
    }
    return 0;
  }

  proc breaks(s,e) {
    var p = s;
    while p < e && ar[p] != 13 && ar[p] != 10 { p = p+1; }
    if p == e { fail("missing test break"); }
    let first = md_break_start(s,p);
    var i = s;
    while i < first {
      i = i + md_escape(i,first);
      write(1,ar,i,1);
      i = i+1;
    }
    ar[65536] = md_line_byte(first,p);
    write(1,ar,65536,1);
    let q = md_break_next(p,e);
    write(1,ar,q,e-q);
    ar[65536] = 0;
    write(1,ar,65536,1);
    return 0;
  }

  proc edges(n) {
    var i = 0;
    while i < n {
      let a = load32(ar,i);
      let b = load32(ar,i+4);
      ar[i/8] = md_before_code(a,b)+2*md_after_code(a,b);
      i = i+8;
    }
    write(1,ar,0,n/8);
    return 0;
  }

  proc main() {
    var n = 0;
    var more = 1;
    while n < 65537 && more == 1 {
      let got = read(0, ar, n, 65537 - n);
      if got == 0 { more = 0; }
      n = n + got;
    }
    if argc() == 4 {
      var mode_ = 0;
      while mode_ < 16 {
        ar[mode_] = md_wrap_mode(mode_%2,mode_/2%2,mode_/4%2,mode_/8);
        mode_ = mode_+1;
      }
      write(1,ar,0,16);
      return 0;
    }
    if argc() == 3 { return edges(n); }
    var p = 0;
    while p < n {
      let e = findbyte(ar, p, n - p, 0);
      if argc() == 2 { breaks(p,e); }
      else {
        spans(p, e);
        ar[65536] = 10;
        write(1, ar, 65536, 1);
      }
      p = e + 1;
    }
    return 0;
  }
}
"""


def cases():
    for n in range(1, 17):
        ticks = b"`" * n
        yield b"\\`" + ticks + b"x" + ticks, b"x\0"
        yield b"\\`" + ticks + b"x" + ticks + b"`", b""
        yield ticks + b"x\\" + ticks, b"x\\\0"
        yield b"\\\\" + ticks + b"x" + ticks, b"x\0"
    yield br"\`escaped\` `real`", b"real\0"
    yield br"\```unmatched", b""
    for n in range(1, 17):
        ticks = b"`" * n
        for raw, value in [(b"  x  ", b" x "), (b"  ", b"  "), (b"a\r\nb", b"a  b"),
                           (b"\nfoo\n", b"foo"), (b"x\ty", b"x\ty")]:
            yield ticks + raw + ticks, value + b"\0"
        yield ticks + b"x" + ticks + b"`", b""
        inner = b"x" + ticks + b"`y"
        yield ticks + inner + ticks, inner + b"\0"
    yield b"``open `closed`", b"closed\0"
    yield b"`a` ``b`` `c`", b"a\0b\0c\0"


def escaped_runs():
    for a, b, c, d in product(range(5), range(1, 9), range(5), range(1, 9)):
        yield b"p " + b"\\"*a + b"`"*b + b"x" + b"\\"*c + b"`"*d + b" q"
    for a, b, c in product(range(1, 10), repeat=3):
        yield b"p \\" + b"`"*a + b"a\\" + b"`"*b + b"b" + b"`"*c + b" q"


def oracle_cases(binary):
    inputs = list(escaped_runs())
    output = run([binary], input=b"\n\n".join(inputs), capture_output=True, check=True, timeout=10)
    for data, row in zip(inputs, output.stdout.decode().splitlines(), strict=True):
        assert row.startswith("<p>") and row.endswith("</p>"), row
        yield data, b"".join(html.unescape(code).encode() + b"\0"
                             for code in re.findall(r"<code>(.*?)</code>", row))


def line_cases(binary):
    endings = (b"\n", b"\r\n", b"\r")
    blanks = (b"", b" ", b"  ", b"\t", b" \t", b"\t ", b"\t\t", b"\v", b"\f", b"\v\f", b" "*40)
    cases = []
    for eol, tail, indent, k in product(endings, blanks, (b"", b" ", b"   ", b"\t", b"  \t "), range(7)):
        source = b"p" + b"\\"*k + tail + eol + indent + b"q"
        hard = len(tail) >= 2 or (not tail and k % 2)
        value = b"p" + b"\\"*((k+bool(tail))//2) + (b"\n" if hard else b" ") + b"q"
        cases.append((source, value))
    if binary:
        html_ = run([binary], input=b"\n\n".join(x for x, _ in cases), capture_output=True,
                    timeout=10, check=True).stdout
        rows = re.findall(rb"<p>(.*?)</p>", html_, re.S)
        for (data, expected), row in zip(cases, rows, strict=True):
            assert row.replace(b"<br />\n", b"\0").replace(b"\n", b" ").replace(b"\0", b"\n") == expected, (data, row)
    return cases


def edge_cases():
    # Sample both sides of every CJK range, all nonstarters and punctuation.
    ranges = [(0x1100,0x11ff), (0x3005,0x3007), (0x3040,0x309f), (0x30a0,0x30ff),
              (0x3100,0x312f), (0x3130,0x318f), (0x31a0,0x31bf), (0x3400,0x4dbf),
              (0x4e00,0x9fff), (0xac00,0xd7af), (0xf900,0xfaff), (0xff66,0xff9f), (0x20000,0x323af)]
    nonstart = "々ゝゞヽヾー・･ぁぃぅぇぉっゃゅょゎゕゖァィゥェォッャュョヮヵヶｧｨｩｪｫｯｬｭｮｰ"
    opening = "（［｛「『【《〈〔〖〘〚〝｢"
    prefix = "([{<\"'“‘¡¿" + opening
    after = "、。，．：；！？）］｝」』】》〉〕〗〙〛〞〟・･｡｣､〜～／｜\u2014…"
    chars = set(nonstart + prefix + after + " \t\n\r\u0085\xa0\u1680\u2009\u202f\u3000-\u2013字a0@9AZzé")
    for lo, hi in ranges:
        chars.update(map(chr, (lo-1, lo, hi, hi+1)))
    cjk = {c for c in chars if any(lo <= ord(c) <= hi for lo, hi in ranges)}
    for a, b in product(sorted(chars), repeat=2):
        begin = (b in cjk and b not in nonstart) or b in opening
        end = a in cjk or a in after
        left = not a.isspace() and a not in "-\u2013" and (end or (a not in prefix and begin))
        right = begin or b == "\u2014" or (b.isascii() and b.isalnum() and end)
        yield pack("<II", ord(a), ord(b)), int(left) + 2 * int(right)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", help="path to the pulldown-cmark 0.13.6 command")
    oracle = parser.parse_args().oracle
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "inline.kn"
        rules = (HERE / "inline_layout.kn").read_text()
        for spec, signature in (("punctuation", "(c) = md_punctuation(c)"),
                                ("break", "(blanks,escaped) = md_break_byte(blanks,escaped)"),
                                ("wrap_mode", "(a,s,c,w) = md_wrap_mode(a,s,c,w)"),
                                ("cjk", "(c) = md_cjk(c)")):
            src.write_text(rules + "fn main" + signature + "\n")
            run([ROOT / "kern", "check", src, "--spec", HERE / f"{spec}.spec.kn"], check=True)
        src.write_text(rules + "task { buf ar[131073];\n"
                       + (HERE / "inline_storage.kn").read_text()
                       + (HERE / "run.kn").read_text() + (HERE / "inline.kn").read_text() + DRIVER)
        lines = line_cases(oracle)
        edges = list(edge_cases())
        checks = list(cases())
        if oracle:
            checks.extend(oracle_cases(oracle))
        batches = [checks[i:i+500] for i in range(0, len(checks), 500)]
        batches.extend([[(b"`"*65536, b"")], [(b"`"+b"a"*65534+b"`", b"a"*65534+b"\0")]])
        for arch, runner in TARGETS:
            binary = src.with_suffix("." + arch)
            run([ROOT / "kern-cross", "build", src, "--target", arch, "--io",
                 "-o", binary], check=True, timeout=30)
            modes = run([*runner, binary, "code", "wrap", "modes"], input=b"",
                        capture_output=True, timeout=5, check=True)
            assert modes.stdout == bytes((2, 3, 2, 3, 2, 3, 4, 4, 2, 3, 2, 3, 3, 3, 3, 3))
            print(arch, "16 Markdown wrap modes")
            result = run([*runner, binary, "lines"], input=b"\0".join(k for k, _ in lines),
                         capture_output=True, timeout=5, check=True)
            assert result.stdout == b"".join(v+b"\0" for _, v in lines)
            for i in range(0,len(edges),8192):
                group = edges[i:i+8192]
                result = run([*runner, binary, "code", "edges"], input=b"".join(k for k, _ in group),
                             capture_output=True, timeout=5, check=True)
                assert result.stdout == bytes(v for _, v in group)
            print(arch, len(lines), "line endings and", len(edges), "code edge pairs")
            for batch in batches:
                data = b"\0".join(source for source, _ in batch)
                result = run([*runner, binary], input=data, capture_output=True, check=True, timeout=5)
                assert not result.stderr, arch
                for (source, expected), actual in zip(batch, result.stdout.split(b"\n")[:-1], strict=True):
                    assert actual == expected, (arch, source[:100], actual[:100], expected[:100])
                assert result.stdout.endswith(b"\n")
            too_big = run([*runner, binary], input=b"a"*65537, capture_output=True, timeout=5)
            assert too_big.returncode == 2 and not too_big.stdout
            assert b"invalid Markdown inline range" in too_big.stderr
            print(arch, len(checks)+2, "inline code cases and one size rejection")


if __name__ == "__main__":
    main()
