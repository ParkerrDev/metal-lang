"""Dense short blocks: the grammar, checked results, traps, refusals and the image itself."""
from concurrent.futures import ThreadPoolExecutor
import json
import os
from pathlib import Path
import random
import re
import subprocess
import sys
import unittest

from borrows import ROOT, TaskCase
from dense_model import Machine, Slow, Trap
from dense_random import Main, Procedure, mutate, number, relabel, text

FAILED = b"kern: task failed (I/O, range or overflow)\n"
WORKERS = min(8, len(os.sched_getaffinity(0)))
SECONDS = float(os.environ.get("DENSE_SECONDS", "0"))

# Procedures that use every form, with answers worked out by hand.
KNOWN = [
    ("while a>0:a/=5 b+=a", [("25", 6), ("4", 0), ("-3", 0)]),
    ("b=1 while b*b<=a:if a%b==0:c+=b if b*b<a c+=a/b;b++ c", [("6", 12), ("28", 56), ("1", 1)]),
    ("if a<2 return 0 b=2 while b*b<=a:if a%b==0 return 0 b++ 1", [("2", 1), ("91", 0), ("97", 1)]),
    ("b=max c=a+1:c*(5-c) b", [("9", 6), ("0", 0)]),
    ("count a=#:s.a!=32&&(a==0||s[a-1]==32)", [("", 0), ("a bc  d", 3)]),
    ("max a=#:if a>0&&s[a-1]==s.a b++ else b=1 b", [("aabbbc", 3), ("", 0)]),
    ("all a=#/2:s.a==s[#-1-a]", [("level", 1), ("ab", 0), ("", 1)]),
    ("any a=1..# if s.a>57:s[a-1]>57", [("1a2b", 0), ("1ab", 1)]),
    ("for a,b=s if b==44 c+=a;c", [("a,b,", 4), ("", 0)]),
    ("sum a=1..=3 for b=a..4:a*b+0*#", [("", 25)]),
    ("#*2", [("abc", 6)]),
    ("a=b=3 a+=b a*b+#", [("ab", 20)]),
    ("a=5 a min=#;a max=2;a", [("", 2), ("abc", 3), ("abcdefgh", 5)]),
    ("t[s.0-48]=7 t.3", [("3", 7), ("4", 0)]),
    ("for a=10 by 3 b=b*10+a%10;b+#", [("", 369)]),
    ("return-1", [("5", -1)]),
    ("a>0?a:abs(a)", [("-9", 9), ("4", 4), ("-9223372036854775808", None)]),
    ("a/-3", [("7", -2), ("-7", 2), ("9223372036854775807", -3074457345618258602)]),
    ("a%-3", [("7", 1), ("-7", -1)]),
    ("a*a", [("3037000499", 9223372030926249001), ("3037000500", None)]),
    ("a+1", [("9223372036854775807", None), ("-1", 0)]),
    ("a-1", [("-9223372036854775808", None), ("0", -1)]),
    ("7/a", [("0", None), ("2", 3)]),
    ("s[#-1]", [("", None), ("ab", 98)]),
    ("a=#+1 s.a", [("ab", None)]),
    ("t[257-#]", [("", None), ("a", 0)]),
]

# Rows whose shapes reach the wide loops, the scratch table and long divisions.
SEEDS = [body for body, _ in KNOWN] + [
    "b=a c=a d=2 while d*d<=b:if b%d==0:c-=c/d while b%d==0 b/=d;d++;if b>1 c-=c/b",
    "b=37 c=1 while a>0:if a%2==1 c=c*b%1000003 b=b*b%1000003 a/=2 c",
    "b=997 while b>0:c+=a/b d=a%b a=b b=d c",
    "for a=s:if a==40 b++ else b-- if b<0 return-1 c max=b b!=0?-1:c",
    "for a=s if a==46:if b==0 return 0 c++ b=0 d=0 else:if b>0&&d==0 return 0 b++ d=d*10+a-48 if d>255 return 0 b>0&&c==3?1:0",
    "a=#-1 while b<=a:c=s.b d=s.a if c<d:e max=c f+=e-c b++ else:g max=d f+=g-d a-- f",
    "for a=s b+=a-48 for a=#:c=s.a-48 b-=c if d==b return a d+=c;-1",
    "for a=#-1:b max=a+s.a-48 if a==c:if b==c return-1 d++ c=b d",
    "for a=#-2 if s.a==s[a+2]&&s.a!=s[a+1] return a;-1",
    "sum a=# by 2:abs(s.a-s[(a+2)%#])",
    "max a=# by 2 for b=a+2..# by 2:c=s.a-s.b d=s[a+1]-s[b+1] c*c+d*d",
    "sum a=2..#:abs(s.a-s[a-2])",
    "for a=10 t.a=a b=10 for a=# by 2:c=t[s.a-48] d=t[s[a+1]-48] if c!=d:b-- for e=10 if t.e==d t.e=c",
    "max a=s:b=a-48 t.b++ t.b",
    "for a=s:b=a-48 c=b-d e=(c<0?e*19-2*c-1:e*19+2*c)%1000003 d=b e",
    "b=1 for c=a b=b*(4*c+2)/(c+2)",
    "b=1 for c=1..6 b=b*(a+1-c)/c",
    "t[0]=1 for b=1..=a for c=b..=a t.c=(t.c+t[c-b])%1000003 t.a",
    "b=1 while b*a%1009!=1 b++",
    "for a=s b=(b*26+(a-97+13)%26)%1000003",
    "all a=97..123:any b=#:s.b==a",
    "count a=s:a==97||a==101||a==105||a==111||a==117",
    "while a<# if s.a>=53:b++ a+=3 else a++ b",
    "sum a=1..#-1:b=s[a-1]+s[a+1]-2*s.a b*b",
    "count a=1..#:(s.a-53)*(s[a-1]-53)<0",
    "for a=s t[a-48]++ for a=1..10 if t.a>t.b b=a",
]

# Each row must be refused with this code. Its neighbour differs in one place and must compile.
REFUSED = [
    ("b=1 d=2 b", "b=1 c=2 b", "E02"),
    ("for a=#:a++;0", "for a=#:b++;0", "E02"),
    ("for a=#:b++;a", "for a=#:b++;b", "E02"),
    ("for a,a=s b+=a", "for a,b=s c+=a", "E02"),
    ("for a=# by 0 b++", "for a=# by 1 b++", "E02"),
    ("while a b++ 0", "while a>0 a-- 0", "E12"),
    ("a+(a==1)", "a+(a==1?1:0)", "E12"),
    ("q9(a)", "q0(a)", "E17"),
    ("a+9223372036854775808", "a+9223372036854775807", "E13"),
    ("sum b=a:c=b", "sum b=a:c=b c", "E02"),
    ("a 12x", "a+12", "E02"),
    ("return a a++", "a++ return a", "E77"),
]
HEAD = "  short s, t[257] {\n"


def program(rows):
    """One procedure per row. The first argument picks one, the rest are its inputs."""
    machines = [Machine("q " + r) for r in rows]
    arms = "".join(f"      {i}: q{i}({'x' if m.text else 'parse64(x)'}),\n" for i, m in enumerate(machines))
    return ("task {\n  buf out[4096];\n" + HEAD + "".join(f"    q{i} {r}\n" for i, r in enumerate(rows))
            + "  }\n\n  proc main() {\n    let k = parse64(arg(1));\n    var o = 0;\n    var i = 2;\n"
              "    while i < argc() {\n      let x = arg(i);\n      o = putnum(out, o, match k {\n" + arms
            + "      _: 0,\n      });\n      out[o] = 10;\n      o += 1;\n      if o > len(out) - 32 {\n"
              "        write(1, out, 0, o);\n        o = 0;\n      }\n      i += 1;\n    }\n"
              "    write(1, out, 0, o);\n    return 0;\n  }\n}\n")


class Tool:
    """A compiler and a directory of its own, so that tests can run side by side."""

    def __init__(self, folder):
        self.folder = Path(folder)
        self.folder.mkdir(parents=True, exist_ok=True)
        self.count = 0

    def compile(self, source, flags=()):
        self.count += 1
        path = self.folder/f"{self.count}.kn"
        image = self.folder/f"{self.count}"
        path.write_text(source)
        done = subprocess.run([ROOT/"kern", "--json", "build", path, "-o", image, "--io", "--opt", *flags],
                              capture_output=True, timeout=20)
        path.unlink()
        return image, (json.loads(done.stderr) if done.returncode else None)


def run(image, args):
    return subprocess.run([image, *args], capture_output=True, timeout=20)


def compare(tool, rows, inputs):
    """Compile the rows alone, then together, and compare each with the reference."""
    kept, bad, answers, traps = [], [], 0, 0
    for r in rows:
        try:
            m = Machine("q " + r)
        except (SyntaxError, StopIteration, IndexError, ValueError):
            continue
        image, error = tool.compile(program([r]))
        if error:
            if not error.get("code", "").startswith("E") or error["code"] == "E99":
                bad.append((r, error))
            continue
        image.unlink()
        kept.append((r, m))
    if not kept:
        return 0, 0, bad
    image, error = tool.compile(program([r for r, _ in kept]))
    if error:
        return 0, 0, bad + [("together", error)]
    for i, (r, m) in enumerate(kept):
        good = []
        for a in inputs(m):
            try:
                want = m.run(a)
            except Slow:
                continue
            except Trap:
                traps += 1
                done = run(image, [str(i), a])
                if (done.returncode, done.stdout, done.stderr) != (2, b"", FAILED):
                    bad.append((r, a, "must stop", done))
                continue
            except (ValueError, SyntaxError):
                break
            good.append((a, want))
        done = run(image, [str(i), *[a for a, _ in good]])
        answers += len(good)
        if (done.returncode, done.stdout) != (0, b"".join(b"%d\n" % w for _, w in good)):
            bad.append((r, good, done))
    image.unlink()
    return answers, traps, bad


class Dense(TaskCase):
    def tool(self, name="t"):
        return Tool(self.work/name)

    def test_generated(self):
        self.assertEqual(subprocess.run([sys.executable, "-B", ROOT/"tools/dense.py", "--check"]).returncode, 0)

    def test_runtime_registers(self):
        """The compiler knows every register that a runtime routine overwrites."""
        names = [("rax", "eax", "al"), ("rcx", "ecx", "cl"), ("rdx", "edx", "dl"), ("rbx", "ebx", "bl"), (), ("rbp", "ebp"),
                 ("rsi", "esi", "sil"), ("rdi", "edi", "dil")] + [(f"r{i}", f"r{i}d", f"r{i}w", f"r{i}b") for i in range(8, 16)]
        number = {name: i for i, row in enumerate(names) for name in row}
        written, saved, routine = {}, {}, None
        for line in (ROOT/"native/task/dense.s").read_text().splitlines():
            line = line.split("#")[0].strip()
            label = re.match(r"([a-z_]+|[0-9]):\s*", line)
            if label:
                line = line[label.end():]
                if not label[1].isdigit():
                    routine = label[1]
                    written[routine], saved[routine] = set(), []
            if not routine or not line:
                continue
            op, _, rest = line.partition(" ")
            first = rest.split(",")[0].strip()
            if op == "push" and first in number and not written[routine] & {number[first]}:
                saved[routine].append(number[first])
            elif op == "syscall":
                written[routine] |= {0, 1, 11}
            elif op in ("mul", "div"):
                written[routine] |= {0, 2}
            elif op == "rep":
                written[routine] |= {1, 7} | ({6} if "movs" in rest else set())
            elif op not in ("push", "cmp", "test", "call") and op[0] != "j" and first in number:
                written[routine].add(number[first])
        masks = dict(re.findall(r"^R_([A-Z]+) = (0x[0-9a-f]+)$", (ROOT/"src/dense/alloc.py").read_text(), re.M))
        for mask, routine in (("PARSE", "rt_parse"), ("PUTNUM", "rt_put"), ("WRITE", "rt_write"), ("SCAN", "rt_scan")):
            lost = written[routine] - (set(saved[routine]) if routine == "rt_scan" else set())
            self.assertTrue(lost, routine)
            self.assertEqual({r for r in lost if not int(masks[mask], 16) >> r & 1}, set(), routine)

    def test_known(self):
        self.src.write_text(program([r for r, _ in KNOWN]))
        self.build(self.src.read_text(), "x86_64", flags=("--opt",))
        for i, (row, cases) in enumerate(KNOWN):
            for a, want in cases:
                done = run(self.dest, [str(i), a])
                if want is None:
                    self.assertEqual((done.returncode, done.stdout, done.stderr), (2, b"", FAILED), (row, a))
                    self.assertRaises(Trap, Machine("q " + row).run, a.encode())
                else:
                    self.assertEqual((done.returncode, done.stdout), (0, b"%d\n" % want), (row, a))
                    self.assertEqual(Machine("q " + row).run(a.encode()), want, (row, a))

    def test_reference(self):
        """The example in the language reference builds, prints what the text says and is formatted."""
        text = (ROOT/"docs/tasks.md").read_text().split("## Dense short blocks")[1]
        source = text.split("```metal\n")[1].split("```")[0]
        self.build(source, "x86_64", flags=("--opt",))
        for args, want in ((("1", "a12b"), 3), (("0", "100"), 24), (("2", "hello"), 4), (("3", "level"), 1), (("3", "ab"), 0)):
            self.assertEqual(run(self.dest, list(args)).stdout, b"%d\n" % want, args)
        self.src.write_text(source)
        done = subprocess.run([ROOT/"build/kernfmt", self.src], text=True, capture_output=True)
        self.assertEqual((done.returncode, done.stdout), (0, source))

    def test_refusals(self):
        tool = self.tool()
        for bad, good, code in REFUSED:
            head = "    q0 a+1\n"
            source = program(["a+#"]).replace("    q0 a+#\n", head + "    f {}\n").replace("0: q0(x)", "0: q0(parse64(x))")
            image, error = tool.compile(source.replace("{}", good))
            self.assertIsNone(error, good)
            image, error = tool.compile(source.replace("{}", bad))
            self.assertIsNotNone(error, bad)
            self.assertEqual((error["code"], error["line"]), (code, 5), (bad, error))
            self.assertFalse(image.exists())

    def test_targets(self):
        """The form exists for executables only and says so elsewhere."""
        source = program(["a+1"])
        self.src.write_text(source)
        for tool, flags in (("kern", ()), ("kern-cross", ("--io", "--target", "aarch64")), ("kern", ("--io", "--map")),
                            ("kern", ("--io", "--net")), ("kern", ("--io", "--stream"))):
            done = subprocess.run([ROOT/tool, "build", self.src, "-o", self.dest, *flags], capture_output=True)
            self.assertNotEqual(done.returncode, 0, flags)
            self.assertFalse(self.dest.exists(), flags)
        self.assertEqual(subprocess.run([ROOT/"kern", "check", self.src, "--io"], capture_output=True).returncode, 0)

    def test_image(self):
        """The checksum rejects a changed image before any of its code runs on input."""
        self.build(program(["a+1"]), "x86_64", flags=("--opt",))
        self.assertEqual(subprocess.run([ROOT/"kern", "audit", self.dest], capture_output=True).returncode, 0)
        image = bytearray(self.dest.read_bytes())
        broken = self.work/"broken"
        rng = random.Random(3)
        for at in [len(image) - 1, len(image) - 5, *(rng.randrange(1040, len(image)) for _ in range(30))]:
            copy = image[:]
            copy[at] ^= 1 << rng.randrange(8)
            broken.write_bytes(copy)
            broken.chmod(0o755)
            done = run(broken, ["0", "1"])
            self.assertEqual((done.returncode, done.stdout), (65, b""), at)
            broken.unlink()

    def test_output_failure(self):
        self.build(program(["a+1"]), "x86_64", flags=("--opt",))
        with open("/dev/full", "wb") as full:
            done = subprocess.run([self.dest, "0", "1"], stdout=full, stderr=subprocess.PIPE)
        self.assertEqual((done.returncode, done.stderr), (2, FAILED))
        r, w = os.pipe()
        os.close(r)
        done = subprocess.run([self.dest, "0", "1"], stdout=w, stderr=subprocess.PIPE)
        os.close(w)
        self.assertEqual((done.returncode, done.stderr), (2, FAILED))
        for args in ([], ["x"], ["0", "1x"], ["0", ""], ["0", "9223372036854775808"], ["0", "+1"]):
            done = run(self.dest, args)
            self.assertEqual((done.returncode, done.stdout), (2, b""), args)

    def test_text_ends(self):
        """Texts at every distance from the end of the stack, where the next page is missing."""
        self.build(program(["count a=s:a==55", "max a=1..#:abs(s.a-s[a-1])"]), "x86_64", flags=("--opt",))
        for size in [*range(0, 70), 4079, 4080, 4096, 120000]:
            word = "7" * size
            done = subprocess.run(["a", "0", word], executable=self.dest, capture_output=True, env={})
            self.assertEqual((done.returncode, done.stdout), (0, b"%d\n" % size), size)
            done = subprocess.run(["a", "1", word], executable=self.dest, capture_output=True, env={})
            self.assertEqual((done.returncode, done.stdout), (0, b"0\n"), size)

    def test_storage(self):
        """A buffer reads as zero until the program stores to it."""
        for body in ("write(1, out, 0, 9);", "out[3] = 65; write(1, out, 0, 9);", "o = putnum(out, 3, 7) + 5; write(1, out, 0, o);"):
            source = "task {\n  buf out[64];\n  short s {\n    f #\n  }\n\n  proc main() {\n    var o = f(arg(0)) * 0;\n    " + body + "\n    return o * 0;\n  }\n}\n"
            image, error = self.tool().compile(source)
            self.assertIsNone(error, body)
            done = run(image, [])
            self.assertEqual((done.returncode, len(done.stdout)), (0, 9), body)
            self.assertEqual(set(done.stdout) - {0}, set() if body[0] == "w" else {65} if "65" in body else {55})

    def test_format(self):
        fmt = ROOT/"build/kernfmt"
        loose = "task {\n buf out[9];\n short  s ,t[ 9 ] {\n  f  for a = s :b += a-48;  if b >9 return - 1 b  // note  \n\n g count a = # : s . a==3\n }\n proc main(){return f(arg(1));}\n}\n"
        tidy = "  short s, t[9] {\n    f for a=s:b+=a-48;if b>9 return-1 b  // note\n    g count a=#:s.a==3\n  }\n"
        self.src.write_text(loose)
        shown = subprocess.run([fmt, self.src], capture_output=True, check=True).stdout.decode()
        self.assertIn(tidy, shown)
        self.src.write_text(shown)
        self.assertEqual(subprocess.run([fmt, "--check", self.src]).returncode, 0)
        rng = random.Random(8)
        tool = self.tool()
        for body in SEEDS:
            spread = "".join(c + rng.choice(["", " ", "  ", "\t"]) if c in ",;:?*%)]" else c for c in body)
            self.src.write_text(program([spread]).replace("q0 " + spread, "q0 " + body))
            image, error = tool.compile(self.src.read_text())
            self.assertIsNone(error, body)
            want = image.read_bytes()
            self.src.write_text(program([body]).replace("q0 " + body, "q0 " + spread))
            shown = subprocess.run([fmt, self.src], capture_output=True, check=True).stdout.decode()
            self.assertIn("    q0 " + body + "\n", shown)
            image, error = tool.compile(shown)
            self.assertIsNone(error, shown)
            self.assertEqual(image.read_bytes(), want, body)

    def spread(self, job, seeds):
        with ThreadPoolExecutor(WORKERS) as pool:
            return list(pool.map(job, seeds))

    def test_random(self):
        def job(seed):
            rng = random.Random(seed)
            tool = self.tool(f"r{seed}")
            rows = [relabel(mutate(rng, rng.choice(SEEDS)) if rng.random() < .5 else Procedure(rng).body()) for _ in range(24)]
            return compare(tool, rows, lambda m: [text(rng) if m.text else number(rng) for _ in range(14)])
        found = self.spread(job, range(40 if not SECONDS else int(40 * SECONDS)))
        self.assertEqual([b for _, _, bad in found for b in bad][:3], [])
        self.assertGreater(sum(a for a, _, _ in found), 5000)
        self.assertGreater(sum(t for _, t, _ in found), 500)

    def test_seeds(self):
        def job(seed):
            rng = random.Random(seed)
            return compare(self.tool(f"s{seed}"), SEEDS, lambda m: [text(rng) if m.text else number(rng) for _ in range(40)])
        for answers, _, bad in self.spread(job, range(4)):
            self.assertEqual(bad[:3], [])
            self.assertGreater(answers, 900)

    def test_main(self):
        """The rest of the task agrees with the ordinary compiler path on the same statements."""
        def job(seed):
            rng = random.Random(seed)
            tool = self.tool(f"m{seed}")
            same, bad = 0, []
            for _ in range(60):
                m = Main(rng)
                new, error = tool.compile(m.text())
                old, other = tool.compile(m.plain())
                if error and error["code"] == "E99":
                    bad.append((m.text(), error))
                if error or other:
                    continue
                for _ in range(4):
                    args = [str(rng.choice([0, 1, 5, -3, 99, 12345, -70000, 2**40, -2**62])) for _ in range(3)]
                    a, b = run(new, args), run(old, args)
                    same += 1
                    if (a.returncode, a.stdout) != (b.returncode, b.stdout):
                        bad.append((m.text(), args, a, b))
                new.unlink()
                old.unlink()
            return same, bad
        found = self.spread(job, range(16 if not SECONDS else int(16 * SECONDS)))
        self.assertEqual([b for _, bad in found for b in bad][:1], [])
        self.assertGreater(sum(s for s, _ in found), 500)


if __name__ == "__main__":
    unittest.main()
