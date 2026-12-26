"""Lower the pinned Highlights lexer into fixed register instructions."""
from hashlib import sha256
from pathlib import Path
import os
import re
from struct import pack, pack_into
from subprocess import check_output

HERE = Path(__file__).parent
MODULE = Path(os.environ.get("RUNE_ROOT", HERE.parents[1] / ".research/rune")) / "crates/rune-highlights/vendor/highlights.wasm"
DIGEST = "cf5fc4d83e7c1ddab19d163de096f787f87efe61504909aa469434f61ef51e2e"
OPS = """move constant get set jump true false table call indirect return select
i32.add i32.sub i32.mul i32.and i32.or i32.xor i32.shl i32.shr_u i32.shr_s i32.rotl
i32.eq i32.ne i32.eqz i32.lt_u i32.gt_u i32.le_u i32.ge_u i32.lt_s i32.gt_s i32.le_s i32.ge_s
i32.clz i32.ctz i32.popcnt i32.wrap_i64 i64.extend_i32_u
i64.and i64.or i64.xor i64.mul i64.sub i64.rotl i64.shl i64.shr_u i64.eq i64.ne i64.eqz
i32.load i32.load16_s i32.load16_u i32.load8_u i64.load v128.load
i32.store i32.store16 i32.store8 i64.store v128.store memory.copy memory.fill memory.grow memory.size
v128.and v128.or v128.xor v128.any_true i8x16.splat i8x16.bitmask i8x16.eq i8x16.ne
i8x16.ge_u i8x16.gt_s i8x16.le_u i8x16.sub unreachable""".split()


def image(data):
    stream = iter(data[8:])

    def number():
        n = 0
        for shift in range(0, 35, 7):
            b = next(stream)
            n |= (b & 127) << shift
            if b < 128:
                return n
        raise ValueError("invalid immediate")

    while next(stream) != 11:
        for _ in range(number()):
            next(stream)
    number()
    result = bytearray(65536)
    for _ in range(number()):
        assert next(stream) == 0 and next(stream) == 65
        start = number()
        assert next(stream) == 11
        size = number()
        assert start+size <= len(result)
        result[start:start+size] = bytes(next(stream) for _ in range(size))
    return result


def metadata(buf):
    """Capture fallback and language IDs from Rune's pinned source."""
    crate = MODULE.parents[1]
    langs = (crate/"src/langs.rs").read_text()
    aliases = re.findall(r'\("([^"]+)", (\d+)\)', langs)
    assert len(aliases) == 211
    at = 70700
    for name, lang in aliases:
        data = bytes([len(name), int(lang)]) + name.encode("ascii")
        buf[at:at+len(data)] = data
        at += len(data)
    assert at < 73600
    syntax = (crate.parent/"rune-kit-core/src/syntax.rs").read_text().split("const KINDS:")[1]
    mapping = dict(re.findall(r'\("([^"]+)", (?:Some\((\w+)\)|None)\)', syntax))
    kinds = "Keyword String Number Comment Type Function Property Punctuation Inserted Deleted Heading Link Operator Regex Attribute Variable Parameter".split()
    tokens = re.findall(r'"([^"]+)"', langs.split("const TOKENS:")[1].split("];")[0])
    assert len(tokens) == 73
    for index, token in enumerate(tokens):
        while token not in mapping and "." in token:
            token = token.rsplit(".", 1)[0]
        if kind := mapping.get(token):
            buf[73600+index] = 64+kinds.index(kind)


def compile_table():
    data = MODULE.read_bytes()
    if sha256(data).hexdigest() != DIGEST:
        raise ValueError("unexpected Highlights module")
    meta = check_output(["wasm-objdump", "-x", MODULE], text=True)
    types = [(args.count("i"), int(ret != "nil")) for args, ret in
             re.findall(r"type\[\d+\] \((.*?)\) -> (\w+)", meta)]
    sig = [types[int(i)] for i in re.findall(r"func\[\d+\] sig=(\d+)", meta)]
    assert len(sig) == 451 and sig[447] == (0, 0)
    buf = image(data)
    buf.extend(bytes(8192))
    for i, value in re.findall(r"global\[(\d+)\].*init i\d+=(-?\d+)", meta):
        pack_into("<Q", buf, 65536+8*int(i), int(value) % (1 << 64))
    for i, f in re.findall(r"elem\[(\d+)\] = ref.func:(\d+)", meta):
        pack_into("<I", buf, 66560+4*int(i), int(f))
    metadata(buf)
    # Unicode 17 matches the pinned identifier tables.
    ranges = check_output(["node", "-e", r"""
if (process.versions.unicode !== '17.0') throw Error('need Unicode 17');
let last = -1;
for (let i=0;i<=0x10ffff;i++) {
  const c=String.fromCodePoint(i);
  const flags=/\p{ID_Start}/u.test(c)?3:/[\p{ID_Continue}\u200c\u200d]/u.test(c)?2:0;
  if (flags!==last) { console.log(i*4+flags); last=flags; }
}
"""]).split()
    buf.extend(pack("<I", len(ranges)))
    for r in ranges:
        buf.extend(pack("<I", int(r)))

    def emit(op, d=0, src=0, cond=0, value=0):
        at = len(buf)
        buf.extend(pack("<BBBBIQ", OPS.index(op), d, src, cond, 0, value % (1 << 64)))
        return at

    def patch(at, target):
        pack_into("<Q", buf, at+8, target)

    def branch(depth, op):
        kind, base, result, start, refs = frames[-1-depth]
        copy = result and kind != "loop"
        at = emit(op, base, sp-1 if copy else 255, sp)
        if kind == "loop":
            patch(at, start)
        else:
            refs.append(at)

    frames = []
    for line in check_output(["wasm-objdump", "-d", MODULE], text=True).splitlines():
        if match := re.match(r"^\w+ func\[(\d+)\]", line):
            assert not frames
            f = int(match[1])
            sp, ret = sig[f]
            entry = 67072+8*f
            pack_into("<IBB", buf, entry, len(buf), sp, sp)
            frames.append(("function", sp, ret, len(buf), []))
            continue
        parts = line.partition("|")[2].split()
        if not parts:
            continue
        op, *args = parts
        if op.startswith("local["):
            sp = int(re.findall(r"\d+", op)[-1])+1
            buf[entry+5] = sp
            frames[0] = ("function", sp, ret, len(buf), [])
        elif op in ("block", "loop", "if"):
            refs = []
            if op == "if":
                sp -= 1
                refs.append(emit("false", 0, 255, sp))
            frames.append((op, sp, int(bool(args)), len(buf), refs))
        elif op == "else":
            _, sp, _, _, refs = frames[-1]
            skip = emit("jump", 0, 255)
            patch(refs[0], len(buf))
            refs[0] = skip
        elif op == "end":
            kind, base, result, _, refs = frames.pop()
            for at in refs:
                patch(at, len(buf))
            sp = base+result
            if not frames:
                emit("return", base if result else 0)
        elif op == "br_table":
            sp -= 1
            emit("table", sp, value=len(args)-1)
            for depth in args:
                branch(int(depth), "jump")
        elif op in ("br", "br_if"):
            sp -= int(op == "br_if")
            branch(int(args[0]), "true" if op == "br_if" else "jump")
        elif op == "return":
            emit(op, sp-1 if ret else 0)
        elif op == "call":
            target = int(args[0])
            count, result = sig[target]
            sp -= count
            emit("call", sp, value=target)
            sp += result
        elif op == "call_indirect":
            sp -= 1
            emit("indirect", sp)
        elif op == "drop":
            sp -= 1
        elif op in ("local.get", "global.get", "i32.const", "i64.const", "memory.size"):
            if op == "local.get":
                emit("move", sp, int(args[0]))
            elif op == "global.get":
                emit("get", sp, int(args[0]))
            elif op == "memory.size":
                emit(op, sp)
            else:
                emit("constant", sp, value=int(args[0]))
            sp += 1
        elif op in ("local.set", "local.tee", "global.set"):
            emit("set" if op == "global.set" else "move", int(args[0]), sp-1)
            sp -= int(op != "local.tee")
        elif ".store" in op or op in ("memory.fill", "memory.copy"):
            sp -= 3 if op.startswith("memory") else 2
            emit(op, sp, value=int(args[-1]) if ".store" in op else 0)
        elif op == "unreachable":
            emit(op)
        else:
            unary = ".load" in op or op.split(".")[-1] in (
                "grow", "eqz", "clz", "ctz", "popcnt", "wrap_i64", "extend_i32_u",
                "bitmask", "splat", "any_true")
            sp -= 2 if op == "select" else int(not unary)
            emit(op, sp-1, value=int(args[-1]) if ".load" in op else 0)
        assert 0 <= sp < 254
    assert not frames
    return buf


if __name__ == "__main__":
    table = compile_table()
    print(len(table), sha256(table).hexdigest())
    (HERE/"lexer.bin").write_bytes(table)
