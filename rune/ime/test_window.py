"""Check bounded IME context and scalar walks using both native backends."""
from hashlib import sha256
from pathlib import Path
import sys
from struct import pack, iter_unpack
from subprocess import run
from tempfile import TemporaryDirectory

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE.parents[1]))
from rune.harness import ROOT, TARGETS, programs

# Rune 30b9bd6 TextEdit.ime_text_window, one "start length" pair per line.
BOUNDS = "a280171a73f04a524def6c861f2790b199d668034422bcb404ccdb3a3722adaf"
DRIVER = """
task {
  buf gb_text[131072];
  buf packet[32];
include "rune/ime/window.kn"
  proc read_case() {
    var at = 0;
    while at < 32 {
      let n = read(0,packet,at,32-at);
      if n == 0 {
        if at != 0 { fail("short case"); }
        return 0;
      }
      at = at+n;
    }
    let size_ = load32(packet,0);
    at = 0;
    while at < size_ {
      let n = read(0,gb_text,at,size_-at);
      if n == 0 { fail("short text"); }
      at = at+n;
    }
    return 1;
  }
  proc main() {
    while read_case() == 1 {
      let n = load32(packet,0);
      let a = load32(packet,4);
      let b = load32(packet,8);
      let budget = load32(packet,12);
      let start = ime_window(n,a,b,load32(packet,16)-1,budget,load32(packet,20),load32(packet,24));
      var end = -1;
      if start >= 0 { end = ime_window_end(n,b,start,budget); }
      let p = ime_walk(0,n,a,load32(packet,28)-131072);
      store32(packet,0,start+1);
      store32(packet,4,end+1);
      store32(packet,8,p+1);
      write(1,packet,0,12);
    }
    return 0;
  }
}
"""


def samples():
    yield "", 0, 0, 4096, -1, 0, 0, 0
    yield "ab\r\ncd", 3, 5, 2, -1, 0, 0, -2
    yield "😀"*2000, 4000, 4000, 4096, 2001, 0, 0, 999
    yield "x"*4096, 4096, 4096, 4096, 2049, 0, 0, 1
    for text in ("😀aé日\r\n"*6000, "a"*6144, "abc\r\n"*1200):
        data = text.encode()
        for i in range(0, len(data), 337):
            a = i
            while a and data[a] & 192 == 128:
                a -= 1
            for prev in (-1, max(0, a-1536)):
                yield text, a, a, 4096, prev, 0, 0, i%37-18
    for text in ("aé日🍃\r\n", "x\n", "😀\ra\r\n"):
        stops = [len(text[:i].encode()) for i in range(len(text)+1)]
        for a in stops:
            for b in stops:
                if a <= b:
                    for budget in range(16):
                        yield text, a, b, budget, 0, 0, 0, budget-8
    for secure, composing in ((1, 0), (0, 1)):
        yield "secret", 0, 0, 4096, -1, secure, composing, 0


def run_cases(folder, arch, runner, cases):
    source = folder/"driver.kn"
    source.write_text((HERE/"origin.kn").read_text()+DRIVER)
    exe = folder/arch
    run([ROOT/"kern-cross", "build", source, "--include", ROOT, "--io", "--target", arch,
         "-o", exe], check=True, timeout=30)
    wire = bytearray()
    for text, a, b, budget, prev, secure, composing, delta in cases:
        raw = text.encode()
        wire.extend(pack("<8I", len(raw), a, b, budget, prev+1, secure, composing, delta+131072))
        wire.extend(raw)
    data = run([*runner, exe], input=wire, capture_output=True, check=True, timeout=30).stdout
    return [(x-1, y-1, z-1) for x, y, z in iter_unpack("<3I", data)]


def test_window():
    main = b"\nfn main(n,a,b,budget,p,e) = ime_origin(n,a,b,budget,p,e)\n"
    for program in programs(HERE/"origin.kn", main=main):
        program.check("ime_origin", [((6000,3584,3584,4096,0,4096), 0),
                                     ((6000,3585,3585,4096,0,4096), 1537)])
    cases = list(samples())
    with TemporaryDirectory() as name:
        for arch, runner in TARGETS:
            results = run_cases(Path(name), arch, runner, cases)
            bounds = "".join(f"{start} {end-start}\n" for start, end, _ in results)
            assert sha256(bounds.encode()).hexdigest() == BOUNDS
            for case, (start, end, walk) in zip(cases, results, strict=True):
                text, a, b, budget, prev, secure, composing, delta = case
                data = text.encode()
                i = len(data[:a].decode())+delta
                assert walk == (len(text[:i].encode()) if 0 <= i <= len(text) else -1)
                if secure or composing or b-a > budget:
                    assert (start, end) == (-1, -1)
                else:
                    assert 0 <= start <= a <= b <= end <= len(data) and end-start <= budget
                    assert data[start:end].decode().encode() == data[start:end]
                    if budget == 4096:
                        assert all(data[max(0,p-1):p+1] != b"\r\n" for p in (start, end))
            print(arch, len(results), "IME windows and scalar walks passed")


if __name__ == "__main__":
    test_window()
