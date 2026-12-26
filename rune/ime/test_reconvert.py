"""Check TextEdit.ime_text, Ime::Select and platform UTF-16 offsets."""
from argparse import ArgumentParser
from hashlib import sha256
from pathlib import Path
from struct import pack
from subprocess import run
import sys
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from rune.harness import ROOT, TARGETS
from rune.word.cases import samples

DIGEST = {
    17: "1fcf6d425a6a055b91e556c5a1f2dd83318202bb0a30db4bccd02dca0cfa62b3",
    18: "3a1bbfd2f83dff6488af750575db7637d93a9eeb77cb26f4cdd3cb9674465443",
}
DRIVER = """
include "rune/word/data.kn"
RULES
CHAR_LAYOUT
task {
  buf gb_text[131072];
  buf wd_text[2048];
  buf wd_chars: WordChar[2049];
  buf ime_feed[28];
  buf header[20];
  buf result[32];
  LOOKUP
  include "rune/word/decode.kn"
  SEGMENTS
  CONT
  include "rune/ime/reconvert.kn"
  proc next_case() {
    var i = 0;
    while i < 20 {
      let n = read(0,header,i,20-i);
      if n == 0 {
        if i > 0 { fail("short header"); }
        return 0;
      }
      i = i+n;
    }
    let size_ = load32(header,0);
    i = 0;
    while i < size_ {
      let n = read(0,gb_text,i,size_-i);
      if n == 0 { fail("short document"); }
      i = i+n;
    }
    return 1;
  }
  proc main() {
    while next_case() == 1 {
      let n = load32(header,0);
      let a = ime_clamp(n,load32(header,4));
      let b = ime_clamp(n,load32(header,8));
      var lo = a;
      var hi = b;
      if b < a { lo = b; hi = a; }
      let ok = ime_reconvert(n,lo,hi,VERSION,load32(header,12),load32(header,16));
      store32(result,0,ok);
      if ok == 1 { copybytes(result,4,ime_feed,0,28); } else {
        var p = 4;
        while p < 32 { result[p] = 0; p = p+1; }
      }
      write(1,result,0,32);
    }
    return 0;
  }
}
"""


def cases():
    for complex_text in (False, True):
        for data, a, b, _ in samples(complex_text):
            yield data, a, b, 0, 0
    for text in ("x🙂y\n漢字\r\n猫", "🙂"*1025, "語"*2500, "a"*131072):
        data = text.encode()
        for a in (0, 1, 2, 1023, 1024, 1025, len(data)//2, len(data), 0xffffffff):
            for b in (a, 0, len(data)):
                yield data, a, b, 0, 0
    yield b"secret", 0, 4, 1, 0
    yield b"marked", 2, 2, 0, 1


def capture(tmp, arch, runner, version, wire):
    source = tmp / "driver.kn"
    # Standalone tasks reject unreachable procedures. Include only the
    # shared UTF-8 and word helpers used by reconversion.
    lookup = (HERE.parent/"word/lookup.kn").read_text()
    head, tail = lookup.split("  proc wd_state_at", 1)
    rules = (HERE.parent/"word/rules.kn").read_text().split("fn wd_split")[0]
    layout = (HERE.parent/"word/layout.kn").read_text().splitlines()[0]
    code = DRIVER.replace("LOOKUP", head+"  proc wd_count"+tail.split("  proc wd_count", 1)[1])
    code = code.replace("RULES", rules).replace("CHAR_LAYOUT", layout)
    native = (HERE.parent/"word/native.kn").read_text().split("  proc wd_index(")[0]
    segments = (HERE.parent/"word/select.kn").read_text().split("  proc wd_select")[0]
    code = code.replace("SEGMENTS", native + segments)
    code = code.replace("CONT", (HERE/"window.kn").read_text().split("  proc ime_split")[0])
    source.write_text(code.replace("VERSION", str(version)))
    exe = tmp / arch
    run([ROOT/"kern-cross", "build", source, "--include", ROOT, "--io", "--target",
         arch, "-o", exe], check=True, timeout=30)
    return run([*runner, exe], input=wire, capture_output=True, check=True, timeout=45).stdout


def payload(rows):
    return b"".join(pack("<5I", len(data), a, b, s, c)+data for data, a, b, s, c in rows)


def rust(tmp, library, wire, count):
    exe = tmp / "oracle"
    deps = library.parent if library.parent.name == "deps" else library.parent / "deps"
    run(["rustc", "+stable", "--edition=2024", HERE/"reconvert.rs", "--extern",
         f"rune_edit={library}", "-L", f"dependency={deps}", "-o", exe],
        check=True, timeout=90)
    return run([exe], input=pack("<I", count)+wire, check=True, capture_output=True,
               timeout=45).stdout


def test_reconvert(libraries=None):
    rows = list(cases())
    wire = payload(rows)
    with TemporaryDirectory() as tmp:
        for version, digest in DIGEST.items():
            library = (libraries or {}).get(version)
            reference = rust(Path(tmp), library, wire, len(rows)) if library else None
            for arch, runner in TARGETS:
                result = capture(Path(tmp), arch, runner, version, wire)
                if reference is not None and result != reference:
                    for i, case in enumerate(rows):
                        part = slice(32*i, 32*i+32)
                        if result[part] != reference[part]:
                            raise AssertionError((arch, version, i, case[0][:80], case[1:],
                                                  result[part].hex(), reference[part].hex()))
                    raise AssertionError("unexpected oracle record count")
                assert len(result) == 32*len(rows) and sha256(result).hexdigest() == digest
                print(arch, version, len(rows), "Rune reconversion ranges passed")


if __name__ == "__main__":
    parser = ArgumentParser()
    for v in DIGEST:
        parser.add_argument(f"--rune-edit-{v}", type=Path, help="pinned rune_edit rlib")
    args = parser.parse_args()
    test_reconvert({v: getattr(args, f"rune_edit_{v}") for v in DIGEST})
