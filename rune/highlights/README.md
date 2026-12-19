# Syntax highlighting

Metal Lang runs the 80 named lexers and the automatic fallback lexer from
Rune revision 6310d14246e7. The application needs one generated file, lexer.bin.
It uses no WebAssembly runtime. The generator requires a checkout of Rune
at .research/rune, WABT with wasm-objdump and Node with Unicode 17 tables.

## Integration

Include auto_data.kn before the task. Declare the UTF-8 source buffer ar,
the byte style buffer rf, md_language and md_language_n. Include storage.kn
and auto_storage.kn among the globals. Include the procedures in this order.

    lexer.kn
    ranges.kn
    auto_lookup.kn
    auto_words.kn
    auto_scan.kn
    auto_quotes.kn
    auto.kn

Load lexer.bin into hl_table once and require hl_checked() to return 1
before use. The checksum detects a missing or mismatched build asset.
Only use the packaged table.

Set md_language_n to the byte length of the tag in md_language. Call
au_language() to trim ASCII whitespace and resolve the tag. The 211 aliases
select named lexers, zero means plain, and 81 selects the fallback. Empty
tags and 25 explicit non-code tags remain plain. The fallback recognizes
identifiers using Unicode 17 XID tables, distinguishes character literals
from labels and lifetimes, and carries nested comments and quoted strings
across CR, LF and CRLF line endings.

Initialize the style bytes for the display copy to the regular code face.
For a nonzero language call hl_prepare(lang, start, n) on a complete UTF-8
prefix. On success, call hl_syntax(start, n) with the same source. It writes
only colored bytes in rf and returns the number of merged ranges. The
desktop uses face IDs 64 through 80 for these colors.

One source and its token results are retained. An automatic scan can
continue at the previous end when a new line arrives. Edits restart at
the last saved line boundary with a matching byte prefix. At most 512
checkpoints are stored, separated by at least 256 bytes. The cache holds
relative offsets, so the source can move. Keep the two calls together and
avoid mixing direct hl_run calls with this cache.

The named lexer runner limits each invocation to 32 million instructions, 512 frames,
8,192 register pairs and 2 MiB of linear memory. It accepts fewer than
131,072 source bytes. The fallback accepts up to 131,072 bytes. The desktop Markdown limit is 65,536 bytes. A failed
run leaves the code plain. The range pass stops after 32,768 merged spans.
Rune's budgeted editor sessions, incremental named lexers and full theme
contrast calculation remain open.

## Regeneration and replay

From the compiler root, run the following commands.

    python3 -B rune/highlights/auto_data.py
    python3 -B rune/highlights/table.py
    python3 -B -m rune.highlights.test_highlights
    python3 -B -m rune.highlights.test_ranges
    python3 -B -m rune.highlights.test_auto
    python3 -B -m rune.highlights.test_auto_edits

The table.py command only accepts the pinned SHA-256 in table.py. It translates
structured jumps to byte offsets and resolves operand stack positions into
frame-relative slots. The first 64 KiB hold the initial memory image. The
next 8 KiB hold globals, indirect targets, function records, aliases and
capture colors. A sorted Unicode identifier table precedes the instruction
stream. Each 16-byte instruction holds the operation, destination, source,
condition, four reserved bytes and a little-endian 64-bit immediate.
A change to the table requires reviewing the storage size and checksum.

The first replay regenerates the table in memory and compares raw records
with direct execution of the original module. The second checks the native
Rune range digest across all aliases, including multibyte text and maximum
desktop inputs. Its optional oracle reads a byte-length-prefixed tag and
a u32-length-prefixed source, then writes one token ID per UTF-8 byte.
The test maps token IDs to the same palette before comparing.

The fallback replay checks raw token IDs and mapped styles. Its optional
oracle must resolve names with Lang::from_name_or_auto and accept inputs
through 128 KiB. The edits replay checks retained results against a cold
scan and verifies reuse across append, edit, truncation and lexer changes.

The table is a translation of @pierre/highlights 0.2.0, distributed under
[Apache 2.0](LICENSE.md). Language aliases and capture names come from
rune-highlights. Color categories come from rune-kit-core. See the
[Rune license](../LICENSE).
