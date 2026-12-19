"""Replay Rune's Inter runs with proportional and tabular figures."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from subprocess import check_output, run
from tempfile import TemporaryDirectory
import os

from rune.font.fixture import HERE, ROOT, bank, inter, request, responses
from rune.harness import TARGETS

REFERENCE = "a64cc47319ba52e8f835ca12735f3428a2de65522cf555baadd9585a9e632521"


def samples():
    yield from (str(i) for i in range(100))
    yield from (str(i)*8 for i in range(10))
    for i in range(10):
        for template in ("({0})", "[{0}]", "+{0}.75%", "-{0},123.45", "0.99",
                         "{0}:59:01", "ID{0}x", "A{0}V", "{0}/{0}", "v{0}.0.1"):
            yield template.format(i)
    yield from ("1234567890", "9876543210", "Total", "AVATAR", "fee", "test!")


def source():
    # Alternate modes on the same loaded bank with identical requests.
    driver = (HERE/"driver.kn").read_text().replace(
        "    var rows = 0;", """    font_face = 0;
    while font_face<faces {
      font_plan(6,1);
      font_face = font_face+1;
    }
    var rows = 0;""").replace(
        "      font_measure(faces);", "      font_tabular = rows%2;\n      font_measure(faces);")
    return (HERE/"font.kn").read_text().replace('include "driver.kn"', driver)


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    fonts = inter(Path(os.environ.get("RUNE_ROOT", ROOT/".research/rune")))
    texts = list(samples())
    cases = [(text, weight, mode) for text in texts for weight in (400, 500, 670)
             for mode in range(2)]
    payload = bank(fonts)+b"".join(request(t, weight=w, count=3) for t, w, _ in cases)
    expected = None
    if args.oracle:
        raw = check_output([args.oracle.resolve()], input="\n".join(texts).encode(), timeout=30)
        expected = [list(map(int, row.split()[3:-1])) for row in raw.splitlines()[1::2]]
        assert len(expected) == len(cases)
        print("Rune", sha256(repr(expected).encode()).hexdigest())
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"figures.kn"
        src.write_text(source())
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("."+arch)
                run([ROOT/"kern-cross", "build", src, "--include", HERE, "--target", arch,
                     "--io", *flags, "-o", binary], check=True, timeout=45)
                actual = []
                for case, (metrics, clusters) in zip(cases, responses([*runner, binary], payload), strict=True):
                    row = [metrics[-1]]
                    for _, end, glyph, width, *_ in clusters:
                        row.extend((end, glyph, width))
                    if expected is not None:
                        assert row == expected[len(actual)], (case, row, expected[len(actual)])
                    actual.append(row)
                assert sha256(repr(actual).encode()).hexdigest() == REFERENCE
                print(arch, flags, len(actual), "figure runs matched")


if __name__ == "__main__":
    main()
