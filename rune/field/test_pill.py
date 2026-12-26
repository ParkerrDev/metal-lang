"""Replay byte positions recorded by pill_reference.rs against pinned rune-edit."""
from pathlib import Path
import sys

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from rune.harness import programs


def cases():
    for line in (HERE / "pill_reference.txt").read_text().splitlines():
        *args, expected = map(int, line.split())
        yield args, expected
    for start, stop in [(2, 10), (0, 3), (1, 9223372036854775807)]:
        for mode in (1, 2):
            yield (stop, start+1, start+1, start, stop, mode), start if mode == 1 else stop
    for i, invalid in enumerate([-1, -1, 15, -1, 2, 3]):
        args = [12, 4, 8, 2, 10, 0]
        args[i] = invalid
        yield args, -1


if __name__ == "__main__":
    main = b"fn main(n,e,o,a,b,m) = field_pill(n,e,o,a,b,m)\n"
    examples = list(cases())
    assert len(examples) == 531
    for target in programs(HERE / "pill.kn", main=main):
        target.check("field_pill", examples)
        print("PASS", target.arch, len(examples), "pill endpoints")
