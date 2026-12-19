"""Compare fallback captures and final byte styles with native Rune."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from random import Random
import re
from struct import pack
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from .auto_data import HERE, SOURCE, groups

DIGEST = "c9b1c45d9577efc9476c773e1f42aadfa4bb9002228f6099cd780edabcd9b258"
PARTS = ("storage", "auto_storage", "lexer", "ranges", "auto_lookup", "auto_words",
         "auto_scan", "auto_quotes", "auto")


def program():
    return ((HERE/"auto_data.kn").read_text()
            + "task { buf ar[131091]; buf rf[131091]; buf md_language[64]; var md_language_n;\n"
            + "".join((HERE/f"{part}.kn").read_text() for part in PARTS)+ (HERE/"auto_replay.kn").read_text())


def samples():
    for words in groups():
        for word in words:
            yield f"{word} = obj.{word}({word});\n#{word} {word}\rfn {word}();"
    tick = chr(96)
    for text in (
        "", "a", "fn main() { let x = 42; }", "/* a /* b */ c */ /// y\n//! hello",
        "/** doc \r\n nested /* x */\r  */ X", "x"+chr(45)*2+"; "+chr(45)*2+"! doc",
        "0xff.0p+23 1e-3f64 1.e2 0b1010u8 0o72 1..=2 1e-",
        "#!/bin/sh\n#abc #1234 #1c3a4b #FF00FFFF #not-a-color",
        '#[abc(def["]"])]\n#![foo("x\\\"")] #define @property $value $call()',
        "foo!{abc} bar::<u8>() .await A_B.CamelCase.π() $π @東京 a\u0301b",
        "fn λ<\'a>(x: &'a str) { 'outer: loop { break 'outer; } }",
        "b'x' b'\\n' 'a' 'a 'x' 'abc' 'x y' 'π' '🦊' 'x::y",
        'br##"ab\\"#\ncd"## + f"\\u{abc}\\x31\\377\\U00010000" + $"abc"',
        '"""hello\nworld\\n""" '+tick+"a\\n\r\nb"+tick+" '''a\nb'''",
        "X\u037a \u037a() \uff9e() \u200c() x\u200d() \U00010401()",
        "function   call() { // 🦊\n  return a.b(); }",
        "'ab 'x' \"s\" ' tail ' escaped\\' text'", "a\x00fn\x0b\r\nb",
    ):
        for i in range(len(text)+1):
            yield text[:i]
    prefix = "let x = 1; /* nested /* inner */\n"+" line\n"*90
    for suffix in ("", "*/ fn hello", "*/ fn hello\n", "*/ fn helloworld()", "*/ fn hello\nnext",
                   "*/ fn hello\nnext", "*/ fn hello\nnext\n", "*/ fn hello\nn", "*/ fn hello\n"):
        yield prefix+suffix
    for unit in ("#[", "#["*200+"]", 'r#"" ', 'r#"', "'a \\'b "):
        yield unit*(100250//len(unit))
    yield "'"+"\\'"*50000
    yield "a+"*65536
    yield "\n"*131072
    yield "fn " + "x"*131069
    yield "fn " + "x"*131068 + "a"
    rng = Random(713491)
    atoms = ["a", "end", "fn", "_", "let", "0.1", "π", "a\u200c", "值", "🦊", "a\u0301",
             "if", " ", "\t", "\r\n", "\n", "\r", "\\", "\\u{f}", "#[", "#!", "///", "/**",
             "*/", "abc", "'", "'a", "'x'", "b'", "br#", '"', '"""', tick, "$", "@", ".", "::"]
    atoms += list("aZY0#=/*+-!|<>[]{}()~'\":;?,_$\\ ") + [chr(45)*2]
    for _ in range(4000):
        yield "".join(rng.choices(atoms, k=rng.randrange(1, 120)))
    for unit in ("a", "/*", "*/", "#[", "'a ", "'λ", "a+", "1+", "😀", "a\x00", "''", "0x1p-1 "):
        yield unit*(65536//len(unit.encode()))
    for k in (7, 8, 9, 254, 255, 256, 510, 511, 512, 513):
        yield "#["+"["*k+"x"+"]"*k+"]"
        yield "#["+"x"*k+"]"
        yield "/*"*k+"a"+"*/"*k+"b"
        yield "r"+"#"*k+'"a\nb"'+"#"*k


def cases():
    aliases = re.findall(r'\("([^"]+)", \d+\)', (SOURCE.parent/"langs.rs").read_text())
    for tag in ["", "  ", "\tTeXt ", " rs\n", *next(groups()), *aliases]:
        yield tag.upper().encode(), "let π = 'x'; // 42".encode(), False
    for i, text in enumerate(samples()):
        yield (b"auto", b"MoJo", b"unknown-language"*4, b"blood")[i%4], text.encode(), True


def expected(oracle, rows, payload, table):
    result = run([oracle], input=payload, capture_output=True, check=True, timeout=30)
    assert not result.stderr
    out = bytearray()
    at = 0
    for _, data, auto in rows:
        tokens = result.stdout[at:at+len(data)]
        at += len(data)
        assert len(tokens) == len(data)
        out += tokens if auto else bytes(len(data))
        previous = count = 0
        for capture in tokens:
            style = table[73600+capture]
            if style and style != previous:
                count += 1
            out.append(style if count <= 32768 else 0)
            previous = style
    assert at == len(result.stdout)
    return out


def compare(actual, want, rows):
    at = errors = 0
    for tag, body, _ in rows:
        for kind in ("tokens", "styles"):
            end = at+len(body)
            if actual[at:end] != want[at:end]:
                if errors < 8:
                    i = next(k for k in range(at, end) if actual[k] != want[k])
                    print(kind, tag, i-at, body[max(0, i-at-35):i-at+35], actual[i], want[i])
                errors += 1
            at = end
    assert not errors, errors


def main():
    parser = ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    rows = list(cases())
    payload = b"".join(bytes([len(tag)])+tag+pack("<I",len(body))+body for tag,body,_ in rows)
    table = (HERE/"lexer.bin").read_bytes()
    want = expected(args.oracle, rows, payload, table) if args.oracle else None
    if want is not None:
        print("native digest", sha256(want).hexdigest(), flush=True)
    with TemporaryDirectory() as temp:
        source = Path(temp)/"auto.kn"
        source.write_text(program())
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = source.with_suffix(".bin")
                run([ROOT/"kern-cross","build",source,"--io","--target",arch,*flags,
                     "-o",binary], check=True, timeout=30)
                out = run([*runner,binary],input=table+bytes(1)+payload,capture_output=True,timeout=90)
                assert not out.stderr and out.returncode == 0, (arch,len(out.stdout),out.stderr)
                assert len(out.stdout) == sum(len(data)*2 for _,data,_ in rows)
                if want is not None:
                    compare(out.stdout,want,rows)
                print(arch,flags,len(rows),"blocks",len(out.stdout)//2,"source bytes",flush=True)
                assert sha256(out.stdout).hexdigest() == DIGEST


if __name__ == "__main__":
    main()
