"""Compare growing and edited fallback blocks with a cold scan at every step."""
from pathlib import Path
from random import Random
from struct import pack, unpack_from
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from .test_auto import HERE, program


def changes():
    lines = ["fn go() {", "/* outer /* nested */", "doc line", "*/",
             'let s = r##"open', 'close"##;', '"""one', "π + 😀", 'two"""', "}"]
    text = ""
    for line in lines*25:
        text += ("\n" if text else "") + line
        yield b"auto", text, "append"
    yield b"auto", text, "same"
    yield b"auto", text[:-5]+"λ", "edit"
    yield b"auto", text[:-5]+"🦊", "edit"
    yield b"auto", text, "edit"
    yield b"rs", text, "switch"
    yield b"blood", text, "switch"
    text = "a"*300
    yield b"mojo", text, "reset"
    yield b"mojo", text+"\nnew", "append"
    yield b"auto", text+"more()", "reset"
    rng = Random(33113)
    text = "\r\n".join(lines*25)
    for _ in range(300):
        start = rng.randrange(len(text)+1)
        end = start+rng.randrange(0, 20)
        text = text[:start]+rng.choice(lines+["\r", "\n", "\r\n", "/*", "*/", ""])+text[end:]
        yield b"auto", text, "random"


def main():
    rows = [(tag, text.encode(), label) for tag,text,label in changes()]
    assert max(len(data) for _,data,_ in rows) < 65536
    table = (HERE/"lexer.bin").read_bytes()
    payload = b"".join(bytes([len(tag)])+tag+pack("<I",len(data))+data for tag,data,_ in rows)
    with TemporaryDirectory() as temp:
        path = Path(temp)/"changes.kn"
        for arch, runner in TARGETS:
            outputs = []
            path.write_text(program())
            binary = path.with_suffix(".bin")
            run([ROOT/"kern-cross","build",path,"--target",arch,"--io","--opt","-o",binary],
                    check=True,timeout=30)
            for mode in (1, 2):
                result = run([*runner,binary],input=table+bytes([mode])+payload,capture_output=True,check=True,timeout=90)
                assert not result.stderr
                outputs.append(result.stdout)
            warm, cold = outputs
            pos = old = reused = total = 0
            for _, data, label in rows:
                end = pos+len(data)*2
                assert warm[pos:end] == cold[pos:end], (arch, label, pos, data[:40])
                skip, = unpack_from("<I",warm,end)
                assert unpack_from("<I",cold,end) == (0,)
                assert 0 <= skip <= len(data)
                if label in ("append", "same"):
                    assert skip == old, (arch, label, skip, old)
                if label == "edit":
                    assert skip >= 256
                if label in ("switch", "reset"):
                    assert skip == 0
                pos = end+4
                old = len(data)
                total += old
                reused += skip
            assert pos == len(warm) == len(cold)
            print(arch, len(rows), "frames", reused, "of", total, "source bytes reused")


if __name__ == "__main__":
    main()
