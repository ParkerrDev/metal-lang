"""Translate the compiler for dense short blocks to assembly. End users only need the checked-in result.

src/dense holds the compiler in a small part of Python: integers, global arrays made by words(n)
and octets(n), functions, while and if. The same files run under Python for tests. Here every
function becomes x86-64 code with 64-bit integers, and each array access checks its index.
"""
import argparse
import ast
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
SOURCES = [ROOT / "src/dense" / f"{name}.py" for name in ("front", "ranges", "alloc", "improve", "gen")]
TARGET = ROOT / "src/dense.inc"
ARGS = "rdi rsi rdx rcx r8 r9 r10 r11 rax".split()
HOMES = "rbx rbp r12 r13 r14 r15".split()
JUMPS = {"Eq": ("e", "ne"), "NotEq": ("ne", "e"), "Lt": ("l", "ge"), "LtE": ("le", "g"), "Gt": ("g", "le"), "GtE": ("ge", "l")}
SWAPPED = {"Eq": "Eq", "NotEq": "NotEq", "Lt": "Gt", "LtE": "GtE", "Gt": "Lt", "GtE": "LtE"}
PLAIN = {"Add": "add", "Sub": "sub", "BitAnd": "and", "BitOr": "or", "BitXor": "xor", "Mult": "imul"}
# Offsets that only the assembler knows.
LINKED = ("RT_START", "RT_LANE", "RT_FOLD")


def short(v):
    return -(2**31) <= v < 2**31


class Program:
    def __init__(self, texts):
        self.constants, self.scalars, self.arrays, self.functions = {}, {}, {}, []
        self.strings, self.out, self.labels = {}, [], 0
        modules = [ast.parse(text) for text in texts]
        written = {name for m in modules for n in ast.walk(m) if isinstance(n, ast.Global) for name in n.names}
        for n in (n for m in modules for n in m.body):
            if isinstance(n, ast.FunctionDef):
                self.functions.append(n)
            elif isinstance(n, ast.Assign):
                (target,) = n.targets
                self.declare(target.id, n.value, target.id in written)
            elif not (isinstance(n, ast.Expr) and isinstance(n.value, ast.Constant)):
                raise SyntaxError(f"line {n.lineno}: {ast.unparse(n)[:60]}")
        self.arity = {f.name: len(f.args.args) for f in self.functions}

    def declare(self, name, value, written):
        if name in self.constants or name in self.scalars or name in self.arrays:
            raise SyntaxError(f"{name} is declared twice")
        if isinstance(value, ast.Call) and value.func.id in ("words", "octets"):
            self.arrays[name] = (8 if value.func.id == "words" else 1, self.known(value.args[0]))
        elif isinstance(value, ast.Constant) and isinstance(value.value, str):
            self.strings[name] = value.value
        elif written:
            self.scalars[name] = self.known(value)
        else:
            self.constants[name] = self.known(value)

    def known(self, n):
        """The value of a constant expression, or None."""
        if isinstance(n, ast.Constant) and isinstance(n.value, int):
            return int(n.value)
        if isinstance(n, ast.Name):
            return self.constants.get(n.id)
        if isinstance(n, ast.UnaryOp) and isinstance(n.op, (ast.USub, ast.Invert)):
            v = self.known(n.operand)
            return None if v is None else -v if isinstance(n.op, ast.USub) else ~v
        if isinstance(n, ast.BinOp):
            a, b = self.known(n.left), self.known(n.right)
            if a is None or b is None:
                return None
            return {"Add": lambda: a + b, "Sub": lambda: a - b, "Mult": lambda: a * b, "FloorDiv": lambda: a // b, "Mod": lambda: a % b,
                    "LShift": lambda: a << b, "RShift": lambda: a >> b, "BitOr": lambda: a | b, "BitAnd": lambda: a & b, "BitXor": lambda: a ^ b}[type(n.op).__name__]()
        return None

    def label(self):
        self.labels += 1
        return f".Ldn{self.labels}"

    def text(self):
        body = []
        for f in self.functions:
            body += Function(self, f).lines
        head = [".data", ".balign 8"]
        head += [f"dv_{k}: .quad {v}" for k, v in self.scalars.items()]
        head += [".bss", ".balign 16"]
        head += [f"da_{k}: .skip {size * count}" for k, (size, count) in self.arrays.items()]
        head += [".section .rodata"]
        for k, v in self.strings.items():
            head += [f'dn_text_{k}: .asciz "{v}"']
        return "\n".join(head + [".text"] + body) + "\n"

    def message(self, text):
        for k, v in self.strings.items():
            if v == text:
                return k
        k = f"m{len(self.strings)}"
        self.strings[k] = text
        return k


class Function:
    def __init__(self, program, node):
        self.p, self.lines, self.depth, self.loops = program, [], 0, []
        self.outer = {name for n in ast.walk(node) if isinstance(n, ast.Global) for name in n.names}
        names = [a.arg for a in node.args.args]
        weight = dict.fromkeys(names, 1)
        self.weigh(node.body, 1, weight)
        locals_ = [n for n in weight if n not in self.outer]
        for name in locals_:
            if name in program.arrays or name in program.scalars or name in program.constants:
                raise SyntaxError(f"{node.name}: {name} hides a global")
        order = sorted(locals_, key=lambda n: -weight[n])
        self.home = {}
        for i, name in enumerate(order):
            self.home[name] = HOMES[i] if i < len(HOMES) else i - len(HOMES)
        self.saved = HOMES[: min(len(order), len(HOMES))]
        self.slots = max(0, len(order) - len(HOMES))
        self.end = program.label()
        self.put(f"dn_{node.name}:", "cmp rsp,[dense_floor]", "jb dense_deep", *[f"push {r}" for r in self.saved])
        if self.slots:
            self.put(f"sub rsp,{8 * self.slots}")
        for name, r in zip(names, ARGS):
            self.put(f"mov {self.place(name)},{r}")
        self.block(node.body)
        self.put(f"{self.end}:")
        if self.slots:
            self.put(f"add rsp,{8 * self.slots}")
        self.put(*[f"pop {r}" for r in reversed(self.saved)], "ret")
        assert self.depth == 0

    def weigh(self, nodes, w, out):
        for n in nodes:
            inner = w * 8 if isinstance(n, ast.While) else w
            if isinstance(n, ast.Name):
                if isinstance(n.ctx, ast.Store) or n.id in out:
                    out[n.id] = out.get(n.id, 0) + w
                continue
            self.weigh(ast.iter_child_nodes(n), inner, out)

    def put(self, *lines):
        self.lines += lines

    def push(self, r="rax"):
        self.put(f"push {r}")
        self.depth += 1

    def pop(self, r):
        self.put(f"pop {r}")
        self.depth -= 1

    def place(self, name):
        h = self.home[name]
        return h if isinstance(h, str) else f"qword ptr [rsp+{8 * (h + self.depth)}]"

    # ---- operands
    def simple(self, n):
        """An operand that needs no code: a number, a local or a global scalar."""
        v = self.p.known(n)
        if v is not None:
            return str(v) if short(v) else None
        if isinstance(n, ast.Name):
            if n.id in self.home:
                return self.place(n.id)
            if n.id in self.p.scalars:
                return f"qword ptr [dv_{n.id}]"
            if n.id in LINKED:
                return f"offset {n.id}"
            raise SyntaxError(f"unknown name {n.id}")
        return None

    def calls(self, n):
        return any(isinstance(x, ast.Call) for x in ast.walk(n))

    def steady(self, n, other):
        """The operand n keeps its value while other is computed."""
        return self.simple(n) is not None and not (isinstance(n, ast.Name) and n.id in self.p.scalars and self.calls(other))

    def load(self, n, r="rax"):
        """A simple operand or number in register r."""
        v = self.p.known(n)
        if v is not None:
            e = "e" + r[1:] if r[1] in "abcds" and r[1:] in ("ax", "bx", "cx", "dx", "si", "di", "bp") else r + "d"
            if v == 0:
                self.put(f"xor {e},{e}")
            elif 0 < v < 2**32:
                self.put(f"mov {e},{v}")
            elif short(v):
                self.put(f"mov {r},{v}")
            else:
                self.put(f"movabs {r},{v}")
            return True
        s = self.simple(n)
        if s is None:
            return False
        if s != r:
            self.put(f"mov {r},{s}")
        return True

    def number(self, n):
        return self.p.known(n) is not None

    # ---- expressions
    def value(self, n):
        """The value of n in rax. rcx and rdx are lost."""
        if self.load(n):
            return
        kind = type(n).__name__
        getattr(self, "do_" + kind)(n)

    def do_BinOp(self, n):
        op, a, b = type(n.op).__name__, n.left, n.right
        if op in ("LShift", "RShift"):
            return self.shifted(op, a, b)
        if op in ("FloorDiv", "Mod"):
            return self.divided(op, a, b)
        word = PLAIN[op]
        if op != "Sub" and self.simple(a) is not None and self.simple(b) is None and not self.number(b) and self.steady(a, b):
            a, b = b, a
        self.pair(a, b)
        self.put(f"{word} rax,{self.right}")

    def pair(self, a, b):
        """a in rax and b in an operand named by self.right."""
        s = self.simple(b)
        if s is not None:
            self.value(a)
            self.right = self.simple(b)
            return
        if self.number(b):
            self.value(a)
            self.load(b, "rcx")
        elif self.steady(a, b) or self.number(a):
            self.value(b)
            self.put("mov rcx,rax")
            self.load(a)
        else:
            self.value(a)
            self.push()
            self.value(b)
            self.put("mov rcx,rax")
            self.pop("rax")
        self.right = "rcx"

    def shifted(self, op, a, b):
        word = "shl" if op == "LShift" else "sar"
        v = self.p.known(b)
        if v is not None:
            self.value(a)
            self.put(f"{word} rax,{v}")
            return
        self.pair(a, b)
        if self.right != "rcx":
            self.put(f"mov rcx,{self.right}")
        self.put(f"{word} rax,cl")

    def divided(self, op, a, b):
        # Both operands are nonnegative, so rounding down and to zero agree.
        v = self.p.known(b)
        if v is not None and v > 0 and not v & (v - 1):
            self.value(a)
            self.put(f"shr rax,{v.bit_length() - 1}" if op == "FloorDiv" else f"and rax,{v - 1}")
            return
        self.pair(a, b)
        if self.right != "rcx":
            self.put(f"mov rcx,{self.right}")
        self.put("cqo", "idiv rcx")
        if op == "Mod":
            self.put("mov rax,rdx")

    def do_UnaryOp(self, n):
        if isinstance(n.op, ast.Not):
            return self.truth(n)
        self.value(n.operand)
        self.put("neg rax" if isinstance(n.op, ast.USub) else "not rax")

    def do_Compare(self, n):
        self.truth(n)

    def truth(self, n):
        code = self.compare(n) if isinstance(n, ast.Compare) else None
        if code:
            self.put(f"set{code[0]} al", "movzx eax,al")
            return
        no, end = self.p.label(), self.p.label()
        self.jump(n, no, False)
        self.put("mov eax,1", f"jmp {end}", f"{no}:", "xor eax,eax", f"{end}:")

    def do_BoolOp(self, n):
        end = self.p.label()
        for x in n.values[:-1]:
            self.value(x)
            self.put("test rax,rax", f"{'jz' if isinstance(n.op, ast.And) else 'jnz'} {end}")
        self.value(n.values[-1])
        self.put(f"{end}:")

    def do_IfExp(self, n):
        no, end = self.p.label(), self.p.label()
        self.jump(n.test, no, False)
        self.value(n.body)
        self.put(f"jmp {end}", f"{no}:")
        self.value(n.orelse)
        self.put(f"{end}:")

    def do_Subscript(self, n):
        size, count = self.p.arrays[n.value.id]
        at = self.index(n)
        self.put(f"mov rax,[da_{n.value.id}{at}]" if size == 8 else f"movzx eax,byte ptr [da_{n.value.id}{at}]")

    def index(self, n, keep=False):
        """The checked index of an array access as an address suffix. With keep, rax survives."""
        size, count = self.p.arrays[n.value.id]
        v = self.p.known(n.slice)
        if v is not None:
            if not 0 <= v < count:
                raise SyntaxError(f"{n.value.id}[{v}]")
            return f"+{v * size}"
        s = self.simple(n.slice)
        r = s if s in HOMES else "rcx"
        if s is not None and r == "rcx":
            self.put(f"mov rcx,{s}")
        elif s is None:
            if keep:
                self.push()
            self.value(n.slice)
            self.put("mov rcx,rax")
            if keep:
                self.pop("rax")
        self.put(f"cmp {r},{count}", "jae dense_bounds")
        return f"+{r}*{size}" if size > 1 else f"+{r}"

    def do_Call(self, n):
        name, args = n.func.id, n.args
        if name == "stop":
            self.put(f"mov edi,offset dn_text_{self.p.message(args[0].value)}", "jmp dense_stop")
            return
        if name == "wrap":
            return self.value(args[0])
        if name in ("asr", "shl", "mul64"):
            return self.value(ast.BinOp(args[0], {"asr": ast.RShift, "shl": ast.LShift, "mul64": ast.Mult}[name](), args[1]))
        if name not in ("satadd", "satmul", "quot", "place_support") and self.p.arity.get(name) != len(args):
            raise SyntaxError(f"call of {name} with {len(args)} arguments")
        later = []
        for i, a in enumerate(args):
            rest = ast.Tuple(args[i + 1 :], ast.Load())
            if self.number(a) or self.steady(a, rest):
                later.append((i, a))
            else:
                self.value(a)
                self.push()
                later.append((i, None))
        for i, a in reversed(later):
            if a is None:
                self.pop(ARGS[i])
        for i, a in later:
            if a is not None:
                self.load(a, ARGS[i])
        self.put(f"call dn_{name}")

    # ---- conditions
    def compare(self, n):
        """Compare and return the condition codes for true and false."""
        (op,), a, (b,) = n.ops, n.left, n.comparators
        op = type(op).__name__
        if self.simple(a) is not None and not self.number(a) and self.simple(b) is not None:
            x, y = self.simple(a), self.simple(b)
            if x not in HOMES and not (y in HOMES or self.number(b)):
                self.put(f"mov rax,{x}")
                x = "rax"
            self.put(f"test {x},{x}" if y == "0" and x in HOMES else f"cmp {x},{y}")
            return JUMPS[op]
        if self.simple(b) is None and self.simple(a) is not None and self.steady(a, b):
            a, b, op = b, a, SWAPPED[op]
        self.pair(a, b)
        self.put("test rax,rax" if self.right == "0" else f"cmp rax,{self.right}")
        return JUMPS[op]

    def jump(self, n, to, sense):
        """Go to label to if the truth of n is sense."""
        if isinstance(n, ast.UnaryOp) and isinstance(n.op, ast.Not):
            return self.jump(n.operand, to, not sense)
        if isinstance(n, ast.BoolOp):
            if isinstance(n.op, ast.And) != sense:
                for x in n.values:
                    self.jump(x, to, sense)
                return
            over = self.p.label()
            for x in n.values[:-1]:
                self.jump(x, over, not sense)
            self.jump(n.values[-1], to, sense)
            self.put(f"{over}:")
            return
        if isinstance(n, ast.Compare):
            self.put(f"j{self.compare(n)[0 if sense else 1]} {to}")
            return
        self.value(n)
        self.put("test rax,rax", f"{'jnz' if sense else 'jz'} {to}")

    # ---- statements
    def block(self, nodes):
        for n in nodes:
            getattr(self, "st_" + type(n).__name__)(n)

    def st_Global(self, n):
        pass

    def st_Expr(self, n):
        if isinstance(n.value, ast.Constant):
            return
        self.value(n.value)

    def st_Return(self, n):
        if n.value is not None:
            self.value(n.value)
        self.put(f"jmp {self.end}")

    def st_If(self, n):
        no = self.p.label()
        self.jump(n.test, no, False)
        self.block(n.body)
        if n.orelse:
            end = self.p.label()
            self.put(f"jmp {end}", f"{no}:")
            self.block(n.orelse)
            self.put(f"{end}:")
        else:
            self.put(f"{no}:")

    def st_While(self, n):
        top, test, end = self.p.label(), self.p.label(), self.p.label()
        self.put(f"jmp {test}", f"{top}:")
        self.loops.append((test, end))
        self.block(n.body)
        self.loops.pop()
        self.put(f"{test}:")
        self.jump(n.test, top, True)
        self.put(f"{end}:")

    def st_Break(self, n):
        self.put(f"jmp {self.loops[-1][1]}")

    def st_Continue(self, n):
        self.put(f"jmp {self.loops[-1][0]}")

    def st_Assign(self, n):
        (t,) = n.targets
        v = self.p.known(n.value)
        if isinstance(t, ast.Subscript):
            size, _ = self.p.arrays[t.value.id]
            if v is not None and short(v):
                at = self.index(t)
                self.put(f"mov {'qword' if size == 8 else 'byte'} ptr [da_{t.value.id}{at}],{v}")
                return
            self.value(n.value)
            at = self.index(t, keep=True)
            self.put(f"mov [da_{t.value.id}{at}],{'rax' if size == 8 else 'al'}")
            return
        place = self.place(t.id) if t.id in self.home else f"qword ptr [dv_{t.id}]"
        if v is not None and short(v):
            if place in HOMES:
                self.load(n.value, place)
            else:
                self.put(f"mov {place},{v}")
            return
        s = self.simple(n.value)
        if place in HOMES and s is not None:
            self.put(f"mov {place},{s}")
            return
        self.value(n.value)
        place = self.place(t.id) if t.id in self.home else place
        self.put(f"mov {place},rax")

    def st_AugAssign(self, n):
        t, op = n.target, type(n.op).__name__
        s = self.simple(n.value)
        if isinstance(t, ast.Name) and op in PLAIN and op != "Mult" and (s is not None or not self.calls(n.value)):
            if s is None or not (s in HOMES or self.number(n.value) or self.home.get(t.id) in HOMES):
                self.value(n.value)
                s = "rax"
            place = self.place(t.id) if t.id in self.home else f"qword ptr [dv_{t.id}]"
            self.put(f"{PLAIN[op]} {place},{s}")
            return
        if isinstance(t, ast.Subscript) and op in PLAIN and op != "Mult" and not self.calls(n.value) and not self.calls(t):
            size, _ = self.p.arrays[t.value.id]
            if self.number(n.value) and s is not None:
                at = self.index(t)
                self.put(f"{PLAIN[op]} {'qword' if size == 8 else 'byte'} ptr [da_{t.value.id}{at}],{s}")
                return
            self.value(n.value)
            at = self.index(t, keep=True)
            self.put(f"{PLAIN[op]} [da_{t.value.id}{at}],{'rax' if size == 8 else 'al'}")
            return
        if isinstance(t, ast.Subscript) and self.calls(t):
            raise SyntaxError(f"line {n.lineno}: a call inside the target of an update")
        load = ast.Name(t.id, ast.Load()) if isinstance(t, ast.Name) else ast.Subscript(t.value, t.slice, ast.Load())
        self.st_Assign(ast.Assign([t], ast.BinOp(load, n.op, n.value)))


def build():
    program = Program([p.read_text() for p in SOURCES])
    lines = program.text().splitlines()
    out, row = ["# Written by tools/dense.py from src/dense. Do not edit."], ""
    for x in lines:
        if x.startswith((".", "dn_", "dv_", "da_")) or len(row) + len(x) > 110:
            if row:
                out.append(row)
            row = ""
        if x.startswith((".", "dn_", "dv_", "da_")):
            out.append(x)
        else:
            row = f"{row}; {x}" if row else f"    {x}"
    return "\n".join([*out, row]) + "\n"


def main():
    cli = argparse.ArgumentParser(description=__doc__)
    cli.add_argument("--check", action="store_true", help="fail if the checked-in file is out of date")
    text = build()
    if cli.parse_args().check:
        if TARGET.read_text() != text:
            raise SystemExit("src/dense.inc is out of date: run python3 tools/dense.py")
        return
    TARGET.write_text(text)


if __name__ == "__main__":
    main()
