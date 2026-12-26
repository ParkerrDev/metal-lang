"""Compare shortcut decisions, stroke boundaries and UTF-8 labels with Rune."""
import argparse
from itertools import product
import json
from pathlib import Path
from subprocess import run
from tempfile import TemporaryDirectory

from rune.harness import ROOT, TARGETS

HERE = Path(__file__).parent
DRIVER = """
  proc main() {
    var n=0;
    var got=1;
    while got>0 && n<len(ar) {
      got=read(0,ar,n,len(ar)-n);
      n=n+got;
    }
    var p=0;
    var dest_=0;
    while p<n {
      let end_=p+1+ar[p];
      if end_>n { fail("short shortcut test input"); }
      let strokes_=md_shortcut(p+1,end_);
      var i=0;
      while i<strokes_ {
        if i>0 { result_[dest_]=30; dest_=dest_+1; }
        var k=sc_first[i];
        while k<sc_first[i+1] {
          if k>sc_first[i] { result_[dest_]=31; dest_=dest_+1; }
          let bytes_=sc_at[k+1]-sc_at[k];
          copybytes(result_,dest_,sc_labels,sc_at[k],bytes_);
          dest_=dest_+bytes_;
          k=k+1;
        }
        i=i+1;
      }
      result_[dest_]=0;
      dest_=dest_+1;
      p=end_;
    }
    write(1,result_,0,dest_);
    return 0;
  }
}
"""


def fixed():
    yield "⌘⇧K", [["⌘", "⇧", "K"]]
    yield "Ctrl+K Ctrl+C", [["CTRL", "K"], ["CTRL", "C"]]
    yield "⌘ Page Up", [["⌘", "PAGE UP"]]
    yield "Ctrl-+", [["CTRL", "+"]]
    yield "Cmd+ArrowDown", [["CMD", "↓"]]
    yield "Ctrl+Backslash", [["CTRL", chr(92)]]
    yield "Ctrl Shift P", [["CTRL", "SHIFT", "P"]]
    yield "Alt+f24", [["ALT", "F24"]]
    yield "⌃⇧ ⌥⌘", [["⌃", "⇧"], ["⌥", "⌘"]]
    yield "Page\u2009Down", [["PAGE DOWN"]]
    for key in ("Esc", "Backspace", "PgUp", "PgDn", "Page Up", "Page Down", "Caps Lock"):
        yield key, [[key.upper()]]
    for s in ("", "a", "Shift", "Option A", "Option+1", "Ctrl++", "Alt+F25", "Ctrl+f01",
              "Ctrl+Control+a", "⌘⇧K › Composer", "x"*49, "Ctrl+é", "F12", "⌘⌘", "Ctrl+\tA",
              "Shift++", "⌘  ", "Tab", "⌘K ⌘S ⌘P ⌘C", "Cmd+K\nCmd+J", "⌘K Esc", "→"):
        yield s, None


def corpus():
    yield from (raw for raw, _ in fixed())
    glyphs = "⌃⌥⇧⌘⏎↩↵⌫⌦⎋⇥⇤⇪⇞⇟⌤⌧⏏←→↑↓↖↘␣"
    mods = "Ctrl Control Alt Opt Option Shift Cmd Command Super Meta Win Hyper".split()
    mods += [m.upper() for m in mods]+list(glyphs[:4])+["ctrl", "mod", "AltGr", "CTRLx"]
    keys = ("esc escape tab enter return space spacebar backspace bksp delete del insert ins home "
            "end pgup pgdn pageup pagedown capslock up arrowup down arrowdown left arrowleft right "
            "arrowright pause break prtsc printscreen menu contextmenu plus minus equal equals "
            "comma period slash backslash backquote backtick").split()
    keys += ["Page Up", "Page Down", "Caps Lock", "F01", "f+1", "F0", "F99", "⌫", "字", "🚀"]
    keys += [f"{f}{n}" for f in "fF" for n in range(27)]
    for key in keys + list(glyphs) + [chr(i) for i in range(128)]:
        yield key
        for prefix in ("Ctrl+", "⌘", "Option-", "⇧+"):
            yield prefix+key
    for a,b,sep in product(mods, mods, ("+", "-", " ")):
        yield sep.join((a,b,"k"))
    for a,b,sep in product(glyphs[:4], glyphs[:4], ("", "+", "-", " ")):
        yield a+sep+b
        yield a+sep+b+"-K"
    for a,b in product(("Ctrl", "Option", "⌘", "Control", "Ctrl+K", "Esc", "⌘⇧", "⌘X"), keys):
        yield a+" "+b
    for ws in (" ", "   ", "\t", "\r", "\n", "\v", "\f", "\u0085", "\xa0", "\u1680",
               "\u2007", "\u200a", "\u2028", "\u2029", "\u202f", "\u205f", "\u3000"):
        for a,b in (("Page","Down"), ("Ctrl+Caps","Lock"), ("⌘","K"), ("⌘S","⌘A"), ("","Esc")):
            yield a+ws+b
    for n in range(35,52):
        yield "Ctrl"+" "*n+"C"
    for words in product(("⌘A", "Ctrl+Shift+F12", "Esc", "⌘⇧", "Alt", "Ctrl", "a", "⬆"), repeat=3):
        yield " ".join(words)


def reference(oracle):
    cases = list(dict.fromkeys(corpus()))
    data = "".join(json.dumps(x, ensure_ascii=False)+"\n" for x in cases).encode()
    out = run([oracle], input=data, capture_output=True, check=True, timeout=15)
    return list(zip(cases, map(json.loads, out.stdout.splitlines()), strict=True))


def check(binary, cases):
    for start in range(0,len(cases),512):
        batch = cases[start:start+512]
        encoded = [s.encode() for s,_ in batch]
        data = b"".join(bytes([len(s)])+s for s in encoded)
        result = run(binary, input=data, capture_output=True, check=True, timeout=15)
        rows = result.stdout.split(b"\0")
        assert rows.pop() == b""
        for raw, (key, expected) in zip(rows, batch, strict=True):
            actual = [s.split(chr(31)) for s in raw.decode().split(chr(30))] if raw else None
            assert actual == expected, (key,actual,expected)


def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--oracle", type=Path)
    args = parser.parse_args()
    cases = list(fixed())
    if args.oracle:
        cases.extend(reference(args.oracle))
    with TemporaryDirectory() as d:
        source = Path(d)/"shortcuts.kn"
        source.write_text("task { buf ar[65536]; buf result_[131072];\n" +
                          (HERE/"shortcuts_storage.kn").read_text() +
                          (HERE/"shortcuts.kn").read_text()+DRIVER)
        for arch, runner in TARGETS:
            binary = source.with_suffix("."+arch)
            run([ROOT/"kern-cross","build",source,"--target",arch,"--io","-o",binary],
                check=True, timeout=30)
            check([*runner,binary], cases)
            print(arch,len(cases),"shortcuts,",sum(bool(v) for _,v in cases),"accepted")


if __name__ == "__main__":
    main()
