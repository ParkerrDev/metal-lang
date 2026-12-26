"""Check Lens with real sources, terminal input and a scratch pseudo-terminal."""
import fcntl
import os
from pathlib import Path
import pty
import re
import select
import struct
import subprocess
import sys
import tempfile
import termios
import time
import unittest

LENS = Path(sys.argv.pop(1)).resolve()
ROOT = Path(__file__).resolve().parents[1]
ANSI = re.compile(rb"\x1b\[[0-9;?]*[A-Za-z]")


def run(*args):
    return subprocess.run([LENS, *args], stdin=subprocess.DEVNULL, capture_output=True, timeout=10)


class Terminal:
    def __init__(self, *args):
        self.master, self.slave = pty.openpty()
        self.resize(116, 32)
        self.initial = termios.tcgetattr(self.slave)
        self.process = subprocess.Popen([LENS, *args], stdin=self.slave, stdout=self.slave,
                                        stderr=self.slave)

    def resize(self, cols, rows):
        fcntl.ioctl(self.slave, termios.TIOCSWINSZ, struct.pack("HHHH", rows, cols, 0, 0))

    def expect(self, needle, keys=b""):
        if keys:
            os.write(self.master, keys)
        until = time.monotonic() + 4
        data = b""
        while time.monotonic() < until:
            if select.select([self.master], [], [], .1)[0]:
                data += os.read(self.master, 65536)
                if data.endswith(b"\x1b[0m") or data.endswith(b"\x1b[?1049l"):
                    text = ANSI.sub(b"", data)
                    if needle in text or needle in data:
                        return text
            elif self.process.poll() is not None:
                break
        raise AssertionError((keys, needle, self.process.poll(), ANSI.sub(b"", data)[:450]))

    def close(self):
        if self.process.poll() is None:
            self.process.kill()
        self.process.wait(timeout=3)
        os.close(self.master)
        os.close(self.slave)


class LensTests(unittest.TestCase):
    def setUp(self):
        tmp = tempfile.TemporaryDirectory()
        self.addCleanup(tmp.cleanup)
        self.project = Path(tmp.name)
        self.app = self.project / "app.kn"
        self.app.write_text(
            '# fn fake() = ghost()\n'
            'task {\n'
            '  proc leaf() { return 0; }\n'
            '  proc red() { say("} # ghost()"); return leaf(); }\n'
            '  proc blue() { return leaf(); }\n'
            '  proc main() { red(); blue(); return red(); }\n'
            '}\n')

    def interactive(self, *args):
        term = Terminal(*args)
        self.addCleanup(term.close)
        term.expect(b"Metal Lang Lens")
        return term

    def finish(self, t, key=b"q"):
        t.expect(b"\x1b[?1049l", key)
        self.assertEqual(t.process.wait(timeout=3), 0)
        self.assertEqual(termios.tcgetattr(t.slave), t.initial)

    def test_graph(self):
        visible = self.project / "lib"
        visible.mkdir()
        helper = visible / "numbers.kn"
        helper.write_text("fn double(x) = x+x\nlaw positive(x) = double(x)>=x\n")
        consumer = self.project / "chart.kn"
        consumer.write_text('include "lib/numbers.kn"\nfn draw(n) = double(n)+double(n)\n')
        (self.project / "other.kn").write_text("fn two(n) = double(n)\n")
        (self.project / "loop").symlink_to(self.project)
        (self.project / ".hidden.kn").write_text("fn hidden() = 1")
        (self.project / "file.txt").write_text("fn foreign() = 1")
        result = run("--list", self.project, self.app)
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertEqual(result.stdout.decode().replace(str(self.project) + "/", "").splitlines(), [
            "app.kn:3 proc leaf", "app.kn:4 proc red leaf", "app.kn:5 proc blue leaf",
            "app.kn:6 proc main red blue", "chart.kn:2 fn draw double",
            "lib/numbers.kn:1 fn double", "lib/numbers.kn:2 law positive double",
            "other.kn:1 fn two",
        ])

    def test_self_and_pig(self):
        result = run("--list", ROOT / "utilities/lens.kn", ROOT / "tests/lens-pig.kn")
        self.assertEqual(result.returncode, 0, result.stderr)
        self.assertIn(b" fn main oval sq\n", result.stdout)
        self.assertIn(b" proc main collect buildIndex", result.stdout)
        self.assertRegex(result.stdout, rb" proc interact [^\n]*draw [^\n]*key")

    def test_source_and_back(self):
        t = self.interactive(self.app)
        t.expect(b"proc red()", b"\x1b[C")
        t.expect(b"proc blue()", b"\x1b[B")
        t.expect(b"Called by", b"\r")
        t.expect(b"proc leaf()", b"\r")
        t.expect(b"proc blue()", b"b")
        t.expect(b"proc main()", b"\t\r")
        t.expect(b"Enter source", b"\x1b")
        self.finish(t)

    def test_search_compare_and_resize(self):
        a = self.project / "before.kn"
        b = self.project / "after.kn"
        a.write_text("fn main(x) = x\n")
        b.write_text("fn main(x) = max(x,-x)\n")
        t = self.interactive(a, b)
        t.expect(b"No matches", b"/absent")
        t.expect(b"Esc  cancel", b"\x7f\x7f\x7f\x7f\x7f\x7fBefore")
        screen = t.expect(b"A  pinned", b"\rp/after\rv")
        self.assertIn(b"max(x,-x)", screen)
        self.assertIn(b"before.kn", screen)
        t.resize(39, 12)
        t.expect(b"Lens needs", b"\x0c")
        t.resize(80, 24)
        t.expect(b"marks show edits", b"\x0c")
        self.finish(t, b"\x03")

    def test_narrow_and_scroll(self):
        self.app.write_text("task {\n proc leaf() { return 0; }\n proc main() {\n"
                            + "  # a long body\n" * 41 + "  return leaf();\n }\n}\n")
        t = self.interactive(self.app)
        t.resize(80, 24)
        t.expect(b"Metal Lang Lens", b"\x0c")
        t.expect(b"proc main()", b" ")
        t.expect(b"return leaf()", b"\x1b[6~\x1b[6~\x1b[6~")
        t.expect(b"proc main()", b"\x15\x15\x15")
        self.finish(t)

    def test_scroll_many_children(self):
        self.app.write_text("task {\n" +
                            "".join(f"proc f{i}() {{ return 0; }}\n" for i in range(60)) +
                            "proc main() { " + "".join(f"f{i}(); " for i in range(60)) +
                            "return 0; }\n}\n")
        t = self.interactive(self.app)
        t.expect(b"proc f59()", b"lG")
        t.expect(b"proc f58()", b"k")
        t.expect(b"proc main()", b"h")
        self.finish(t)

    def test_no_terminal_and_literal_controls(self):
        result = run(self.app)
        self.assertNotEqual(result.returncode, 0)
        self.assertIn(b"--list", result.stderr)
        self.assertNotEqual(run("--list", self.project / "missing").returncode, 0)
        self.assertNotEqual(run("--unknown").returncode, 0)
        self.assertIn(b"Metal Lang Lens", run("--help").stdout)
        odd = self.project / "x\x1b[2J.kn"
        odd.write_text("fn main() = 42\n")
        self.assertNotIn(b"\x1b", run("--list", odd).stdout)


if __name__ == "__main__":
    unittest.main()
