"""Convert the pinned pulldown-cmark 0.13.6 table to interval boundaries."""
from hashlib import sha256
from pathlib import Path
import re
import sys


def generate(data):
    if sha256(data).hexdigest() != "b591c2b353ba60b88661597f853b4986df87bee6b53045ab94ae562848457be4":
        raise ValueError("expected pulldown-cmark 0.13.6 src/puncttable.rs")
    source = data.decode()

    def table(name):
        rows = source.split("const " + name + ":", 1)[1].split("];", 1)[0]
        return [int(v, 0) for v in re.findall(r"^ +([0-9a-fx]+),", rows, re.M)]

    edges = set()
    for block, mask in zip(table("PUNCT_TAB"), table("PUNCT_MASKS"), strict=True):
        for bit in range(16):
            if mask & (1 << bit):
                point = block * 16 + bit
                edges ^= {point, point + 1}
    points = sorted(edges)
    lines = [line.replace("//", "#", 1) for line in source.splitlines()[:19]]
    lines.extend(["", "# pulldown-cmark 0.13.6, converted by punctuation.py"])
    for i in range(0, len(points), 256):
        lines.append(f"list md_edges{i//256} {{")
        chunk = points[i:i+256]
        for j in range(0, len(chunk), 8):
            lines.append("  " + " ".join(map(str, chunk[j:j+8])))
        lines.append("}")
    return "\n".join(lines + [""])


if __name__ == "__main__":
    Path(__file__).with_suffix(".kn").write_text(generate(Path(sys.argv[1]).read_bytes()))
