"""Check prose caps, table breakout and nested measures for both targets."""
from itertools import product
from pathlib import Path
from struct import pack
from subprocess import check_output, run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

DRIVER = """
  proc main() {
    var count_ = 0;
    while count_<65536 {
      var at_ = 0;
      while at_<20 {
        let got_ = read(0,record_,at_,20-at_);
        if got_==0 {
          if at_==0 { return 0; }
          fail("short measure");
        }
        at_ = at_+got_;
      }
      let text_ = from_bits32(u64(load32(record_,0)));
      let prose_ = from_bits32(u64(load32(record_,4)));
      let card_ = from_bits32(u64(load32(record_,8)));
      let inset_ = from_bits32(u64(load32(record_,12)));
      let flags_ = load32(record_,16);
      var center_ = flags_%2;
      if inset_>=f32(0) { center_ = 0; }
      let target_ = md_prose_target(text_,prose_,card_,inset_,center_);
      let cap_ = md_prose_cap(card_,prose_,flags_/2%2,center_,flags_/4%2);
      store32(record_,0,i64(to_bits(target_)));
      store32(record_,4,i64(to_bits(cap_)));
      write(1,record_,0,8);
      count_ = count_+1;
    }
    return 0;
  }
}
"""


def vectors():
    data, expected = bytearray(), bytearray()
    for text, prose, card, indent, flags in product(
            (0, 120, 416, 800, 1200), (0, 220, 480.5, 696),
            (0, 112.390625, 220, 510, 900), (-1, 0, 14, 32, 46, 128), range(8)):
        data += pack("<ffffI", text, prose, card, indent, flags)
        centered = flags & 1 and prose and indent < 0
        if indent >= 0:
            target = max(0, min(text, prose or text)-indent)
        else:
            target = min(text, max(prose, card)) if centered else text
        cap = card
        if flags & 2:
            cap = (card if flags & 4 else max(card, prose)) if centered else -1
        expected += pack("<ff", target, cap)
    return data, expected


def source():
    return "task {\n  buf record_[20];\n" + Path(__file__).with_name("prose.kn").read_text() + DRIVER


def main():
    data, expected = vectors()
    with TemporaryDirectory() as tmp:
        src = Path(tmp)/"prose.kn"
        src.write_text(source())
        for arch, runner in TARGETS:
            for flags in ([], ["--opt"]):
                binary = src.with_suffix("."+arch)
                run([ROOT/"kern-cross", "build", src, "--io", "--target", arch, *flags,
                     "-o", binary], check=True, timeout=30)
                assert check_output([*runner, binary], input=data, timeout=10) == expected
                print(arch, flags, len(data)//20, "prose and table measures matched")


if __name__ == "__main__":
    main()
