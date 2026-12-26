"""Freeze the fallback lexer's word lists and Unicode 17 identifier classes."""
from pathlib import Path
import os
import re
from subprocess import check_output

HERE = Path(__file__).parent
SOURCE = Path(os.environ.get("RUNE_ROOT", HERE.parents[1] / ".research/rune")) / "crates/rune-highlights/src/auto.rs"


def groups():
    src = SOURCE.read_text()
    for name, count in (("PLAIN_TAGS", 25), ("CONTROL_KEYWORDS", 34), ("BUILTIN_CONSTANTS", 13),
                        ("KEYWORDS", 144), ("BUILTIN_TYPES", 58), ("PREPROC_DIRECTIVES", 34)):
        body = src.split(f"const {name}:")[1].split("];")[0]
        words = re.findall(r'"([^"]+)"', body)
        if len(words) != count:
            raise ValueError(name)
        yield words


def chunk(name, values):
    rows = [" ".join(map(str, values[i:i+16])) for i in range(0, len(values), 16)]
    return "list "+name+" {\n  "+"\n  ".join(rows)+"\n}\n"


def listing(name, values):
    data = ""
    lookup = f"  proc {name}(i) {{\n"
    for i in range(0, len(values), 256):
        label = f"{name}_{i//256}"
        data += chunk(label, values[i:i+256])
        read = f"return {label}[i-{i}];"
        if i+256 < len(values):
            lookup += f"    if i<{i+256} {{ {read} }}\n"
        else:
            lookup += f"    {read}\n  }}\n"
    if name == "au_xid":
        lookup += f"  proc {name}_len() {{ return {len(values)}; }}\n"
    return data, lookup


def generate():
    plain, control, constants, keywords, types, directives = groups()
    scan = (SOURCE.parent/"auto/scan.rs").read_text()
    attrs = re.findall(r'"([^"]+)"', scan.split("let is_odin_attr")[1].split(");")[0])
    definitions = re.findall(r'"([^"]+)"', scan.split("let is_fn_def")[1].split(");")[0])
    assert len(attrs) == 18 and len(definitions) == 8
    vocab = {}
    for words, token in [(control, 18), (constants, 7), (keywords, 17), (types, 55)]:
        for word in words:
            vocab.setdefault(word, token)
    for word in definitions:
        assert vocab[word] == 17
        vocab[word] += 128
    for word in directives:
        vocab[word] = vocab.get(word, 0) + 256*(1 if word in attrs else 27)
    for word in plain:
        vocab[word] = vocab.get(word, 0) + 8192
    # Exhaustive search over the 256 odd multipliers of a 512-slot
    # table selected 173. Every possible miss terminates within 11 reads.
    slots, data = [0]*512, []
    for word, value in sorted(vocab.items()):
        key = word.encode("ascii")
        slot = 0
        for b in key:
            slot = (slot*173+b) % 512
        while slots[slot]:
            slot = (slot+1) % 512
        assert len(key) < 32 and len(data) < 2048
        slots[slot] = (value << 16) + (len(data) << 5) + len(key)
        data.extend(key)
    assert all(any(not slots[(pos+k) % 512] for k in range(11)) for pos in range(512))
    changes = check_output(["node", "-e", r"""
if (process.versions.unicode !== '17.0') throw Error('need Unicode 17');
let last = -1;
for (let i=0;i<=0x10ffff;i++) {
  const c=String.fromCodePoint(i);
  const flags=/\p{XID_Start}/u.test(c)?3:/\p{XID_Continue}/u.test(c)?2:0;
  if (flags!==last) { console.log(i*4+flags); last=flags; }
}
"""], text=True).split()
    tables = (listing("au_slot", slots), listing("au_vocab", data), listing("au_xid", changes))
    return ("# Rune 6310d14246e7 fallback vocabulary and Unicode 17 XID ranges.\n"
            + "".join(t[0] for t in tables), "".join(t[1] for t in tables))


if __name__ == "__main__":
    data, lookup = generate()
    (HERE/"auto_data.kn").write_text(data)
    (HERE/"auto_lookup.kn").write_text(lookup)
