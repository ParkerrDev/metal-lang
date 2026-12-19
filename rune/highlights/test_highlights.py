"""Compare raw UTF-16 records with the original module for every language."""
from pathlib import Path
from random import Random
from struct import pack, unpack_from
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS
from .table import HERE, MODULE, compile_table


def samples():
    yield ""
    yield "const π = 123; // 😀\n"
    yield "def hello(x):\n    print(f'雪{x}')\n"
    yield "/*foo\n*/ <tag class=\"w\">**🌺**</tag>\n"
    yield "fn main() { let x = 0xFFF; }"
    yield "a"*256
    yield "λ\u200c变量 = \U00010401 + 0.2e-12\r\n"
    yield "#!/bin/bash\necho \"${HOME}\" | grep -E '[a-z]+'"
    yield "SELECT t.* FROM things AS t WHERE id IN (1,2);"
    yield "import './foo'; const f = <T>(x: T) => x ?? null;"
    yield "## heading\n\n**bold** [link](file.md)\n"
    yield "a\x00b\n# truncated '"
    rng = Random(19391)
    for size in [1, 7, 15, 16, 17, 31, 32, 33, 63, 64, 65, 256, 512]:
        yield "".join(rng.choice("abcXYZ019 \t\n{}[]()*+$@'\":;&|<>/\\?.,_é雪😀") for _ in range(size))


def records(data, cases):
    at = 0
    for lang, body in cases:
        size, = unpack_from("<I", data, at)
        at += 4
        assert size % 8 == 0 and at+size <= len(data), (lang, body)
        yield data[at:at+size]
        at += size
    assert at == len(data)


def main():
    table = compile_table()
    assert table == (HERE/"lexer.bin").read_bytes()
    cases = [(lang, text.encode()) for text in samples() for lang in range(1, 81)]
    payload = b"".join(pack("<BI", lang, len(body))+body for lang, body in cases)
    ref = run(["node", HERE/"oracle.cjs", MODULE], input=payload, capture_output=True,
              check=True, timeout=30)
    expected = list(records(ref.stdout, cases))
    with TemporaryDirectory() as temp:
        source = Path(temp)/"highlights.kn"
        source.write_text("task { buf ar[131080];\n" + "".join(
            (HERE/name).read_text() for name in ("storage.kn", "lexer.kn", "replay.kn")))
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = source.with_suffix("."+arch)
                run([ROOT/"kern-cross", "build", source, "--io", "--target", arch,
                     *flags, "-o", binary], check=True, timeout=30)
                out = run([*runner, binary], input=table+payload, capture_output=True, timeout=90)
                assert out.returncode == 0 and not out.stderr, (arch, out.stderr, len(out.stdout))
                for case, actual, want in zip(cases, records(out.stdout, cases), expected, strict=True):
                    assert actual == want, (arch, flags, case, actual[:80], want[:80])
                print(arch, "optimized" if flags else "direct", len(cases), "blocks",
                      sum(map(len, expected))//8, "records", flush=True)


if __name__ == "__main__":
    main()
