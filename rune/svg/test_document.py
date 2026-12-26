"""Compare complete provider packets with independent binary records."""
from pathlib import Path
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
PARTS = ("storage", "draw_storage", "document_storage", "number", "path", "angles", "arc",
         "draw", "xml", "attributes", "document")
DRIVER = """
  proc main() {
    var n = 0;
    var more = 1;
    while n < len(svg_data) && more == 1 {
      let got = read(0, svg_data, n, len(svg_data) - n);
      if got == 0 { more = 0; }
      n = n + got;
    }
    svg_document(n);
    write(1, svg_ops, 0, svg_used);
    return 0;
  }
}
"""
PATH = """<path d="M1 2H3" fill="#0aF" fill-rule='evenodd'/>"""
ROOT_TAG = "<svg viewBox='-1, +2.5 4e1 ,4096'>"
SOLID = ROOT_TAG + PATH + "</svg>"
GRADIENT = """<linearGradient id="grad" x1="1" y1="2" x2="3" y2="4" gradientUnits="userSpaceOnUse">
<stop offset="0" stop-color="#111"/>
<stop offset=".25" stop-color="#ff8000"/>
<stop offset="1" stop-color="#ABCDEF"/></linearGradient>"""
PAINT = ROOT_TAG + PATH.replace("#0aF", "url(#grad)") + "<defs>" + GRADIENT + "</defs></svg>"
MASK = """<mask id="m" maskUnits="userSpaceOnUse" x="-1" y="1" width="16" height="16">
<path fill="#fff" d="M1 2H3"/></mask>"""
FILTER = """<filter id="f" filterUnits="userSpaceOnUse" color-interpolation-filters="sRGB"
x="-3" y="2" width="10" height="11"><feFlood flood-opacity="0" result="empty"/>
<feBlend in="SourceGraphic" in2="empty" result="shape"/>
<feGaussianBlur result="out" stdDeviation="1.117"/></filter>"""
BLUR = (ROOT_TAG + "<title>Icon</title>" + MASK + "<g mask='url(#m)'><g filter='url(#f)'>"
        + PATH + "</g></g><defs>" + FILTER + "</defs></svg>")
VIEW = pack("<4d", -1, 2.5, 40, 4096)
OPS = pack("<I6fI6f", 77, 0, 0, 0, 0, 1, 2, 76, 0, 0, 0, 0, 3, 2)
LAYER = pack("<4I", 0, 1, 0x00AAFF, len(OPS)) + OPS


def good():
    yield SOLID, VIEW + LAYER
    yield PAINT, (VIEW + pack("<4I4d", 1, 1, 3, len(OPS), 1, 2, 3, 4)
                  + pack("<dIdIdI", 0, 0x111111, .25, 0xFF8000, 1, 0xABCDEF) + OPS)
    yield BLUR, (VIEW + pack("<4I4d", 2, 0, 0xFFFFFF, len(OPS), -1, 1, 16, 16) + OPS
                 + pack("<4I5d", 3, 1, 0x00AAFF, len(OPS), -3, 2, 10, 11, 1.117) + OPS)
    yield ROOT_TAG + PATH * 511 + "</svg>", VIEW + LAYER * 511
    yield SOLID.ljust(65536), VIEW + LAYER


def bad():
    yield from ("", "</svg>", "<svg", "<svg><", SOLID + SOLID, SOLID[:-1], "<!DOCTYPE svg>" + SOLID,
                ROOT_TAG + PATH * 512 + "</svg>", ROOT_TAG + "<g>" * 64 + "</g>" * 64 + "</svg>",
                ROOT_TAG + PATH + "<defs><unsupported/></defs></svg>", ROOT_TAG + "</svg>")
    for view in ("0 0 0 1", "1 2 3 -1", "0 0 1 4097", "1 2 3 4 5", "1 2 3 4,",
                 "1,,2 3 4", "1+2 3 4", "1 2 NaN 4", "1 2 3 4e", "1e99999 2 3 4"):
        yield f"<svg viewBox='{view}'>" + PATH + "</svg>"
    for old, new in (("#0aF", "#1234"), ("#0aF", "#FG0"), ("#0aF", "&bad;"), ("#0aF", "url(#missing)"),
                     ("evenodd", "other"), ("M1 2H3", "M1 2H"), ("M1 2H3", ""), ("</svg>", "</g>"),
                     ("<path ", "<path fill='#000' "), ("<path ", "<path opacity='1' "),
                     (" fill=", "fill="), ("<path", "<" + "p" * 64)):
        yield SOLID.replace(old, new)
    for old, new in ((".25", "-.5"), (".25", "1.1"), ('offset="1"', 'offset="0"'),
                     ("userSpaceOnUse", "objectBoundingBox"), (GRADIENT, GRADIENT * 2)):
        yield PAINT.replace(old, new)
    for old, new in (("url(#m)", "url(#f)"), ("#fff", "#eee"), ("1.117", "0"), ("sRGB", "linearRGB"),
                     ('in2="empty"', 'in2="other"'), ("feBlend", "feOffset"), ('opacity="0"', 'opacity="1"')):
        yield BLUR.replace(old, new)


def main():
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "document.kn"
        src.write_text("task { buf svg_data[65536]; buf svg_ops[1048576];\n"
                       + "".join((HERE / f"{part}.kn").read_text() for part in PARTS) + DRIVER)
        for arch, runner in TARGETS:
            exe = src.with_suffix("." + arch)
            run([ROOT / "kern-cross", "build", src, "--target", arch, "--io", "-o", exe],
                check=True, timeout=30)
            cases = list(good())
            refused = list(bad())
            for text, expected in cases + [(text, None) for text in refused]:
                p = run([*runner, exe], input=text.encode(), capture_output=True, timeout=5)
                assert p.returncode == (2 if expected is None else 0), (text[:120], p.stderr)
                assert p.stdout == (expected or b""), text[:120]
            print(arch, len(cases), "document packets and", len(refused), "refusals")


if __name__ == "__main__":
    main()
