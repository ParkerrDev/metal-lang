"""Exercise the selected_with_pills contract at UTF-8 byte boundaries."""
from pathlib import Path
from struct import pack
import subprocess
import sys
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from rune.harness import ROOT, TARGETS, programs


def packet(text, labels, a, b, secure):
    source = text.encode()
    data = pack("<5I", len(source), a, b, secure, len(labels)) + source
    at = 0
    for label, replacement in labels:
        start = source.index(label.encode(), at)
        at = start + len(label.encode())
        reply = replacement.encode() if replacement is not None else b""
        data += pack("<IIi", start, at, -1 if replacement is None else len(reply)) + reply
    return data


def cases():
    url = "https://example.com/1"
    text = "See Ben in #general and @Fallback plus @Silent!"
    labels = [("Ben in #general", url), ("@Fallback", None), ("@Silent", "")]
    yield text, labels, 4, 19, 0, [0], url
    yield text, labels, 0, len(text), 0, [0, 1, 2], "See " + url + " and @Fallback plus !"
    yield text, [(label, None) for label, _ in labels], len(text), 0, 0, [0, 1, 2], text
    text = "héllo 👋@مرحبا日本語\nمرحبا שלום 🦀"
    labels = [("👋@مرحبا", "<" + url + ">"), ("日本語", "<https://example.com/2>"),
              ("שלום", "https://rtl.example/שלום")]
    size = len(text.encode())
    yield text, labels, 0, size, 0, [0, 1, 2], "héllo <https://example.com/1><https://example.com/2>\nمرحبا https://rtl.example/שלום 🦀"
    yield text, labels[:2] + [("שלום", "URL")], text.encode().index(b"\n")+1, size, 0, [2], "مرحبا URL 🦀"
    yield "a @x-agent b", [("@x-agent", "X")], 2, 2, 0, [], ""
    yield "a @x-agent b", [("@x-agent", "REPLACED")], 3, 8, 0, [], "x-age"
    yield "plain text", [], 0, 5, 0, [], "plain"
    yield "hunter2", [], 0, 7, 1, [], ""
    yield "hidden", [("hidden", "leak")], 0, 6, 1, [], ""
    yield "xy", [("x", ""), ("y", "Z")], 2, 0, 0, [0, 1], "Z"
    yield "z"*64, [("z", "a")]*64, 0, 64, 0, list(range(64)), "a"*64


def exercise(command):
    for i, (text, labels, a, b, secure, calls, expected) in enumerate(cases(), 1):
        data = packet(text, labels, a, b, secure)
        value = subprocess.check_output(command, input=data, timeout=5)
        assert value == pack("<I", len(calls)) + bytes(calls) + expected.encode(), (i, value)
    for data in [packet("a", [], 0, 2, 0), packet("ab", [("a", "x"*4096)], 0, 2, 0)]:
        bad = subprocess.run(command, input=data, capture_output=True, timeout=5)
        assert bad.returncode == 3 and not bad.stdout
    return i + 2


if __name__ == "__main__":
    main = b"fn main(s,a,b,x,y,n,w,k) = clip_pill(s,a,b,x,y,n,w,k)\n"
    for target in programs(HERE/"pill.kn", main=main):
        target.check("clip_pill", [
            ((0, 0, 1, 0, 1, 2**63-1, 1, 2), -2),
            ((0, 0, 1, 0, 1, -2, 0, 0), -2),
            ((0, 0, 2, 0, 2, 1, 0, 1), 2),
        ])
    for arch, runner in TARGETS:
        with TemporaryDirectory() as temp:
            program = Path(temp)/"copy"
            subprocess.run([ROOT/"kern-cross", "build", HERE/"selected_test.kn",
                            "--target", arch, "--io", "--opt", "--include", HERE.parents[1],
                            "-o", program], check=True, timeout=30)
            print(arch, exercise([*runner, program]), "clipboard cases passed")
