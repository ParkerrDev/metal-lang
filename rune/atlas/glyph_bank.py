"""Pack indexed A8 glyph pages from a verified Rune font bank."""

from io import BytesIO
from struct import pack, unpack_from

from fontTools.ttLib import TTFont
from PIL import ImageFont


def glyph_bank(faces):
    fonts, maps = [], []
    at = 4
    for _ in range(4):
        size, = unpack_from("<I", faces, at)
        at += 4
        fonts.append(faces[at:at + size])
        at += size
        with TTFont(BytesIO(fonts[-1])) as face:
            maps.append(face.getBestCmap())
    # Slot zero is reserved for substitution, even for a mono font
    # without its own replacement glyph. Keep the lookup keys ordered.
    union = set().union(*maps)
    scalars = sorted(c for c in union if c >= 32 and c != 0xfffd)
    if not 1 <= len(scalars) <= 8191:
        raise ValueError("invalid glyph repertoire")
    header = pack("<4sI", b"RGA2", len(scalars)) + pack(f"<{len(scalars)}I", *scalars)
    base = len(header) + 64 * (len(scalars)+1) * 12
    records, pixels = bytearray(), bytearray()
    offsets = {}
    for index in range(4):
        sources = [(c, index if c == 0xfffd or c in maps[index] else next(i for i, cmap in enumerate(maps) if c in cmap))
                   for c in [0xfffd, *scalars]]
        for height in range(9, 25):
            pages = [ImageFont.truetype(BytesIO(raw), height, layout_engine=ImageFont.Layout.BASIC)
                     for raw in fonts]
            for scalar, source in sources:
                text = chr(scalar)
                face = pages[source]
                mask, (x, y) = face.getmask2(text, mode="L", anchor="ls")
                w, h = mask.size
                data = bytes(mask)
                if data not in offsets:
                    offsets[data] = base + len(pixels)
                    pixels.extend(data)
                records.extend(pack("<I4BI", offsets[data], w, h, x+128, y+128,
                                    round(face.getlength(text)*64)))
    if base + len(pixels) >= 48 * 1024 * 1024:
        raise ValueError("glyph bank exceeds 48 MiB")
    return mixed_bank(faces, header + records + pixels)


def shaped_face(data, height):
    """Give each glyph its own temporary scalar so ligatures need no Unicode alias."""
    from fontTools.ttLib.tables._c_m_a_p import CmapSubtable

    with TTFont(BytesIO(data), recalcTimestamp=False) as font:
        order = font.getGlyphOrder()
        if not 1 <= len(order) <= 6400:
            raise ValueError("unexpected glyph count for mixed font")
        table = CmapSubtable.newSubtable(4)
        table.platformID, table.platEncID, table.language = 3, 1, 0
        table.cmap = {0xE000 + gid: name for gid, name in enumerate(order) if gid}
        font["cmap"].tables = [table]
        stream = BytesIO()
        font.save(stream)
    stream.seek(0)
    face = ImageFont.truetype(stream, height, layout_engine=ImageFont.Layout.BASIC)
    for gid in range(len(order)):
        mask, (x, y) = face.getmask2(chr(0xE000 + gid), mode="L", anchor="ls")
        yield bytes(mask), mask.size, x, y


def mixed_bank(faces, bank):
    """Append Rune's 14 px Noto Arabic and Inter glyph masks to the scalar bank."""
    count, = unpack_from("<I", faces)
    if count != 5:
        return bank
    at = 4
    fonts = []
    for _ in range(count):
        size, = unpack_from("<I", faces, at)
        at += 4
        fonts.append(faces[at:at + size])
        at += size
    masks, records, counts = bytearray(), bytearray(), []
    for data in (fonts[4], fonts[0]):
        first = len(records)
        for mask, (w, h), x, y in shaped_face(data, 14):
            records.extend(pack("<I4B", len(bank) + len(masks), w, h, x + 128, y + 128))
            masks.extend(mask)
        counts.append((len(records) - first) // 8)
    result = bank + masks + records + pack("<4sII", b"RGM1", *counts)
    if len(result) >= 48 * 1024 * 1024:
        raise ValueError("mixed glyph bank exceeds 48 MiB")
    return result
