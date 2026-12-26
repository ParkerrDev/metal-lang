"""Test the announcement transaction and UTF-8 adapter on both Linux targets."""
from pathlib import Path
from struct import pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory
import os

HERE = Path(__file__).resolve().parent
TREE = Path(os.environ.get("KERN_TREE", HERE.parents[1]))


def packet(code, arg=0, text=""):
    raw = text.encode()
    return pack("<III", code, arg, len(raw)) + raw


def check(command):
    events = bytearray()
    expected = bytearray()

    def step(op, arg=0, text="", left=0, right=0, how=0, label=""):
        events.extend(packet(op, arg, text))
        raw = label.encode()
        expected.extend(pack("<BBBI", left, right, how, len(raw)) + raw)

    step(1, 0, "Ignored off")
    step(1, 2, "")
    step(1, 1, "   \t\n ")
    step(1, 2, "Disk full", 1)
    step(1, 1, "Draft saved", 2)
    step(8, 0, left=2, how=2, label="Disk full")
    step(8, 1, left=2, how=1, label="Draft saved")
    step(0)
    step(1, 2, "Auth expired", 1)
    step(2, 1, "Synced 3 notes", 1, 1)
    step(2, 2, "Connection restored", 1, 2)
    step(3, left=3)
    step(8, 0, left=3, how=2, label="Auth expired")
    step(8, 1, left=3, how=1, label="Synced 3 notes")
    step(8, 2, left=3, how=2, label="Connection restored")
    step(9, 0, left=3, how=2, label="Connection restored")
    step(4, 1, how=2, label="Auth expired")
    step(5, how=2, label="Connection restored\u200b")
    step(5, how=1, label="Synced 3 notes")
    step(5)
    step(6, 0, "\u200b\u3000left\u200bright\u00a0\u200b", label="leftright")
    step(7, 0, "\u200btext \u200b\u200b", label="\u200btext ")
    step(1, 1, " 🗒 ", 1)
    step(4, 1, how=1, label=" 🗒 \u200b")
    assert check_output(command, input=events, timeout=10) == expected
    for invalid in (packet(1, 3, "text"), packet(1, 2, "a" * 4097), packet(1, 2, "a") * 65):
        result = run(command, input=invalid, capture_output=True, timeout=10)
        assert result.returncode == 3


if __name__ == "__main__":
    for arch, runner in (("x86_64", []), ("aarch64", ["qemu-aarch64-static"])):
        with TemporaryDirectory() as work:
            exe = Path(work) / "labels"
            run([TREE / "kern-cross", "build", HERE / "label_test.kn", "--include", HERE.parents[1],
                 "--io", "--opt", "--target", arch, "-o", exe], check=True, timeout=30)
            check([*runner, exe])
            print(arch, "announcement transaction, priority, UTF-8 and marker checks passed")
