# Markdown blocks

Include `close.kn` and `list_layout.kn` before the task. Declare a byte
buffer named `ar` and include `storage.kn`, `list_storage.kn`, `table_storage.kn`
and `quote_storage.kn` with its globals. Include the procedures in order, starting with `run.kn`, `display.kn`, then
`blocks.kn`, `html_tag.kn`, `html.kn`, `lists.kn`, `tables.kn`, `quotes.kn`, `rows.kn` and `document.kn`.
Call `md_next(p, end)` while `p < end` with offsets inside that buffer.
Use its return value as the next cursor. Read the result before the next call.

| md_kind | Meaning of [md_start, md_stop) |
| --- | --- |
| 0 | Empty range |
| 1 | Paragraph without its last line ending |
| 2 | Literal body between fences, including its last line ending if present |
| 3 | Heading content without markers. `md_level` gives its level from 1 through 6 |
| 4 | Thematic break starting at the first marker |
| 5 | List with `md_count` rows in `md_items` |
| 6 | A quote segment at `md_quote_depth`, with its original markers |
| 7 | A table including its delimiter and body rows |
| 8 | A raw HTML block from the opening angle bracket through its final line ending |

The source stays intact. Remove up to `md_indent` leading spaces from each
code line for display. Both backticks and tildes work. A closer needs the
same marker, at least the opening width and only spaces after it, matching
pulldown-cmark 0.13.6. A partial block extends to the input end. Rescan
when new bytes arrive. For prose, lists, quote markers and table rows,
`md_eol(p, end)` stops at CR, LF or the end of input.
`md_after_line(e, end)` consumes CRLF as a unit and skips a lone CR or LF.
Neither routine rewrites the source.

The pinned parser scans a fence's opening info string and literal code
lines through LF. A lone CR inside literal code stays in the body.
A closing fence can end at CR, LF, CRLF or the end of input. Quote
scanning and copying use the same rules so a literal greater-than sign
inside code survives both passes.

## Fence language and streaming state

The optional [fence reader](fence.kn) uses the inline escape, entity and
Unicode scalar readers. Include [its storage](fence_storage.kn) in the task
and `fence.kn` after `references.kn` and `entity.kn`. Pass validated UTF-8
documents of up to 65,536 bytes. Read the result before advancing the
scanner or leaving a projected quote.

For a code block call `md_fence_info(md_opener,md_start,md_stop)`.
For list row `i` with block 7, pass `md_item_opener[i]`,
`md_items[i].start` and `md_items[i].stop`. The opener is a signed
one-based byte position. Positive means the parser consumed a closing
fence. Negative means it reached the container boundary or input end.
Zero gives a closed plain block with no language, including indented code.
The per-row positions live separately to preserve the 32-byte list format.

The return value is 0 for plain code, 1 for diff or patch and 2 for
Mermaid. Matching ignores ASCII case. The first `md_language_n` bytes of
`md_language` preserve the spelling of the decoded word up to a comma or
Unicode whitespace. Rune checks closure separately from block boundaries.
For example, a last line of three backticks followed by a tab can set
`md_closed` to 1 while remaining part of the literal body. The reader
classifies blocks. It does not render diagrams or apply syntax highlighting.

For a diff, include [diff.kn](diff.kn) after the fence reader.
`md_diff_rows(start,stop)` counts rows in the raw code body, excluding
one terminal line ending and retaining one row for an empty body.
Pass each displayed line without indentation from its enclosing block or
a line ending to `md_diff_line(s,e)`. It returns 0 for context, 1 for
headers, 2 for additions and 3 for removals. A three-sign file header
requires a following space. A bare triple sign remains a changed line.
Run `python3 -B -m rune.markdown.test_diff` to check both CPUs against
the pinned renderer's prefix rules, including every ASCII suffix at
every position in each header and a 65,536-row document.

Run `python3 -B -m rune.markdown.test_fence` from the compiler root for
15,449 documents on both CPUs with direct and optimized builds. The digest
covers the input and the ordered records from Rune's language and closure
rules with pulldown-cmark 0.13.6.

## Other block boundaries

A line of dashes below a
paragraph takes precedence over a thematic break. The optional `heading.kn`
provides neutral top and bottom margins and line heights. Four columns
of indentation start code at a block boundary. For those blocks,
`md_indent` is 4 and `md_four(p, e)` gives the first content byte or a
negative result for a short blank line. For rendering, call
`md_strip_columns(p,e,base,limit)` and prepend any positive excess of
`md_scanned_columns` over `limit` as spaces. Unconsumed tabs stay literal.
Use the two passes below for reference links.

## Raw HTML

The [block scanner](html.kn) reports all seven HTML block forms as kind 8.
Preformatted content, scripts, styles and text areas end on the line
containing the matching lowercase closing tag. Comments, processing
instructions, declarations and CDATA use their own terminators. Named
block tags and complete standalone tags end before a blank line.
Only the last form cannot interrupt a paragraph. The quote scanner
keeps greater-than signs inside raw blocks literal after stripping
the enclosing quote prefix.

Rune's default dialect skips these blocks. Do not collect reference
definitions or parse links from their contents. In prose the
[inline scanner](inline_html.kn) marks raw tags for omission while
retaining their surrounding text and styles. Code and escaped angle
brackets stay literal. Explicit angle links take precedence.

For literal HTML, set `md_html_as_text = 1` before the inline pass.
Bit 4 of the style byte marks a raw tag. The low bits still describe
its surrounding decoration. Copy contiguous marked bytes literally,
without decoding entities, escapes, math or link syntax inside the tag.
Image delimiters keep their discard value even when the alt contains HTML.
Reset the flag to zero before parsing with the default dialect.

Include [html_text_storage.kn](html_text_storage.kn) with the globals
and [html_text.kn](html_text.kn) after the block scanner to project a
literal interval. Call `md_html_copy(s,e,dest,columns,block)` with
`dest >= e`. It returns the exclusive end of the copy in `ar`. Set
`columns` to the enclosing list content column or zero. A tab crossing
that margin can expand to three spaces. Block mode (1) normalizes CR,
LF and CRLF to LF. Inline mode (0) replaces them with spaces unless
`md_hard_breaks` is 1. Trim trailing whitespace at paragraph flush.
For kind 8 preserve the initial indentation measured from
`md_html_line_start` to `md_start`. For list block 11 use `extra`.

For source mapping, call `md_html_span(p,e,columns)` while `p < e`.
The source interval `[p,md_html_end)` yields one display byte for a
line break or a byte-for-byte literal span otherwise. Resume at the
returned offset. Any `md_html_pad` spaces map to the tab immediately
before that offset. These offsets refer to the supplied buffer, which
can itself be a quote projection.

Run `python3 -B -m rune.markdown.test_html_text` from the root for
both CPU targets and build modes. Add `--oracle /path/to/pulldown-cmark`
to check the marked ranges against parser events.

## Nested quotes

For a stream of display blocks, also include `stream_storage.kn` with the
globals and `stream.kn` after `document.kn`. Call `md_begin(start, end, dest)`
once. Reserve up to `end - start` bytes at `dest`, after the source.
Each successful `md_step()` preserves `md_keep` outer quote levels from the
previous step. Close any deeper levels, open up to `md_depth` and render
the current block. Kind 0 carries an empty transition. When `md_step()`
returns zero, close any remaining quotes.

The stream returns kinds 0 through 5, 7 and 8. Quoted content uses byte ranges
in the scratch copy. The original markers remain untouched. The exclusive
scratch end is `md_dest`. A paragraph can continue on a line with fewer
markers, but a new block or blank line can close the quote. Within fenced
code, greater-than signs beyond the opening quote depth stay literal.
See [the replay driver](test_quotes.py) for a complete example.

For tasks in a reference-aware document, call
`md_task_source(md_items[k].bracket)` while the item is active and
`md_items[k].state` is nonzero. Subtract the original document start
to get the byte offset of the opening bracket. This works through
nested item quotes and expanded tabs. The quote projection and its
saved copy each reserve 256 KiB for 32-bit source positions. Only
opening brackets have meaningful entries.

## Tables

A header and delimiter must agree on the number of columns before the
128-column display limit applies. For kind 7, begin at `md_start`. Call
`md_row(p)` once per row, including the header, and use the returned offset
as the next cursor. The first call skips the delimiter. Each call replaces
the first `md_columns` entries in `md_cell_start` and `md_cell_stop` with
trimmed half-open spans. Short rows get empty spans. Read `md_align(k)` for
start (0), center (1) or end (2). Escaped pipes stay in the source for
inline processing. The caller can use `md_rows` to budget storage before
building the view. The scanner stops before a row that would require more
than 262,144 auto-filled cells across the table.

The stream also recognizes a trailing root paragraph like `| a | b |` as
a pending header, including a partial pipe-prefixed delimiter. This matches
Rune's document parser. The raw `md_next` scanner requires a full delimiter.

### Fixed-width layout

For fixed-width and scrolling views, include `width_storage.kn` with the task
globals and `widths.kn` with the procedures. Fill `md_natural` and `md_column_floor`
with finite point widths including padding. Each floor must be nonnegative
and at most its natural width. Call `md_auto_layout(count, available, full,
widest_first)` and read the first `count` values in `md_width`. Up to 128
columns fit. The input buffer formerly called `md_floor` is now
`md_column_floor` so the list walker can use its own `md_floor` in the
same task. Set `full` to 1 to distribute spare space proportionally.
When space is tight, set `widest_first` to 1 for an equal share constrained
by each column's bounds, or 0 for proportional shrinkage. If the floors
exceed the available width, the caller clips or scrolls the result.

For a known text width, call
`md_fixed_table(count, text_width, inset, full, widest_first)`.
Use the uncapped longest word plus padding as each column floor.
The solver subtracts both insets, fills `md_width` and returns the outer
width including the insets. Keep the viewport independent so a narrow
parent can scroll the result without moving its outline.
Run `python3 -B -m rune.markdown.test_widths` for both layout paths.

### Prose and table width

Include `prose.kn` inside the task. Use `md_prose_target` before the
fixed column solver. Supply the text width, prose width (zero disables
the cap), natural table width including its outline, indent and centering
flag. Use a negative indent for a top-level table. A nested table takes
the smaller available measure less the indent. Use `md_prose_cap` after
sizing to choose the maximum viewport width. Pass the final outer width,
prose width, full-width flag, top-level centering flag and fixed-width
flag. A negative result leaves the viewport uncapped. Run
`python3 -B -m rune.markdown.test_prose` to check the two targets.

### Column padding and alignment

Include `table_insets.kn` to apply Rune's `table_flush_left` and
`table_column_align` options. Call `md_table_start(column, flush, pad)`
for the logical start inset and keep the end inset at `pad`. When flush
is 1, column zero loses its start inset. Resolve the table direction
before choosing the physical edge, since a numeric header can inherit
the direction of a later row. Include both insets when measuring widths.

Use `md_table_align(marker, enabled)` before placing full-width gaps or
mirroring the logical alignment. Passing 0 for enabled forces start.
Run `python3 -B -m rune.markdown.test_table_insets` for the laws and
266 examples per target.

### Table presets

Include `table_presets.kn` for the shared parts of Rune's Markdown
`table_card` and `table_like` adapters. `md_card_flags` enables tabular
figures and full width in the compact 13-bit Markdown mask. All other
bits survive. `md_card_token(dark, slot)` selects packed sRGBA8 from the
neutral kit. Slots 0 through 5 give the frame fill, rule, body fill,
header ink, contact ring and drop shadow in order.

`md_like_outline(outline, rule)` preserves a missing outline as -1.
Otherwise it returns the new packed rule color plus one. Keep the
underlying outline while a frame covers it, so removing the frame
recovers an earlier choice to hide the outline.

Run `python3 -B -m rune.markdown.test_table_presets` for the laws and
89 examples on each architecture.

### Column rules

Include `table_rules.kn` for optional half-point vertical rules. After
placing and mirroring cells, call `md_rule_left(x, width, extra, align, rtl)`
for each column after the first. Pass the physical cell bounds in points,
the total spare space around that cell, logical alignment (0 start, 1
center, 2 end) and direction (0 LTR, 1 RTL). Only full-width widest-first
layout has spare space outside the cell. Draw at the returned x for the
entire row height under the table clip, independent of cell clipping.

### Body row hover

For subpixel overflow include `table_precision.kn` before the task
and `table_fade.kn` inside it. Use `md_scroll_left` for the physical
offset and `md_scroll_move` for wheel routing. Limit and distance use
16 fractional bits. A signed delta uses six. Only a gap greater than
half a point consumes movement in that direction. Keep the actual
gap for painting. Pass it and the configured width in 64ths of a
point to `md_table_fade`. Its low 16 bits carry the binary16 ramp
width. The next seven bits carry the origin. A width of zero disables
the fade. Run `python3 -B -m rune.markdown.test_table_precision` to
check movement, drag direction and binary16 rounding on both targets.

Use `md_scroll_drag_delta(x, press, rtl)` for a captured thumb. It
clamps the two pointer coordinates separately to signed 32-bit values
and returns the displacement in 64ths of a point toward the logical
end. Add that to the initial logical thumb position and divide by the
current travel. Keep the logical grip even when the viewport changes.

For scrolling code call `md_scroll_fade(hidden, width, edge)` with the
same 16 fractional bits for hidden distance, a binary32 width in points
and the physical clip coordinate relative to the document. Negate the
left coordinate and use the right coordinate unchanged. The ramp starts
at a binary32 location before the renderer packs its seven-bit offset.
This matters when the width is small relative to the coordinate. The
default width is 12 points for code and 24 for tables. The shared
paint converter also handles subnormal code widths.

Include `table_scroll.kn` for the original 1/64-point API. Keep the logical
distance from the reading start in 64ths of a point. Pass the overflow
width, distance, RTL flag and signed wheel delta to `md_wide_move`.
Use `md_wide_left` to convert the result to a physical left offset.
For each edge, `md_ramp_mid` bisects the inverse smoothstep over
0 to 65536. A positive result replaces the lower bound, otherwise
move the upper bound to the midpoint. A fully hidden 15 points gives
the full fade. Pass the resulting ramp fraction in 16.16 units to
`md_edge_origin` for the seven-bit offset that Rune stores per edge.
Run `python3 -B -m rune.markdown.test_table_scroll`
for the strict laws and the two executable targets.

Include `table_hover.kn` for the neutral exit animation. A body row
enters at full opacity. On exit count down from 100,000 microseconds
and call `md_hover_alpha(remaining, alpha)` with a byte alpha. The result
is a binary64 value in the same units. Round it once for a byte paint
command. The cubic follows Rune's ease-out control points (0, 0) and
(0.58, 1). Headers and dividers never enter this state.

Run `python3 -B -m rune.markdown.test_table_hover` to check all 256
alpha values at each millisecond. The file `table_hover.hex` records
101 byte opacities from an opaque red row at Rune 6310d14246e7.
Supply `--oracle PATH` to replay it against the hover runtime adapter.

### Sampling body rows

Rune 6310d14246e7 limits initial measurement of settled tables above 32
body rows. Include `sample_storage.kn` with the globals and `sample.kn`
with the procedures. Call `md_sample_begin(rows, cols, streaming, unfinished)`
for up to 65,536 body rows and 128 columns. For each nonempty cell from
`md_sample_head` to `md_sample_rows` exclusive, call
`md_sample_cell(row, column, display_bytes)` in row-major order with
zero-based indices. Pass the length of the rendered UTF-8 text. Call
`md_sample_end()` and measure the rows whose `md_selected` byte is one.
Measure the header separately.

The sample retains the first 24 body rows and up to eight more per column.
Longer cells win, with ties going to earlier rows. Streaming views measure
all settled rows and omit an unfinished final row. Clients tracking Rune
30b9bd6 can measure every settled row without sampling.

Include `table_open.kn` after `reference_document.kn` to derive the
`unfinished` argument during a document walk. Use `md_table_open(md_stop)`
for a table block. For a list item call `md_item_table(i)` first and pass
`md_items[i].stop`. Only a line feed after the last row begins settles
it. The walk follows original quote ends across compacted text so a later
line feed in the parent document also counts. A header alone never
excludes a body row.

Run `python3 -B -m rune.markdown.test_table_open` for 729 documents with
mixed line endings, nested quotes and lists. The optional `--oracle PATH`
takes an executable reading one document and returning two counts, the
streaming and document body rows used for sizing.

### Markdown line breaking

`md_wrap_mode(anywhere, scroll_wide, code, wrapped)` selects word breaks
(2), emergency cluster breaks (3), or hard lines only (4). Pass 1 for
code blocks, including Mermaid source fallback. Wrapped code always
uses mode 3. Diffs take the prose policy. Use the same mode for
measuring unmounted rows and painting mounted text.

Include `code_wrap.kn` for ordered per-owner overrides. Call
`md_wrap_begin` once per document and `md_wrap_next` for each ordinary
or Mermaid source in render order, including nested blocks. The
cursor consumes a matching ordinal once. Optional source comparisons
use normalized UTF-8 bytes. Mermaid consumes its index and returns 0.
Run `python3 -B -m rune.markdown.test_inline` to check the wrapping
specification and all 16 combinations on both processors.

### Inline shortcuts

Include `shortcuts_storage.kn` with the task declarations and
`shortcuts.kn` after the UTF-8 buffer `ar`. Call `md_shortcut(start,end)`
on the normalized code contents without pads. Supply only closed,
unlinked inline spans. A return value of zero means ordinary code.
Otherwise each stroke covers the cap indices from `sc_first[i]` up
to `sc_first[i+1]`. Slice `sc_labels` between successive `sc_at`
offsets to get each label. Consume the result before parsing again.

The parser accepts up to 48 UTF-8 bytes, three strokes and eight
distinct modifiers per stroke. For neutral layout declare
`words sc_x[27];` and include `shortcut_metrics.kn` after the parser.
Call `md_chord_width(strokes, size)` to set the half-point positions in
`sc_x` and get the total advance. Use `md_cap_width(index, size)` for each
cap. Pass the parent font size in points. Rune's neutral sizes are
17 for H1, 15 for H2, 13 for H3 through H6 and 14 for body text.
Label advances use 75% of the parent size.
Run `python3 -B -m rune.markdown.test_shortcuts` on both targets.
The optional oracle reads one JSON string per line and returns nested
label arrays or null.

### Final paragraph reveal

Include `reveal.kn` after `table_precision.kn`. The host task supplies
a 4,608-byte `md_reveal_data` buffer, `md_reveal_size`, input in `out`
and reply names in `ar`. Call `md_reveal_load` with the packet size,
then `md_reveal_lookup` with each reply's name offset and byte count.
A negative lookup means no clipping. For a matching reply whose last
leaf is a paragraph, apply `md_reveal_height` to a clipping parent.
A negative height means the cap exceeds the supported document size.
Use `md_reveal_fade` for the binary16 bottom ramp. The body line is
22.4 points and the ramp is 16.8 points for fractional counts.

### Unicode code cells

Include `cell_width.kn` before the task and `cell_scan.kn` after the
shared grapheme scanner. For a complete grapheme in `gb_text`, call
`md_cell_span(start, end, column)`. Pass byte offsets and the logical
column before the cluster. Reset the column at a hard line break.
A tab fills the remaining columns up to the next four-column stop.
Arabic joining and the font's actual ink bounds can affect the point
advance independently of the tab column count.

`md_cell_class` uses East Asian Width and Script from ICU4X 2.3.0.
The lookup uses 1,024-code-point pages with a pair of range indices
packed into each entry. The last nonzero range ends before U+40000.
`md_cell_count` resolves presentation selectors and regional pairs.
Run `python3 -B -m rune.markdown.test_cells` from the language root to
check its specification and compare all 1,114,112 width classes on
both CPUs. See [the data notice](NOTICE.cells) for attribution.

### Table direction

Use `md_inherit(own, fallback)` with 0 for neutral, 1 for LTR and 2 for
RTL. The first strong block anchors the document, falling back to the
tentative direction and then the ambient direction. Start the top-level
block cursor with the tentative direction or the document direction.
A strong block replaces the cursor for following neutral siblings.

Include [direction_rules.kn](direction_rules.kn) and use
[direction.kn](direction.kn) after the bidi property lookup, grapheme
scanner, references and inline rules. The desktop supplies displayed
UTF-8 in `ar`, one style byte per byte in `rf`, a zeroed 128-byte
`md_marks` buffer, a scratch `name` of at least eight bytes and
`link_data`. Each link record contains three little-endian 32-bit values
for start, end and URL length, eight bytes of metadata and the URL bytes.
Offsets are relative to the displayed slice.

Call `md_direction(start,end,first_link,links_end)` once per inline
slice. Supply six-bit styles with bit 7 set for math. The procedure leaves
the low six bits intact and stores 192 in the high bits at the first byte
of an isolate and 128 at subsequent bytes. It returns 0 for neutral, 1 for
left-to-right and 2 for right-to-left. The first nonzero result in the
header or body determines column order. Inspect unmounted rows too.
Apply `md_physical(alignment,table_direction)` to obtain a physical
left, center or right edge independently of the cell's text direction.

Run `python3 -B -m rune.markdown.test_direction` for strict laws and
152 class, punctuation and alignment cases on each target.

### Inline isolate marks

Use [isolate_storage.kn](isolate_storage.kn) and [isolate.kn](isolate.kn)
after identifying direction. For a valid displayed UTF-8 slice of up to
1,048,576 bytes, `md_project(start,length)` returns zero if there are no
isolates. Otherwise it writes the marked UTF-8 bytes to `md_marked` and
returns their length. It leaves the original bytes alone. Only the paint
path needs the extra text.

Before projecting another slice, call `md_mark_range(start,a,b)` for each
nonempty logical style or link range relative to this slice. Read its
half-open byte offsets in `md_mark_start` and `md_mark_end`. The position
map gives constant-time lookups even for many adjacent links. The two
buffers reserve 11 MiB plus four bytes per task.

Run `python3 -B -m rune.markdown.test_isolate` to check 609 arrangements
of one or more isolates on a seven-byte label. The digest covers every
nonempty range and the complete marked text from pinned Rune. The optional
oracle takes JSON lines of displayed text, spans, links and input ranges
and returns marked text and projected ranges.

### Estimating table row heights

Include `table_estimate.kn` in a task with the rendered UTF-8 bytes in
`ar`. Call `md_cell_lines(start, bytes, width, natural, padding, size,
anywhere)` for each cell. Widths include padding. Supply the total
horizontal padding, accounting for a flush left first column when enabled.
Unshrunk columns count explicit line feeds. In shrunk columns, Rune uses
0.52 times the font size per Unicode scalar, except that a whitespace-free
ASCII word keeps one line when wrapping anywhere is disabled.

Pass the maximum count to `md_row_estimate(lines, leading, pad_y, card,
divider, bottom)`. Leading is the resolved line height and padding is per
side. Plain rows include a half-point rule. Card rows include one point
only when the divider flag is set. Bottom is additional frame padding.
Use finite layout dimensions and 0 or 1 for each flag.

Run `python3 -B -m rune.markdown.test_table_estimate` to compare 2,048
rows against a digest of Rune 6310d142's binary32 results. Supply
`--oracle PATH` for a direct comparison against the reference runner.

### Body row paint window

Use `md_table_windowed(body_count)` to select tables over 32 body rows.
The header stays outside the window. Positions are signed distances from
the viewport top, in the same units as its height. Include the leading
divider in each body row. For the lower partition, `md_table_before(0,
bottom, view)` skips rows ending at or above the overscan start. For the
upper partition, `md_table_before(1, top, view)` accepts rows beginning
strictly before the overscan end. The default margin is two viewports.

Run `python3 -B -m rune.markdown.test_table_window` for strict laws and
864 range comparisons on each target and optimization setting. An optional
`--oracle PATH` reads lines of viewport height, offset and row heights,
and emits the first index and exclusive end of each overscan range.

### Mounted body rows

Use `md_mount_count(rows, height)` from [table_mount.kn](table_mount.kn)
to budget desktop body nodes before layout. The height is the window
height in thousandths of a point. At the default minimum row extent of
34.90625 points, five viewports fit in `4 * height / 27925` whole rows plus two
boundary slots. A pool of at least 33 preserves the paint threshold for
long tables. Keep the header separate and compute the paint window from
the actual conversation viewport. Run `python3 -B -m rune.markdown.test_table_mount`
for the laws, 81 default pool sizes, 225 padded pool sizes, 10 padding
conversions and 36 cell heights per target.

With custom padding call `md_mount_padded(rows, height, pad64)`.
Use the sum of the top and bottom body padding in 64ths of a point,
rounded down. Header padding does not affect the mounted body count.
The fixed portion of each row is the line plus its divider, or 1466/64
points. The conservative rounding keeps the pool large enough for
fractional padding. Use `md_table_pts(bits)` on binary32 padding words
to convert negative and nonfinite inputs to zero before layout.

Use `md_table_text64(lines)` for the text height in 64ths of a point.
Rune rounds once after multiplying the line count by 22.4 points.
Six lines measure 134.40625 points. Add 12 points of padding per row
and half a point between adjacent rows.

## Lists

Each list produces a flat sequence in source order, including its nested items.
The caller can walk it once without recursion. Each row has an absolute
`[start, stop)` byte range for prose, its content `column`, its `parent`
index (negative at the root), and a `group` pointing to the first sibling.
The first sibling records the final sibling index in `last`. A delimiter
change starts a new group. The original marker byte is in `marker`.
The displayed `number` is negative for bullets. Ordered groups accept up to
nine digits and advance from the first ordinal.

For ordinary items `state` is zero. Open, done and active tasks use 1, 2 and
3 respectively, and `bracket` points to the original opening bracket.
Active tasks require an unordered marker, a blank after `[~]` and content.
A lazy continuation stays in the current paragraph. Each additional block
gets a row with a zero marker. Its parent points to the owning marker,
even when a nested list separated the two blocks. Use `md_owner` to
resolve either kind of row. Only marker rows advance the ordinal.

Block zero is prose. Blocks 1 through 6 are headings. An `extra` of one
on a heading marks a setext underline. It must reach the current item's
column, with up to three more columns of indentation. A blank line or
a return to a parent prevents it from promoting the preceding paragraph.
Block 8 is a thematic break. It keeps the owning item's indentation and
does not advance the ordinal. After reference definitions are removed,
an underline without heading text becomes a break or literal prose.

Block 7 holds literal code without the opening and closing fences.
Strip up to
`column + min(extra, 4)` leading columns on each code line. Values
zero through three record the fence indentation. Four means indented
code after a blank line. Five through eight mean code that starts
on the marker line. Prepend `extra - 5` spaces for a tab split at the
fifth padding column and strip only subsequent lines.

Code ends at the first nonblank line outside the item, even
when the closing fence has yet to arrive. Definitions in code stay literal.

Block 9 is a table. The header starts a new paragraph in the item.
The delimiter and every body row must reach the item's content column.
Call `md_item_table(i)` to load the dimensions and alignments of row
`i` in `md_items`. Start at that item's `start` and call
`md_row_range(p,start,stop)` once per table row using the same item
bounds. Each table replaces the previous cell and alignment scratch.
The enclosing list range and original Markdown bytes stay intact.
Only the last root paragraph can become a pending table.

The reference pass can expose a header after removing a link definition.
It keeps one unfinished list line ahead while resolving definitions, so
a paragraph that turns into a table can return outdented prose to its
parent without rescanning every later sibling. The raw block scanner
does not resolve definitions. Use `md_ref_step` for that behavior.

Block 10 is a quote segment inside an item. The raw scanner retains the
source range. The reference pass strips list padding and quote markers
in scratch space. A quote inside an already projected list reuses the
projection. The original message stays intact. The scanner tracks list
columns on a separate stack while processing quote lines.

Read the segment depth from `md_item_depth[i]`. An `extra` of one means
that adjacent segments share their common outer frames. A blank line
between quotes starts a new frame. To visit a projected segment, call
`md_walk_begin(i)` and repeat `md_walk_next(0)` until it returns zero.
Call `md_walk_done()` even after an early exit to restore the outer list,
the projected bytes and tab widths.

| Event | Meaning |
| --- | --- |
| 1 | A child block in the usual scanner fields |
| 2 | Open a list with rows from `md_floor` up to `md_count` |
| 3 | Close the list |
| 4 | A leaf at `md_walk_index[md_walk_level]-1` |
| 5 | Enter a quote at `md_walk_row[md_walk_level]` |
| 6 | Resume the parent list after a quoted segment |

The walker holds each parent list below its child's rows. Each suspended
quote owns at least one of the 32,768 rows. A nested projection can
compact its own slice in place. One copy of the top segment and its tab
widths suffices to restore all depths. Single-line children without tab
padding reuse a contiguous slice and its known line boundary. Moving
bytes invalidates that boundary.

Block 11 records raw HTML inside a list item. The interval starts at
the opening angle bracket and includes the last physical line of the
block. A nonblank line outside the item's content column ends the block.
The marker and ordinal still belong to the list. Omit this row from
inline rendering and reference collection in the default dialect.

When a continuation omits a quote marker, the projection marks the first
nonspace byte with 5 in `md_tab_width`. Only tab bytes use values 1 to 4.
This keeps an apparent fence in the continuing paragraph. For a real
fence, measure indentation from the nearest list ancestor the line
reaches. Raw HTML and code read through LF, so a greater-than sign after
a lone CR can belong to the same literal. The stream still preserves an
unexpected prefix as prose if the projection exposes a new quote.

Tab stops repeat every four columns from the original line start. The
current quote projection records the original width at each tab offset
in a 65,536-byte buffer. A tab immediately after a quote marker supplies
one column of padding. Any leftover columns become leading spaces in
the projection. The caller's source remains unchanged.

The fixed storage holds 32,768 rows for a 65,536-byte message. A caller
with a smaller view tree can count the rows before building any nodes.

## Emphasis

Include `html_tag.kn` once before `inline_html.kn`. Add `punctuation.kn` and `emphasis_layout.kn` before the task,
`emphasis_storage.kn` among its globals and `emphasis.kn` after the inline
code procedures. Insert `entities.kn`, `entity.kn`, `folds.kn`,
`references.kn`, `inline_html.kn` and `links.kn` before
`emphasis.kn`. Call `md_emphasis(s,e,active_task)` on a UTF-8 paragraph of at most
65,536 bytes. It builds the backtick index too. Read `md_style[p-s]` for
each source byte. Values 0 through 3 represent plain, bold, italic and
bold italic. Strikethrough adds 8 to any of these values. Skip bytes marked
4. In HTML text mode handle bit 4 as described above before applying
escape and code handling. Set `active_task` to 1 only
for a bullet whose initial `[~]` was removed. Its tilde can pair with a
closing marker without striking the text. Pass 0 for all other paragraphs.

The delimiter stack retains the original length modulo three when part of
a run closes. A failed search records its lower bound separately for each
asterisk or underscore, direction and remainder. Single and double tildes
share one lower bound and pair only with runs of their own width. Longer
tilde runs stay literal inside a paragraph. Unicode punctuation and symbol ranges
come from pulldown-cmark 0.13.6. Regenerate them with
`python3 punctuation.py /path/to/pulldown-cmark-0.13.6/src/puncttable.rs`.
The generator checks the source hash first.

Run `python3 -B -m rune.markdown.test_emphasis` from the root to prove the
flanking and decoration predicates and replay 30,677 generated paragraphs
against a frozen digest plus 385 HTML cases, 37 direct cases and two invalid inputs on each CPU. Append
`--oracle /path/to/pulldown-cmark` for a per-paragraph comparison of visible
bytes and style bits with strikethrough enabled.

## Equations

Include `math_layout.kn` before the task and `math.kn` after `emphasis.kn`.
Call `md_math(s,e,active_task,0)` for the default dialect. It runs emphasis
first. When `md_math_active` is set, `md_brackets[p-s] > p` at a math
opener gives its exclusive source end. Copy that interval verbatim and
skip internal links and images. A link around a complete equation remains
active. Passing 1 as the last argument permits a letter or underscore
after a closing dollar sign. Both modes reject a digit there.

The block scanner returns kind 2 for a whole `$$x$$` paragraph or for a
nonempty body between matching lines of `$`, `$$` or `\[` and `\]`.
A blank line or code fence interrupts the search. Separate root and quote
cursors remember failed bracket searches until the next `md_begin`.
This is a literal body range. Display equations have no fence opener.
TeX rendering and nested list and quote combinations still
need comparison with Rune.

Run `python3 -B -m rune.markdown.test_math` for both CPUs. The test checks
a digest of 12,000 runs in both modes against the pinned Rune scanner
and exercises Markdown boundaries and maximum paragraph sizes separately.

## Images

After `md_emphasis(s,e,active_task)`, scan `md_image_at[p-s]` in source
order. A positive value is one plus an index into `md_images` at the
opening exclamation mark. Its negative marks the closing square bracket.
Zero means neither. The scanner stores records in closing order so inner
labels can finish first. A record's `start`, `close` and exclusive `stop`
are absolute source offsets. The alt source occupies
`[start+2,close)`. The decoded destination occupies `md_urls[url:limit]`.
The decoded title follows at `md_urls[limit:title_end]`. An absent or
empty title has `title_end == limit`. Copy both slices before scanning
another paragraph. Escapes and character references decode once. Inline
titles preserve CRLF while reference definitions normalize it to LF.
Reference images reuse the document pool without charging a clickable
link record. Image syntax and destinations have discard style 4. The
label still supports emphasis, escapes, entities, code and inline HTML.

Use `lift` only for paragraphs. An outer image with a nonempty destination
outside a link or styled span can become its own block. Keep alt text
inline in headings, table cells and styled runs. The renderer for missing
pictures uses the pinned Rune 16 by 16 glyph in [missing.kn](missing.kn)
under [Rune's license](../LICENSE). It needs no external image loader.
Rune only uses title help for a ready picture. Copy the decoded title
before scanning another paragraph. Pass the previous and current
visible node, accumulated microseconds and elapsed microseconds to
`md_picture_wait` in [picture.kn](picture.kn). Node zero clears the
timer. Changing targets starts a fresh delay. The clock saturates at
500,000 microseconds when the title becomes visible.

For a focusable image frame, `md_picture_activate` takes an event mode,
focused node, pressed node and hit node. Zero means no node. Space
(mode 5) activates focus. Release (mode 2) requires all three nodes to
match. The caller cancels pending presses when replacing the tree.

Use `md_missing_nodes(mode,amount)` from [missing_layout.kn](missing_layout.kn)
to reserve the wrapper and children for the decoded alt byte count. For
a nonempty label, mode 0 uses a glyph with a six-point gap before the text
(three nodes), mode 1 uses the text alone (two nodes) and mode 2 hides
the content (one zero-height block). An empty label always keeps one
zero-height block. Invalid modes and negative lengths return -1. The
[layout laws](missing_layout.laws.kn) cover all three modes. Nested image
layout and custom image resolvers need further comparison with Rune.

Run `python3 -B -m rune.markdown.test_images` for 3,515 paragraphs and a
13,107-image stress input on each CPU. With the oracle option used below,
the test compares source intervals, decoded targets and 153 title records
to image events in source order. The storage checks include a 65,536-byte
paragraph and twelve uses of a single 60,000-byte reference title.

## Links and character references

`md_emphasis` also returns `md_link_count` sorted, nonoverlapping records in
`md_links`. The source interval is `[start,stop)`, with the label between
`start+1` and `close` exclusive. Copy angle labels literally. Process written
labels with the usual emphasis and code rules. The delimiter stack prevents
a marker inside the label from pairing with a marker outside it. Read the
target from `md_urls[url:limit]` before processing the next paragraph.
Written and reference links expose the same title slice as images.
Angle email targets keep the address, matching Rune's parser events.

For a literal ampersand outside code, `md_entity(p,e)` returns the consumed
source length, or zero on a miss. On success, read `md_expansion_n` UTF-8
bytes from `md_expansion`. The named lookup initializes once per task.
Regenerate the 2,125 entries with
`python3 entities.py /path/to/pulldown-cmark-0.13.6/src/entities.rs`.

The optional prose scanner uses `autolink_layout.kn` before the task,
`autolink_storage.kn` with the globals and `autolink.kn` after emphasis.
For each displayed segment outside existing links and code, call
`md_bare(paragraph_start,first,end)`. It returns `end` on a miss. Otherwise
take the displayed bytes from the returned offset to `md_bare_end`.
Prepend `http://` to the target when `md_www` is one. Resume at `md_bare_end`.

For inline code URLs add `code_url_storage.kn` to the globals and include
`code_url.kn` after `autolink.kn`. Pass
the normalized body without display padding to `md_code_url(start,first,end)`.
Start with `first=start`, then resume at `md_bare_end` until the call returns
`end`. Finish each body before starting the next. The scanner remembers the
next space or closing angle bracket across calls to avoid rescanning long
runs of possible placeholders. It accepts HTTP(S) URLs, including bracketed
IPv6 hosts, and rejects placeholders and truncated URLs ending in ellipses.
Skip code inside explicit links and images. Leave block code unlinked.

For document references, add `walk_storage.kn` to the globals.
Include `reference_document.kn` after the stream
and inline procedures. Start with a validated UTF-8 document of at most
65,536 bytes. Call `md_refs_begin(room)`, then `md_begin(start,end,scratch)`
and scan with `md_ref_step(1)` until it returns zero. Rewind with the same
`md_begin` and render with `md_ref_step(0)`. Both passes skip definitions
and preserve quote transitions. Only the first pass indexes targets.
Restart the index for each document, including after a partial pass.

Full, collapsed and shortcut references share one case-folded label index.
The earliest definition wins. Regenerate the Unicode table with
`python3 folds.py` on Python with Unicode 16. The generator adds the
mappings needed by the pinned unicase 2.10.0 release.
Each clickable reference spends 20 bytes plus the decoded destination
length from `room`. A reference that exceeds the remaining budget stays
literal. Definitions store the decoded target and title once for all uses.
Titles do not add to the clickable link budget.

The inline scanner reserves 21,846 link records per paragraph. It limits
speculative destination and title scans to 64 times the input byte count.
After exhaustion, later written destinations stay literal.

Run `python3 -B -m rune.markdown.test_references` for 76 documents and
1,705 links per target, plus isolation and expansion checks. Another
123 quoted list cases check projected bytes, depth, reference scope and
source preservation. The optional oracle checks quote counts and joined
paragraphs for 90 of those cases and nested definitions in nine more.
A 65,534-byte document checks 16,380 alternating list and quote levels.
Append
`--oracle /path/to/pulldown-cmark` to compare consumed ranges and decoded
targets with version 0.13.6. For collapsed links, the comparison includes
the empty brackets consumed just beyond the parser event.

Run `python3 -B -m rune.markdown.test_links` to check the scheme predicate,
3,270 paragraphs and the maximum link count on both targets. Append
`--oracle /path/to/pulldown-cmark` for live comparisons with version 0.13.6.
Run `python3 -B -m rune.markdown.test_autolink --rune .research/rune` to
check 1,307 prose cases and 76 inline code cases, including pinned Rune
examples, on both targets with and without optimization.

## Inline code

Include `inline_layout.kn` before the task, `inline_storage.kn` with the globals and `inline.kn` after `run.kn`.
Call `md_ticks(s, e)` once for a paragraph of up to 65,536 bytes. Outside code,
when `md_escape(p, e)` returns one, copy the punctuation at `p + 1`
literally and advance two bytes. This can consume the first backtick of a
longer run. At the first remaining backtick `p` of each run,
`md_closer(s, p, e)` gives the next run of identical width or `e` for no match. Advance past the entire
closer or unmatched opener. The two scratch arrays use 262,144 bytes.
Indexing takes linear time and reuses storage between paragraphs.

Call `md_literal(start, stop, dest)` on the range inside the delimiters.
Reserve at least `stop - start` bytes after the source for the display copy.
The result is its exclusive end. CR and LF each become one space. If both
edges are spaces and the span has non-space content, one space on each side
is removed.

## Line breaks and inline code wrapping

Outside matched code spans, handle escaped punctuation before scanning for
a line ending. At its first CR or LF, call `md_break_start(line, p)` to
find the trailing blanks or unpaired backslash to remove from the display.
With that return value as `first`, emit `md_line_byte(first, p)`. Two or
more blanks or an unpaired backslash produce LF. A soft break produces a
space. Resume at `md_break_next(p, e)` to skip the complete line ending
and any spaces or tabs indenting the next line.

Use Unicode scalar values at the edges of normalized code spans.
`md_before_code(prev, first)` and `md_after_code(last, next)` return one
where Rune allows a wrap next to the nonbreaking code padding. Insert
U+200B on that side of the display padding. Keep source bytes intact.

## Checks

Run `PYTHONPATH=. python3 -B rune/markdown/test_blocks.py` from the root
after building the native and cross compilers and installing the solver.
The external spec checks the closing decision for every integer triple.
The task tests check byte spans and progress on 500 documents per CPU.
Append `--oracle /path/to/pulldown-cmark` with version 0.13.6 to check
333 more mixed-ending documents against the parser's event offsets.
Run `PYTHONPATH=. python3 -B rune/markdown/test_inline.py` to verify the
ASCII punctuation, line break and CJK predicates. The independent
[break spec](break.spec.kn) covers the emitted byte and the [CJK spec](cjk.spec.kn)
retains Rune's 13 original ranges. Each target checks 1,155 line endings,
25,921 code edge pairs and 182 inline cases, including the maximum run and maximum body lengths,
plus rejection of a 65,537-byte paragraph. Append
`--oracle /path/to/pulldown-cmark` with version 0.13.6 for 2,329 more
comparisons of escaped openers and closing runs per CPU.
Run `PYTHONPATH=. python3 -B rune/markdown/test_lists.py` for 1,268 list
documents per target, including maximum row count and deep nesting.
Pass `--oracle /path/to/pulldown-cmark` to check item counts and code
text in 692 documents, plus heading and break ownership in 268 documents,
against Rune’s 0.13.5 or P3’s 0.13.6. The same oracle checks 120 raw
HTML intervals inside ordered and unordered list items.
Run `PYTHONPATH=. python3 -B rune/markdown/test_quotes.py` for 327 quote
documents per target and 256 seeded mixed documents of 65,536 bytes each.
Every case compares the source bytes after scanning. The mixed documents
also check that both targets emit identical event streams.
Run `PYTHONPATH=. python3 -B rune/markdown/test_tables.py` for 658 table
documents per target, including the 128-column cap and pending headers.
Repeat `--oracle /path/to/pulldown-cmark` for Rune 0.13.5 and P3 0.13.6
to check the 215 list cases for cell content and alignment.
Run `PYTHONPATH=. python3 -B rune/markdown/test_widths.py` for 1,611
layouts per target, including simultaneous floor and ceiling constraints,
an independent bisection reference and ten rejected requests.
Run `python3 -B -m rune.markdown.test_table_widths` for 4,096 layouts
against the binary32 digest from Rune 6310d14246e7. The test covers all
four combinations of full width and shrink mode. The optional oracle
reads one JSON tuple per line (natural widths, floors, available width,
full, widest first) and writes little-endian binary32 widths in order.
Run `python3 -B -m rune.markdown.test_table_rules` for 720 fractional
and mirrored placements plus 576 rules from Rune 6310d14246e7.
Each line of `table_rules.jsonl` stores a repeat count followed by the
five placement inputs and expected left edge in points. Pass
`--oracle PATH` to compare the fixture with a fresh runtime capture.
Run `PYTHONPATH=. python3 -B rune/markdown/test_sample.py` for 128 sampling
cases and six invalid requests per target.

## Collapsed block margins

Load `heading.kn` before `margins.kn`. The desktop uses 22 slots in
top and bottom pairs for paragraphs, four heading styles, images, code,
tables, lists, quotes and rules. `md_margin_default` returns a neutral
dimension in 64ths of a point. In a children-first pass, retain the
maximum outer edge through each enclosing list and quote. Pass the
previous and current block kinds and their facing edges to
`md_sibling_gap`. Kind zero denotes the start of the sibling run.
A heading sets the following gap except before another heading, a
horizontal rule or an image. List rows also apply the style's list gap.

Run `python3 -B -m rune.markdown.test_margins` from the compiler root
for strict laws and 872 cases per target.

## List item spacing

Use `list_gap.kn` with the neutral style. Pass the last block's bottom
edge through `md_item_bottom` before computing `md_item_gap`. A paragraph
has zero bottom margin only when it starts the item. For quotes and
ordinary lists, `md_container_bottom` keeps the larger of the container
and descendant edges. An inline nested list within an item has its own
four point minimum. Apply the top edge to the row so its marker moves
with its content.

Run `python3 -B -m rune.markdown.test_list_gap` from the compiler root.
The test checks both row positions for 2,704 pairs against a digest from
Rune 6310d142's `list_item_gap`. The optional `--oracle PATH` compares the
same output byte for byte with an executable reference. These fixtures
exercise layout margins, independent of parsing or glyph measurement.

## Task control geometry

Use `task_style.kn` for the leading inset, trailing gap, first-line
offset and active mark diameter. Inputs are in 64ths of a point. For
the two optional offsets use zero for automatic placement and add
one to an explicit value. The automatic top assumes a 22.4 point line.
The top result uses 1/640 point units so the caller can center the
mark before snapping its final position.
The active side is in whole points. Mode zero selects the dot, one the
dash and two the ring. The dash has a separate two point height.

Run `python3 -B -m rune.markdown.test_task_style` from the compiler
root for the six laws and 144 geometry examples per target. The
reference finds the nearest allowed diameter by enumeration.

## Checked task glyph

[task_check.kn](task_check.kn) rasterizes Rune's default `kit-check` for
the Markdown task marker. Its source is the three-point path in
[rune-kit-core](https://github.com/anomalyco/rune/blob/6310d14246e7dc3955f74990ef5604388c18e086/crates/rune-kit-core/src/tokens/glyphs.rs#L9-L13).
The view box is 12 units square. The check occupies 5/8 of the control
side and inherits its own ink and opacity.

Include [task_outline.kn](task_outline.kn) before the task. The nine
binary32 coordinate pairs are the path stroked in user space by Rune's
vendored tiny-skia-path with width 1.5, square caps and a miter join.
The first and last vertices share the start cap. The rasterizer builds
the mask at the requested size on each cache miss. No bitmap is embedded.

Use the SVG fill storage and [analytic storage](../svg/analytic_storage.kn)
with the existing SVG fill helpers, [analytic edges](../svg/analytic.kn),
[hairlines](../svg/hairline.kn) and the task check procedures. Call
`md_check_mask(side, size)` with a positive device size and a canvas side
of `max(1, ceil(size - 1/64))`, up to 640. Read the first `side * side`
bytes of `pixels` as tight A8 rows. Size is quantized by the shortfall
from the canvas in 64ths. Strokes up to 257/256 device pixels use the
two six-vertex hairline meshes. The rest use a nonzero winding scan of
the straight outline, stepping in quarter-pixel rows. The edge helpers
assume this bounded, in-canvas outline. They do not parse arbitrary SVG.

## Task hover

Include [task_hover.kn](task_hover.kn) after [table_hover.kn](table_hover.kn)
and the host's `floor64`. Call `md_task_hover(remaining_,dark_,rgba_)`
with the remaining fade time in microseconds, a dark theme flag and the
original straight RGBA fill. Enter starts at 100000. Leave counts down
to zero. Always blend from the original fill so the tint never accumulates.
The neutral colors come from Rune's `surface_hover` in sRGB mode.
The host tests the clipped checkbox bounds and paints the mark and
border separately.

## Checkbox exits

Include [task_exit.kn](task_exit.kn) after the host's `floor64`.
`md_task_exit(elapsed_us)` returns the opacity of a departing checkbox
as a 16-bit integer. The neutral presence spring uses Rune's 240 ms
SETTLE_EXIT response with zero bounce. Apply the opacity to the group
after drawing its contents. Discard the group when the result is zero.
At scale one the last visible microsecond is 294316.

## Block and task insertion

Include [task_enter.kn](task_enter.kn) after the host's `floor64`.
Include [block_entry.kn](block_entry.kn) for reply edits.
`md_block_entry(kind, children, prior, age)` preserves an existing block
clock through text edits and starts one for a newly mounted group.
Age zero means settled. Subtract one from positive ages to get elapsed
microseconds. A one-row list delegates its timer to that row.

`md_presence_enter(elapsed_us)` (also available as `md_task_enter`)
returns a 16-bit opacity for Rune's
critically damped 300 ms SETTLE spring. Zero is an active but invisible
frame. A result of -1 means that both the offset and speed have settled
and the host can stop drawing an isolated group. The exponential uses
the non-fused operations from Rune's motion math at the pinned revision.

## Task fill and outline

Load [task_midpoints.kn](task_midpoints.kn) with the data declarations
and [task_color.kn](task_color.kn) after the entry spring and task hover helpers. Provide
`words md_lanes:f32[20]` as scratch space. The tables contain the
linear boundaries between rounded sRGB bytes and the f32 bit patterns
from decoding each sRGB byte with Rune's transfer function.

Call `md_color_load(start_rgba,0)`, clear velocity slots 4 through 7
and call `md_color_load(target_rgba,8)`. Sample the control spring with
`md_color_sample(elapsed_us)` for elapsed times from 0 to 500000.
`md_color_pack()` returns the sampled straight RGBA bytes. If a hover
overlay is active, call `md_color_composite(remaining_us,dark)` instead.
It encodes the sampled linear channels in sRGB and applies the hover
surface before rounding the four channels to bytes. Once
`md_color_rest()` returns 1, use the original target bytes with
`md_task_hover` to avoid round-trip error. For an interruption, copy slots 12 through 19 into slots 0 through 7, load
the new target and restart elapsed time at zero. The first four copied
values carry premultiplied OKLab and alpha. The next four carry velocity.

## Task marks

Include [task_mark.kn](task_mark.kn) after the entry spring. Supply a
`md_mark_lanes` f32 array with nine slots per stored row. Each triple
holds a starting position, speed and destination. The first two triples
track the presence of the check and active glyph. The last tracks the
opacity of the check while the same glyph remains mounted.

Call `md_mark_change(new_slot,old_slot,age,before,after)` for an edit.
Age is zero at rest or one plus the previous elapsed microseconds. States
20, 21 and 22 mean open, checked and in progress. A label edit copies the
nine slots unchanged. Call `md_mark_alpha(slot,active,elapsed_us,ink)`
with 0 for the check or 1 for the active glyph and the source alpha
byte. Skip nonpositive results. Paint the incoming glyph first.

## Link hover

[link_hover.kn](link_hover.kn) supplies `md_link_events` for the
transition between two one-based link ordinals. Zero means no link.
Supply flags for equality of the text node path and the link destination.
Bit 0 of the result requests a leave. Bit 1 requests an enter with the
new URL and the hit line box in window points. Deliver the leave first.
A change of line inside one wrapped link does not change its identity.

### Keyboard link traversal

`link_key.kn` exports `md_link_step(count, current, direction)`.
Ordinals follow source order, including distinct links to the same URL.
Start at zero and pass 1 for forward or -1 for backward. Zero on return
hands traversal to the parent. The desktop owns node visibility, checkbox
ordering, focus restoration and dispatch to the link handler.

### Block removal and interrupted motion

Include [block_exit.kn](block_exit.kn) after the entry spring.
Provide f32 arrays `md_block_state` with one position and velocity pair
per clock and `md_block_value` with two scratch lanes. Pass the first
lane index, elapsed microseconds and target (0 leaving, 1 entering)
to `md_block_sample` to get both values before reversing a transition.
`md_block_opacity` returns a 16-bit drawing opacity. Retire an outgoing
group at zero. A returning group reports -1 when settled.

`md_block_removed` distinguishes in-place text edits from discarded
positions and container changes. The desktop keeps drawing data out of
the replacement tree so a removed link cannot receive input.

### Retained Markdown drawing commands

[block_paint.kn](block_paint.kn) classifies reply blocks for presence
and selects the commands needed to paint their removal. The group
numbers after text, lists and quotes are 6 for code, 7 for tables and
8 for thematic breaks. A removal includes the full clip stack inside
the block, including cell clips, and keeps the original drawing order.
Separate checkbox controls and earlier transitions stay outside that
drawing. The desktop records the selection in the operation byte.

`md_rule_presence` applies the neutral rule's effective alpha cutoff to
16-bit opacity. Dark and light themes use white at five percent and
black at ten percent respectively.

### Top-level block keys

Include [block_keys_storage.kn](block_keys_storage.kn) with the buffers
and [block_keys.kn](block_keys.kn) with the procedures. The desktop
indexes caller pairs by original source byte offset. `md_id_index`
reads validated little-endian offset and size words followed by the
UTF-8 ID in `ar`. The first record wins, even when its ID is empty.

Walk rendered top-level blocks in order. `md_id_reserve` returns a
pointer to the ID length word or zero when the block needs a fallback.
Keep each nonzero match. After that pass call `md_id_default` for each
remaining block, supplying its zero-based ordinal and a separate
eight-byte destination. It tries the ordinal first and then the lowest
free number. This protects later caller IDs from earlier fallbacks.
The hash table checks full byte equality and holds up to 8192 names.
Keep the referenced bytes stable until `md_id_reset`. Clear the offset
index by calling `md_id_index` on the same range with its last argument
set to one.

### Resolved Markdown pictures

[picture.kn](picture.kn) matches the decoded destination in `md_urls`
against up to 64 registered UTF-8 sources. Store the source for slot i
at offset (i minus one) times 4,096 in `picture_sources`, with its byte
count in `picture_size[i]`. Set `picture_limit` to the highest occupied
slot. Zero from `md_picture_find` selects the existing fallback.

`md_picture_nodes` reserves one node for an unkeyed picture and two
for a picture with a caller key. The outer block takes the document
key and margins. Apply the prose cap and centering to that block and
the intrinsic width limit to its child. Without a key the same node
serves both purposes. Both forms use presence group 9.

`md_picture_height` uses the final resolved width and intrinsic image
dimensions. `md_picture_pixels` converts straight RGBA bytes in `out`
in place to premultiplied BGRA for little-endian Cairo. Validate the
length against the buffer and supply complete four-byte pixels.

### Horizontal table scrollbar

Use `table_bar.kn` for the fixed viewport threshold, press delay and
remaining wheel hold. Width is in 64ths of a point, the horizontal
limit in 16.16 points and time in microseconds. A hover at exactly
140 ms is still too early to press. A recent scroll bypasses the delay.

Include `bar_motion.kn` after the task color routines. It calculates the
thumb length, solves the 200 ms CSS ease curve and mixes premultiplied
OKLab colors using the shared scratch lanes. Keep the spring, opacity
and capture state with the keyed horizontal offset. Run
`python3 -m rune.markdown.test_table_bar` for the laws and boundary cases.

For streaming widths, `md_bar_follow` restarts a 500 ms follow window
on a content change larger than half a point. The caller cuts it on
a viewport resize, hand scroll or hidden overlay. `md_table_lands`
tests the residual in 64ths of a point. The resize helpers in
`bar_motion.kn` use parallel binary32 arrays for current value,
target, residual and velocity. Keep the residual separately so a small
step on a wide column survives binary32 rounding. The layout spring
has a 200 ms response and the thumb has a 150 ms response.

### Vertical growth

Include `growth.kn` after `bar_motion.kn`. This implements ordinary
Markdown child growth under Rune's default GrowthSpec. Each mounted
child needs a binary64 `grow_h` and binary32 `grow_target`, `grow_v`,
`grow_age` and `grow_mask` entries. Call `md_growth_target` with a
nonnegative measured height and set the last argument to one on mount.
Subsequent increases preserve velocity. Decreases land immediately.
Advance with nonnegative microseconds using `md_growth_advance`. It
returns one while another frame is needed. Each call processes at most
one second in 1/240 second steps plus the remaining fraction. This path
does not implement paced streaming children or fold transitions.
