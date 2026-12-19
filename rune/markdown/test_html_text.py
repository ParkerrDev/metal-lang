"""Replay raw HTML masks and source spans, including dialect changes in one task."""
import argparse
from hashlib import sha256
from itertools import product
from pathlib import Path
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.harness import scanner
from rune.markdown.test_emphasis import DRIVER, HERE, expected_tags, source


def styles(binary, oracle):
    rows = list(expected_tags(oracle))
    rows.extend([(b"**<tag>**", None), (b"![<alt>](image)", None)])
    data = b"\0".join(raw for raw, _ in rows)
    out = run(binary, input=data, capture_output=True, check=True, timeout=10).stdout
    digest = sha256()
    for raw, reference in rows:
        n = len(raw)
        plain, literal, again, out = out[:n], out[n:2*n], out[2*n:3*n], out[3*n:]
        assert plain == again and len(plain) == n
        if raw == b"**<tag>**":
            assert literal == bytes([4, 4] + [17]*5 + [4, 4])
        elif raw == b"![<alt>](image)":
            assert literal == bytes([4, 4] + [16]*5 + [4]*(n-7))
        else:
            if reference is not None:
                assert plain == reference, raw
            assert literal == plain.replace(b"\x04", b"\x10"), raw
            digest.update(raw+b"\0"+plain)
    assert not out and digest.hexdigest() == "93a419d1060dcb4ec41192212c465654d504b863d7171bea17fc4a79b200f4d0"
    return len(rows)


COPY = """
  proc main() {
    var n = 0;
    var more = 1;
    while n < 65540 && more == 1 {
      let got = read(0,ar,n,65540-n);
      if got == 0 { more = 0; }
      n = n+got;
    }
    if n < 4 || n > 65539 { fail("invalid input"); }
    let columns = ar[0];
    md_hard_breaks = ar[1];
    let block = ar[2];
    if md_next(3,n) <= 3 || md_level > 6 || md_indent > 4 { fail("invalid block"); }
    check_table();
    var p = 3;
    var size = 0;
    while p < n {
      let next = md_html_span(p,n,columns);
      store32(spans,size,p-3);
      store32(spans,size+4,md_html_end-3);
      store32(spans,size+8,next-3);
      store32(spans,size+12,md_html_pad);
      size = size+16;
      p = next;
    }
    let stop = md_html_copy(3,n,n,columns,block);
    write(1,spans,0,size);
    write(1,ar,n,stop-n);
    write(1,ar,3,n-3);
    return 0;
  }
}
"""


def cases():
    for ending, indent, cols in product((b"\r", b"\n", b"\r\n"), (b"", b" ", b"   ", b"\t", b" \t "), range(5)):
        yield cols, b'<span'+ending+indent+'class="雪">'.encode()+ending+ending+b"</span>"
    yield 0, b"<pre>" + b"x"*65531
    yield 2, b"a\r\n\tb\rc\nd"
    yield 0, b"\n"*65536


def projection(data, columns, br):
    spans, text = bytearray(), bytearray()
    p = 0
    while p < len(data):
        start = p
        pad = 0
        if data[p] in (10, 13):
            p += 2 if data.startswith(b"\r\n", p) else 1
            end = p
            width = 0
            while p < len(data) and width < columns and data[p] in (9, 32):
                width += 4-width%4 if data[p] == 9 else 1
                p += 1
            pad = max(width-columns, 0)
            text.extend(br+b" "*pad)
        else:
            while p < len(data) and data[p] not in (10, 13):
                p += 1
            end = p
            text.extend(data[start:end])
        spans.extend(pack("<4I", start, end, p, pad))
    return spans+text+data


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    oracle = parser.parse_args().oracle
    step = "      md_emphasis(p,end,0);\n      write(1,md_style,0,end-p);"
    assert DRIVER.count(step) == 1
    driver = DRIVER.replace(step, "\n".join(f"      md_html_as_text = {on};\n"+step for on in (0, 1, 0)))
    storage = "task { buf ar[262144]; buf spans[1048576];\n" + (HERE/"html_text_storage.kn").read_text()
    copy = scanner(storage, (HERE/"html_text.kn").read_text()+COPY)
    tests = [(bytes((cols, hard, block))+raw, projection(raw, cols, b"\n" if hard or block else b" "))
             for cols, raw in cases() for hard, block in product(range(2), repeat=2)]
    with TemporaryDirectory() as work:
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                for name, program in (("style", source(driver)), ("copy", copy)):
                    src = Path(work)/(name+".kn")
                    src.write_text(program)
                    binary = src.with_suffix("."+arch)
                    run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags, "-o", binary],
                        check=True, timeout=30)
                    cmd = [*runner, binary]
                    if name == "style":
                        count = styles(cmd, oracle)
                    else:
                        for data, expected in tests:
                            out = run(cmd, input=data, capture_output=True, check=True, timeout=8)
                            assert out.stdout == expected, (arch, data[:60])
                print(arch, "optimized" if flags else "direct", count, "dialect switches,", len(tests), "span and copy cases")


if __name__ == "__main__":
    main()
