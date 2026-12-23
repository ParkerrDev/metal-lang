"""Reference parser and interpreter for dense short procedures. It shares nothing with the compiler."""
import re

TOKEN = re.compile(r"\s*(?:(\d+)|([A-Za-z_][A-Za-z_0-9]*)|(\.\.=|\.\.|\+\+|--|\+=|-=|\*=|/=|%=|==|!=|<=|>=|&&|\|\||[-+*/%<>=!?:;(){}\[\].,#]))")
WORDS = {"if", "else", "while", "for", "return", "count", "sum", "max", "min", "any", "all", "by", "abs"}
REDUCE = {"count", "sum", "max", "min", "any", "all"}
BIG = 2**63 - 1


class Trap(Exception):
    """The compiled program must stop with status 2."""


class Slow(Exception):
    """More steps than a test should spend."""


def check(v):
    if not -BIG - 1 <= v <= BIG:
        raise Trap("overflow")
    return v


def lex(text):
    out, at = [], 0
    text = text.rstrip()
    while at < len(text):
        m = TOKEN.match(text, at)
        if not m:
            raise SyntaxError(text[at:])
        gap = text[at:m.end()][:1].isspace()
        kind = "num" if m.group(1) else "name" if m.group(2) else "op"
        out.append((kind, m.group(1) or m.group(2) or m.group(3), gap))
        at = m.end()
    out.append(("end", "", True))
    return out


class Parser:
    def __init__(self, line):
        name, _, rest = line.partition(" ")
        self.t, self.i, self.name = lex(rest), 0, name
        self.text = any(v in ("s", "#") for _, v, _ in self.t)
        self.table = any(v == "t" for _, v, _ in self.t)
        self.last, self.open, self.result = None, 0, None
        self.regs = [] if self.text else ["a"]

    def peek(self, k=0):
        return self.t[min(self.i + k, len(self.t) - 1)][1]

    def kind(self, k=0):
        return self.t[min(self.i + k, len(self.t) - 1)][0]

    def take(self, want=None):
        v = self.t[self.i][1]
        if want is not None and v != want:
            raise SyntaxError((self.name, want, v, self.i))
        self.i += 1
        return v

    def reg(self, name):
        if not (len(name) == 1 and name.islower()) or name in "st":
            raise SyntaxError((self.name, "register", name))
        if name not in self.regs:
            free = next(c for c in "abcdefghijklmnopqruvwxyz" if c not in self.regs)
            if name != free:
                raise SyntaxError((self.name, "lowest free register is", free, name))
            self.regs.append(name)
        return name

    # Expressions, weakest first: ?: || && == != < sums products unary postfix
    def expr(self):
        c = self.either()
        if self.peek() == "?":
            self.take()
            a = self.expr()
            self.take(":")
            b = self.expr()
            return ("cond", c, a, b)
        return c

    def either(self):
        e = self.both()
        while self.peek() == "||":
            self.take()
            e = ("or", e, self.both())
        return e

    def both(self):
        e = self.compare()
        while self.peek() == "&&":
            self.take()
            e = ("and", e, self.compare())
        return e

    def compare(self):
        e = self.total()
        while self.peek() in ("==", "!=", "<", "<=", ">", ">="):
            op = self.take()
            e = ("cmp", op, e, self.total())
        return e

    def total(self):
        e = self.product()
        while self.peek() in ("+", "-"):
            op = self.take()
            e = ("bin", op, e, self.product())
        return e

    def product(self):
        e = self.unary()
        while self.peek() in ("*", "/", "%"):
            op = self.take()
            e = ("bin", op, e, self.unary())
        return e

    def unary(self):
        if self.peek() == "-":
            self.take()
            e = self.unary()
            return ("num", -e[1]) if e[0] == "num" else ("neg", e)
        if self.peek() == "!":
            self.take()
            return ("not", self.unary())
        return self.atom()

    def index(self):
        if self.peek() == ".":
            self.take()
            return ("num", int(self.take())) if self.kind() == "num" else ("reg", self.reg(self.take()))
        self.take("[")
        e = self.expr()
        self.take("]")
        return e

    def atom(self):
        k, v = self.kind(), self.peek()
        if k == "num":
            return ("num", int(self.take()))
        if v == "(":
            self.take()
            e = self.expr()
            self.take(")")
            return e
        if v == "#":
            self.take()
            return ("len",)
        if v == "abs":
            self.take()
            self.take("(")
            e = self.expr()
            self.take(")")
            return ("abs", e)
        if v in REDUCE:
            return self.reduction()
        if v in ("s", "t"):
            self.take()
            return ("byte" if v == "s" else "tab", self.index())
        return ("reg", self.reg(self.take()))

    # Loop headers: x=e, x=s, x=lo..hi, x=lo..=hi, each with an optional `by n`.
    def header(self):
        name, item = self.reg(self.take()), None
        if self.peek() == ",":
            self.take()
            item = self.reg(self.take())
        self.take("=")
        if self.peek() == "s" and self.peek(1) not in (".", "["):
            self.take()
            return ("both", name, item) if item else ("bytes", name)
        lo, hi, more = ("num", 0), self.total(), 0
        if self.peek() in ("..", "..="):
            more = self.take() == "..="
            lo, hi = hi, self.total()
        step = 1
        if self.peek() == "by":
            self.take()
            step = int(self.take())
        return ("range", name, lo, hi, more, step)

    def reduction(self):
        kind = self.take()
        return ("red", kind, self.chain(kind))

    def chain(self, kind):
        """A reduction body: more headers and filters, then `:` statements and a value."""
        head = self.header()
        return ("loop", head, self.links(kind))

    def links(self, kind):
        if self.peek() == "for":
            self.take()
            return [("for", self.header(), self.links(kind))]
        if self.peek() == "if":
            self.take()
            c = self.expr()
            return [("if", c, self.links(kind), [])]
        self.take(":")
        rows = self.rows()
        if self.result is None:
            raise SyntaxError((self.name, "a reduction body ends in a value"))
        rows.append(("fold", kind, self.result))
        self.result = None
        return rows

    def rows(self, colon=True):
        out = []
        self.open += colon
        # A bare expression is the value of the innermost reduction or of the
        # procedure, so it ends every body that is open inside that.
        while self.result is None and self.kind() != "end" and self.peek() not in ("}", "else", ")"):
            if self.peek() == ";":
                if self.open: break
                self.take()
                continue
            x = self.statement()
            if x[0] == "expr": self.result = x[1]
            else: out.append(x)
        self.open -= colon
        return out

    def body(self):
        if self.peek() == ":":
            self.take()
            rows = self.rows()
            if self.result is None and self.peek() == ";":
                self.take()
            return rows
        if self.peek() == "{":
            self.take()
            held, self.open = self.open, 0
            rows = self.rows(False)
            self.open = held
            self.take("}")
            return rows
        return [self.statement()]

    def statement(self):
        v = self.peek()
        if v == "return":
            self.take()
            return ("return", self.expr())
        if v == "while":
            self.take()
            c = self.expr()
            return ("while", c, self.body())
        if v == "for":
            self.take()
            h = self.header()
            return ("for", h, self.body())
        if v == "if":
            self.take()
            c = self.expr()
            then = self.body()
            other = []
            if self.peek() == "else":
                self.take()
                other = self.body()
            return ("if", c, then, other)
        if v == "t":
            save = self.i
            self.take()
            at = self.index()
            op = self.peek()
            if op in ("=", "+=", "-=", "*=", "/=", "%=", "++", "--") or self.kind() == "name" and op in ("max", "min") and self.peek(1) == "=":
                return self.update(("tab", at))
            self.i = save
        elif len(v) == 1 and v.islower() and (self.peek(1) in ("=", "+=", "-=", "*=", "/=", "%=", "++", "--") or self.peek(1) in ("max", "min") and self.peek(2) == "="):
            return self.update(None)
        return ("expr", self.expr())

    def update(self, place):
        name = None
        if place is None:
            name = self.reg(self.take())
        op = self.take()
        if op in ("max", "min"):
            self.take("=")
            value = self.expr()
        elif op in ("++", "--"):
            op, value = op[0], ("num", 1)
        elif op == "=":
            # a=b=1 assigns from the right.
            if place is None and len(self.peek()) == 1 and self.peek().islower() and self.peek() not in "st" and self.peek(1) == "=":
                chain = [name]
                while len(self.peek()) == 1 and self.peek().islower() and self.peek(1) == "=":
                    chain.append(self.reg(self.take()))
                    self.take("=")
                value = self.expr()
                regs = [self.reg(n) for n in chain]
                self.last = regs[0]
                return ("chain", regs, value)
            op, value = "", self.expr()
        else:
            op, value = op[0], self.expr()
        if place is None:
            place = ("reg", name)
            self.last = name
        return ("set", place, op, value)

    def parse(self):
        rows = self.rows(False)
        if self.kind() != "end":
            raise SyntaxError((self.name, "left over", self.t[self.i:]))
        if self.result is not None:
            rows.append(("return", self.result))
        elif not (rows and rows[-1][0] == "return"):
            rows.append(("return", ("reg", self.last)))
        return rows


class Return(Exception):
    pass


class Machine:
    def __init__(self, line):
        p = Parser(line)
        self.rows, self.text, self.regs = p.parse(), p.text, p.regs

    def run(self, arg):
        """The result for one argument given as bytes."""
        self.r = dict.fromkeys(self.regs, 0)
        self.t = [0] * 257
        if self.text:
            self.s = arg
        else:
            self.r["a"] = int(arg)
        self.steps = 0
        try:
            self.block(self.rows)
        except Return as e:
            return e.args[0]
        except StopIteration:
            pass
        raise Trap("no result")

    def at(self, a, i):
        if not 0 <= i < len(a):
            raise Trap("range")
        return a[i]

    def ev(self, e):
        k = e[0]
        if k == "num": return e[1]
        if k == "reg": return self.r[e[1]]
        if k == "len": return len(self.s)
        if k == "byte": return self.at(self.s, self.ev(e[1]))
        if k == "tab": return self.at(self.t, self.ev(e[1]))
        if k == "neg": return check(-self.ev(e[1]))
        if k == "abs": return check(abs(self.ev(e[1])))
        if k == "not": return int(not self.ev(e[1]))
        if k == "and": return int(bool(self.ev(e[1])) and bool(self.ev(e[2])))
        if k == "or": return int(bool(self.ev(e[1])) or bool(self.ev(e[2])))
        if k == "cond": return self.ev(e[2]) if self.ev(e[1]) else self.ev(e[3])
        if k == "cmp":
            a, b = self.ev(e[2]), self.ev(e[3])
            return int({"==": a == b, "!=": a != b, "<": a < b, "<=": a <= b, ">": a > b, ">=": a >= b}[e[1]])
        if k == "bin": return self.arith(e[1], self.ev(e[2]), self.ev(e[3]))
        if k == "red":
            saved = getattr(self, "acc", None)
            self.acc = {"min": BIG, "all": 1}.get(e[1], 0)
            try:
                self.loop(e[2][1], e[2][2])
            except StopIteration:
                pass
            v, self.acc = self.acc, saved
            return v
        raise ValueError(e)

    def arith(self, op, a, b):
        if op == "+": return check(a + b)
        if op == "-": return check(a - b)
        if op == "*": return check(a * b)
        if b == 0: raise Trap("zero")
        q = abs(a) // abs(b) * (1 if (a < 0) == (b < 0) else -1)
        check(q)
        return q if op == "/" else a - q * b

    def loop(self, h, body):
        if h[0] == "bytes":
            for c in self.s:
                self.r[h[1]] = c
                self.block(body)
            return
        if h[0] == "both":
            for i, c in enumerate(self.s):
                self.r[h[1]], self.r[h[2]] = i, c
                self.block(body)
            return
        _, name, lo, hi, more, step = h
        i, n = self.ev(lo), self.ev(hi) + more
        while i < n:
            self.r[name] = i
            self.block(body)
            if self.r[name] != i: raise ValueError("a counted loop's register is read only")
            i += step

    def block(self, rows):
        for x in rows:
            self.steps += 1
            if self.steps > 30000:
                raise Slow
            k = x[0]
            if k == "set":
                _, place, op, value = x
                if place[0] == "reg":
                    v = self.ev(value)
                    old = self.r[place[1]]
                    self.r[place[1]] = v if not op else max(old, v) if op == "max" else min(old, v) if op == "min" else self.arith(op, old, v)
                else:
                    i = self.ev(place[1])
                    v = self.ev(value)
                    old = self.at(self.t, i)
                    self.t[i] = v if not op else max(old, v) if op == "max" else min(old, v) if op == "min" else self.arith(op, old, v)
            elif k == "chain":
                v = self.ev(x[2])
                for n in x[1]: self.r[n] = v
            elif k == "if": self.block(x[2] if self.ev(x[1]) else x[3])
            elif k == "while":
                while self.ev(x[1]):
                    self.block(x[2])
            elif k == "for": self.loop(x[1], x[2])
            elif k == "return": raise Return(self.ev(x[1]))
            elif k == "fold":
                kind, v = x[1], self.ev(x[2])
                if kind == "count": self.acc += bool(v)
                elif kind == "sum": self.acc = check(self.acc + v)
                elif kind == "max": self.acc = max(self.acc, v)
                elif kind == "min": self.acc = min(self.acc, v)
                elif kind == "any" and v: self.acc = 1; raise StopIteration
                elif kind == "all" and not v: self.acc = 0; raise StopIteration
            else: raise ValueError(x)
