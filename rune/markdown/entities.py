"""Encode the pinned HTML character references in a sorted ASCII table."""
from hashlib import sha256
from pathlib import Path
import re
import sys


def entries(data):
    if sha256(data).hexdigest() != "1602f3c4d22c0b0e3a4a08467a50bf9d0c27aadf2e5661b15a2cda20da0895a9":
        raise ValueError("expected pulldown-cmark 0.13.6 src/entities.rs")
    pairs = re.findall(r'\(b"(\w+)", "([^"]+)"\)', data.decode())
    assert len(pairs) == 2125 and pairs == sorted(pairs)
    for name, raw in pairs:
        codes = re.findall(r'\\u\{([A-F0-9]+)\}', raw)
        assert 1 <= len(codes) <= 2 and len(name) <= 31
        yield name, "".join(chr(int(code, 16)) for code in codes)


def generate(data):
    lines = [line.replace("//", "#", 1) for line in data.decode().splitlines()[:19]]
    lines += ["", "# pulldown-cmark 0.13.6, converted by entities.py", "  proc md_entity_data() {",
              "    var n=0;"]
    packed = "".join(name+"="+value.encode().hex()+";" for name, value in entries(data))
    assert len(packed) <= 32768
    for i in range(0, len(packed), 192):
        lines.append(f'    n=put(md_names,n,"{packed[i:i+192]}");')
    return "\n".join(lines + ["    return n;", "  }", ""])


if __name__ == "__main__":
    Path(__file__).with_suffix(".kn").write_text(generate(Path(sys.argv[1]).read_bytes()))
