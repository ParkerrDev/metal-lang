"""Match Rune's automatic Markdown table column widths bit for bit."""
from argparse import ArgumentParser
from hashlib import sha256
from json import dumps
from pathlib import Path
from random import Random
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from rune.markdown.test_widths import DRIVER, HEADER, packet

REFERENCE = "e164b77bb81dd338d0dbab386f9c6e00d94b060328e1daacba1a6c0c4f06e798"


def sizes():
    # Mixed violations and short columns from Rune's table_tests.rs.
    yield [110, 96, 400], [110, 20, 20], 300
    yield [120, 80, 400], [120, 20, 20], 300
    yield [80, 120, 600], [40, 50, 60], 500
    yield [80, 320], [20, 120], 200
    yield [0, 0], [0, 0], 100
    yield [], [], 0
    # At an exact limit, subtracting one rounded share changes the next by one ULP.
    yield [101/3, 100, 100], [0, 0, 0], 101
    rng = Random(6310)
    for i in range(1017):
        count = 1+i%128
        wide = [rng.randrange(1, 50000)/64 for _ in range(count)]
        fit = [rng.randrange(0, int(w*64)+1)/64 for w in wide]
        yield wide, fit, (sum(fit), sum(wide), sum(fit)/2, sum(wide)*2,
                          rng.uniform(sum(fit), sum(wide)))[min(i//128, 4)]


def main():
    parser = ArgumentParser(description=__doc__)
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    cases = [(*case, full, widest) for case in sizes()
             for full in (False, True) for widest in (False, True)]
    payload = b"".join(packet(*case) for case in cases)
    reference = None
    if args.oracle:
        reference = check_output([args.oracle.resolve()], input="".join(dumps(c)+"\n" for c in cases).encode(), timeout=15)
        assert len(reference) == 4*sum(len(c[0]) for c in cases)
        print("Rune", sha256(reference).hexdigest())
    with TemporaryDirectory() as tmp:
        src = Path(tmp) / "widths.kn"
        src.write_text(HEADER + "".join(Path(__file__).with_name(name).read_text()
                                        for name in ("width_storage.kn", "widths.kn")) + DRIVER)
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("." + arch)
                run([ROOT/"kern-cross", "build", src, "--target", arch, "--io", *flags,
                     "-o", binary], check=True, timeout=30)
                actual = check_output([*runner, binary], input=payload, timeout=30)
                if reference is not None:
                    assert actual == reference, (arch, flags, "Rune mismatch")
                assert sha256(actual).hexdigest() == REFERENCE, (arch, flags)
                print(arch, flags, len(actual)//4, "column widths matched")


if __name__ == "__main__":
    main()
