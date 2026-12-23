"""Random dense procedures, mutations of real ones, and random main() bodies."""
import re

NUMBERS = [0, 1, 2, 3, 4, 5, 7, 8, 9, 10, 15, 16, 17, 31, 32, 48, 50, 53, 57, 97, 100, 127,
           128, 255, 256, 257, 1000, 1009, 65536, 1000003, 2**31 - 1, 2**31, 2**32 + 1,
           2**62, 2**63 - 1]
COMPARE = ["==", "!=", "<", "<=", ">", ">="]
LETTERS = "abcdefghijklmnopqruvwxyz"
PIECE = re.compile(r"\d+|\.\.=|\.\.|&&|\|\||[=!<>]=|\+\+|--|[-+*/%]=|(?<![-+*/%=<>!])[<>](?!=)"
                   r"|[-+*/%](?![-+=])|\b(?:max|any|all|sum)\b|(?<![a-z.])[a-h](?![a-z])")


def relabel(body):
    """Name registers in the order of their first mention, as the language asks."""
    text = bool(re.search(r"\bs\b|#", body))
    names = {} if text else {"a": "a"}
    free = iter(LETTERS if text else LETTERS[1:])

    def name(m):
        v = m.group()
        if v in "st":
            return v
        if v not in names:
            names[v] = next(free)
        return names[v]
    return re.sub(r"(?<![a-z])[a-z](?![a-z])", name, body)


def mutate(rng, body):
    for _ in range(rng.choice([1, 1, 2, 3, 5])):
        spots = list(PIECE.finditer(body))
        if not spots:
            break
        m = rng.choice(spots)
        v = m.group()
        if v.isdigit():
            new = str(rng.choice([rng.choice(NUMBERS), max(0, int(v) + rng.choice([-1, 1])), int(v) * rng.choice([2, 10])]))
        elif v[-1] == "=" and v[0] in "+-*/%":
            new = rng.choice(["+=", "-=", "*=", "/=", "%=", " max=", " min="])
        else:
            kinds = (["..", "..="], ["&&", "||"], COMPARE, ["++", "--"], list("+-*/%"), ["any", "all"], ["max", "sum"])
            new = rng.choice(next((k for k in kinds if v in k), list("abcdefg")))
        body = body[:m.start()] + new + body[m.end():]
    return body


class Procedure:
    """A random procedure, mostly one that the compiler accepts."""

    def __init__(self, rng):
        self.rng = rng
        self.regs = []
        self.text = rng.random() < .75
        self.table = rng.random() < .4
        self.counting = []
        self.ended = set()

    def new(self):
        r = next((c for c in "abcdefgh" if c not in self.regs), None)
        if r:
            self.regs.append(r)
        return r

    def var(self):
        v = [r for r in self.regs if r not in self.ended]
        return self.rng.choice(v) if v else "7"

    def number(self):
        return str(self.rng.choice(NUMBERS[:22] if self.rng.random() < .85 else NUMBERS))

    def expr(self, d=2):
        rng = self.rng
        c = rng.random()
        if d <= 0 or c < .3:
            return self.var() if rng.random() < .65 else "#" if self.text and rng.random() < .3 else self.number()
        if c < .5 and self.text:
            v = self.var()
            return "s[" + rng.choice([v, v + "-1", v + "+1", "#-1-" + v, self.expr(d - 1)]) + "]"
        if c < .6 and self.table:
            return "t[" + rng.choice([self.var(), self.var() + "-1", f"abs({self.expr(d - 1)})%257"]) + "]"
        if c < .65:
            return f"abs({self.expr(d - 1)})"
        if c < .7:
            return f"({self.test(d - 1)}?{self.expr(d - 1)}:{self.expr(d - 1)})"
        if c < .8:
            return f"({self.expr(d - 1)}){rng.choice('/%')}{rng.choice([self.number(), '(' + self.expr(d - 1) + ')'])}"
        return f"({self.expr(d - 1)}{rng.choice('++--*')}{self.expr(d - 1)})"

    def test(self, d=2):
        rng = self.rng
        if d > 0 and rng.random() < .3:
            return f"({self.test(d - 1)}{rng.choice(['&&', '||'])}{self.test(d - 1)})"
        return self.expr(d - 1) + rng.choice(COMPARE) + (self.number() if rng.random() < .5 else self.expr(d - 1))

    def header(self):
        rng = self.rng
        low = rng.choice([self.number(), "0", "1"])
        high = rng.choice(["#" if self.text else "9", "20", self.number(), self.expr(1)])
        v = self.new()
        if not v:
            return None
        k = rng.random()
        if self.text and k < .25:
            return v, v + "=s"
        if self.text and k < .55:
            return v, v + "=" + rng.choice(["#", "1..#", "0..#-1", "2..#", "#-1"])
        return v, v + "=" + rng.choice([f"{low}..{high}", f"{low}..={high}", high]) + rng.choice(["", "", "", " by 2", " by 3"])

    def loop(self, inside):
        h = self.header()
        if not h:
            return None
        self.counting.append(h[0])
        body = inside()
        self.counting.pop()
        self.ended.add(h[0])
        return h[1], body

    def reduction(self):
        rng = self.rng
        kind = rng.choice(["count", "sum", "max", "any", "all"])
        truth = kind in ("count", "any", "all")

        def inside():
            keep = f" if {self.test()}" if rng.random() < .3 else ""
            rows = "".join(self.statement(0) + " " for _ in range(rng.choice([0, 0, 0, 1, 2])))
            return keep + ":" + rows + (self.test() if truth else self.expr())
        x = self.loop(inside)
        if not x:
            return "1"
        return f"({kind} {x[0]}{x[1]})" + ("?1:0" if kind in ("any", "all") else "")

    def statement(self, d):
        rng = self.rng
        k = rng.random()
        free = [r for r in self.regs if r not in self.counting and r not in self.ended]
        if d > 0 and k < .3:
            x = self.loop(lambda: " ".join(self.statement(d - 1) for _ in range(rng.choice([1, 2, 3]))))
            if x:
                return f"for {x[0]} {{{x[1]}}}"
        if d > 0 and k < .4 and free:
            v = rng.choice(free)
            return f"while {v}>{rng.choice(['0', '1', self.number()])} {{{self.statement(d - 1)} {v}{rng.choice(['/=2', '/=3', '--', '-=7', '/=10'])}}}"
        if k < .6:
            c = self.test()
            a = self.statement(d - 1)
            return f"if {c} {{{a}}}" + (f" else {{{self.statement(d - 1)}}}" if rng.random() < .4 else "")
        if self.table and k < .75:
            at = rng.choice([self.var(), f"abs({self.expr(1)})%200"])
            return f"t[{at}]{rng.choice(['=', '+=', '-='])}{self.expr()}"
        if k < .78:
            return f"if {self.test()} {{return {self.expr()}}}"
        e = self.expr() if rng.random() < .85 else "(" + self.reduction() + ")"
        v = rng.choice(free) if free and rng.random() < .7 else self.new() or (rng.choice(free) if free else None)
        if not v:
            return "a=a"
        return v + rng.choice(["=", "=", "+=", "-=", "+=", "*=", " max=", " min=", "/=", "%="]) + e

    def body(self):
        if not self.text:
            self.regs.append("a")
        rows = " ".join(self.statement(2) for _ in range(self.rng.choice([1, 2, 3, 4])))
        return f"{rows} return {self.expr() if self.rng.random() < .6 else self.reduction()}"


def text(rng):
    n = rng.choice([0, 1, 2, 3, 5, 8, 14, 15, 16, 17, 18, 31, 32, 33, 47, 48, 49, 64, 80, 130, 300])
    letters = rng.choice([b"0123456789", b"01", b"55", b"abcdefghijklmnopqrstuvwxyz ", bytes(range(1, 256)), b"()[], \"%\tAZaz"])
    return bytes(rng.choice(letters) for _ in range(n))


def number(rng):
    return str(rng.choice([0, 1, 2, 9, 10, 255, 256, 257, 2**31 - 1, 2**31, 2**63 - 1, -2**63, -1, -7, -1000003,
                           rng.randrange(200), rng.randrange(-10**6, 10**6), rng.randrange(-2**63, 2**63)])).encode()


class Main:
    """A random main() with calls, matches, buffers and more variables than registers.
    text() is for a task with a dense block. plain() has the same meaning without texts."""
    DENSE = ["a*3-7", "a%11-5", "0-a", "abs(a)/3", "b=a while b>0:b/=5 c+=b;c"]
    PLAIN = ["a*3-7", "a%11-5", "0-a", "b=a if b<0 b=0-b b/3", "b=a c=0 while b>0 {b/=5 c+=b} c"]

    def __init__(self, rng):
        self.rng = rng
        self.names = []
        self.mutable = []
        self.count = 0
        rows = "".join(self.statement(0, 2) for _ in range(rng.randint(2, 9)))
        body = "  proc main() {\n    var o = 0;\n" + rows + self.show([], "    ") + "    write(1, out, 0, o);\n    return 0;\n  }\n}\n"
        if rng.random() < .5:
            body = re.sub(r"o = putnum\(out, (.*)\) \+ 1;", r"o = putnum(out, \1);\n out[o] = 10;\n o += 1;", body)
        if rng.random() < .5:
            body = re.sub(r"out\[(?!o\])", "two[", body).replace("o + 3", "o")
        self.body = body
        self.used = [i for i in range(5) if f"q{i}(" in body]

    def name(self):
        self.count += 1
        return f"v{self.count}"

    def expr(self, d=0):
        rng = self.rng
        c = rng.random()
        if d > 2 or c < .3:
            return rng.choice(self.names) if self.names and rng.random() < .75 else str(rng.choice([0, 1, 2, 5, 17, 100, 255, 1000, 70000]))
        if c < .62:
            return f"({self.expr(d + 1)} {rng.choice('+-*')} {self.expr(d + 1)})"
        if c < .7:
            return f"({self.expr(d + 1)} {rng.choice('/%')} {rng.choice([1, 2, 3, 7, 10, 64, 1000])})"
        if c < .88:
            return f"q{rng.randrange(5)}({self.expr(d + 1)})"
        if c < .92:
            return f"parse64(arg({rng.choice([1, 2, 3])}))"
        if c < .935:
            return f"qt(arg({rng.choice([1, 2, 3])}))"
        if c < .945:
            return "argc()"
        if c < .965:
            return f"{rng.choice(['two', 'two', 'out'])}[{self.index(d + 1)}]"
        arms = [rng.choice(self.names) if self.names and rng.random() < .7 else str(rng.choice([0, 3, 77])) for _ in range(3)]
        return f"(match {self.expr(d + 1)} {{ 0: {arms[0]}, 1: {arms[1]}, _: {arms[2]}, }})"

    def index(self, d=0):
        return self.rng.choice([str(self.rng.randrange(41)), f"({self.expr(d + 1)} % 40)", f"q3(({self.expr(d + 1)} % 100))", self.expr(d + 1)])

    def test(self):
        return f"{self.expr(1)} {self.rng.choice(COMPARE)} {self.expr(1)}"

    def show(self, old, pad):
        return "".join(f"{pad}o = putnum(out, o, {v}) + 1;\n" for v in self.names if v not in old)

    def scope(self, d, ind, most, seen):
        names, mutable = self.names[:], self.mutable[:]
        pad = "  " * ind
        rows = "".join(self.statement(d + 1, ind + 1) for _ in range(self.rng.randint(1, most))) + self.show(seen, pad + "  ")
        self.names, self.mutable = names, mutable
        return rows

    def statement(self, d, ind):
        rng = self.rng
        pad = "  " * ind
        c = rng.random()
        if c < .3 or not self.mutable:
            n = self.name()
            change = rng.random() < .5
            row = f"{pad}{'var' if change else 'let'} {n} = {self.expr()};\n"
            self.names.append(n)
            if change:
                self.mutable.append(n)
            return row
        if c < .5:
            return f"{pad}{rng.choice(self.mutable)} {rng.choice(['=', '+=', '-='])} {self.expr()};\n"
        if c < .72:
            return f"{pad}o = putnum(out, o, {self.expr()});\n{pad}out[o] = 10;\n{pad}o += 1;\n"
        if c < .78:
            return f"{pad}o = putnum(out, {rng.choice(['o', 'o + 3', '7', '0'])}, {self.expr()}) + 1;\n"
        if c < .8:
            return f"{pad}two[{self.index()}] = q3(({self.expr()} % 700));\n"
        if c < .84:
            size = rng.choice(["o + 1", "o", self.expr(), f"({self.expr()} % 40)", f"q3(({self.expr(1)} % 90))"])
            return f"{pad}write(1, out, {rng.choice(['0', '3', '4096'])}, {size});\n"
        if d > 1:
            return ""
        if c < .92:
            row = f"{pad}if {self.test()} {{\n" + self.scope(d, ind, 3, self.names[:]) + pad + "}"
            if rng.random() < .5:
                row += " else {\n" + self.scope(d, ind, 3, self.names[:]) + pad + "}"
            return row + "\n"
        n = self.name()
        seen = self.names[:] + [n]
        self.names.append(n)
        row = f"{pad}var {n} = 0;\n{pad}while {n} < {rng.randint(1, 4)} {{\n" + self.scope(d, ind, 4, seen) + f"{pad}  {n} += 1;\n{pad}}}\n"
        self.names.remove(n)
        return row

    def text(self):
        rows = "".join(f"    q{i} {self.DENSE[i]}\n" for i in self.used)
        return "task {\n  buf out[4096];\n  buf two[40];\n  short s {\n" + rows + "    qt #\n  }\n\n" + self.body

    def plain(self):
        body, first, buffers = self.body, "", ""
        for k in (1, 2, 3):
            if f"arg({k})" in body:
                first += f"    let y{k} = arg({k}, d{k});\n"
                buffers += f"  buf d{k}[64];\n"
                if f"parse64(arg({k}))" in body:
                    first += f"    let z{k} = parse64(d{k}, 0, y{k});\n"
                body = body.replace(f"parse64(arg({k}))", f"z{k}").replace(f"qt(arg({k}))", f"(y{k} + 0)")
        body = body.replace("proc main() {\n", "proc main() {\n" + first)
        match = re.compile(r"\(match (((?!match).)*?) \{ 0: (\w+), 1: (\w+), _: (\w+), \}\)")
        pick = ""
        while "(match" in body:
            body = match.sub(r"pick(\1, \3, \4, \5)", body)
            pick = "  proc pick(e, a, b, c) {\n    if e == 0 { return a; }\n    if e == 1 { return b; }\n    return c;\n  }\n"
        rows = "".join(f"    q{i}(a) {self.PLAIN[i]}\n" for i in self.used)
        block = "  short {\n" + rows + "  }\n\n" if rows else ""
        return "task {\n  buf out[4096];\n  buf two[40];\n" + buffers + block + pick + body
