# Input method composition

For `日本語`, a cursor spanning bytes 5 to 1 lands on bytes 0 to 3 after
normalization. The first character is the conversion target. The rest of
the preedit stays marked until the input method commits or cancels it.

## Process an event

Call [`ime_step(old,event,n,secure,field)`](step.kn) for each field using
the same input snapshot. `old` is the current preedit length in UTF-8 bytes,
zero when idle. `n` is the incoming byte length for preedit and commit,
zero otherwise. Secure fields (`secure=1`) treat every valid event as cancel.

| Event | Action for an ordinary field |
| --- | --- |
| 0 | Replace marked text. An empty preedit clears it. |
| 1 | Commit the incoming text and clear the preedit. |
| 2 | Pass through the reconversion selection only while idle. |
| 3, 4 | Keep state when the input method is enabled or disabled. |
| 5 | Finish by committing the current preedit once. |
| 6 | Cancel without writing to the document. |

Field 0 returns the next preedit length. Field 1 returns an effect, with
0 for none, 1 for committing the incoming buffer, 2 for committing the old
buffer and 3 for selecting the supplied document range. Field 2 returns
1 when the host should wipe the old preedit. The host must also clear
committed and incoming buffers after use. Invalid inputs return `-1`.

## Normalize the preedit

The [cursor functions](cursor.kn) assume the host supplies a valid UTF-8
string of `n` bytes and accurate byte samples.

1. Call `ime_floor(n,p,here,back,prior)` for each cursor offset. Sample
   bytes at `p`, `p-1` and `p-2`, using `-1` before the buffer. At or
   beyond the end pass three `-1` values. A negative result is an error.
2. For each platform clause `[a,b)`, call
   `ime_take(n,i,previous,target,a,b,left,right)` with its one-based index,
   previous result (initially 0), target flag and bytes at the endpoints.
   Use `-1` for unavailable bytes. The result identifies the first target,
   0 if absent. A result of `-1` discards the entire list. Keep valid
   platform clauses unchanged. Without a target, use the nonempty ordered
   cursor range for conversion.
3. For a missing or discarded clause list, call
   `ime_clause(n,a,b,index,field)` with both floored offsets in either
   order, or `-1,-1` for an absent cursor. Indices 0 through 2 return the
   nonempty spans in order. Fields 0, 1 and 2 return start, exclusive end
   and target flag. A missing span or invalid input returns `-1`.

The host still owns text, actual erasure, input budgets, history, display
mapping, document windows and platform integration. The tests replay
[composition](https://github.com/anomalyco/rune/blob/6310d14246e7dc3955f74990ef5604388c18e086/crates/rune-edit/src/ime.rs#L172-L273),
[cursor](https://github.com/anomalyco/rune/blob/6310d14246e7dc3955f74990ef5604388c18e086/crates/rune-edit/src/ime_tests.rs#L166-L205),
[commit](https://github.com/anomalyco/rune/blob/6310d14246e7dc3955f74990ef5604388c18e086/crates/rune-edit/src/tests.rs#L418-L432)
and [secure field](https://github.com/anomalyco/rune/blob/6310d14246e7dc3955f74990ef5604388c18e086/crates/rune-edit/src/secret_tests.rs#L167-L171)
cases. Run `python3 -B rune/ime/test_ime.py` with `metallang-cross`, Z3 and
`qemu-aarch64-static` to check both CPUs and four deliberately wrong implementations.

## Surrounding text

Use [origin.kn](origin.kn) with the [window fragment](window.kn) in a
task that provides validated UTF-8 in `gb_text`. Pass the document size,
ordered selection endpoints, previous start (or -1), byte budget,
secure flag and composing flag to `ime_window`. A negative result means
unavailable. Otherwise call `ime_window_end` with the document size,
selection end, returned start and budget. The half-open range follows
Rune TextEdit's UTF-8 and CRLF snapping. Rune uses a 4,096-byte budget.
`ime_walk` moves from the focus by a signed number of Unicode scalars
and refuses to cross the supplied byte range.

The [origin laws](origin.laws.kn) check refusal, containment, retention
and recentering. Run `python3 -B rune/ime/test_window.py` to verify both
targets. The reference digest covers 1,388 calls to the desktop pin's
`TextEdit::ime_text_window` in sample order. Each line is the decimal
start, a space, the byte length and LF. Unavailable windows use `-1 0`.

## Platform clauses

Include [clauses.kn](clauses.kn) in a task with the cursor rules,
byte buffers `im_input` and `im_parts`, and a scalar `im_count`.
Provide validated UTF-8 followed by little-endian u32 triples for
start byte, exclusive end byte and target flag. Reserve at least
three output records and space for the whole list. Call
`ime_parts(n, a, b, count)` with the byte length and floored cursor
endpoints. A positive result is the one-based first platform target.
Zero leaves target selection to the caller's cursor policy.
Read the first `im_count` output triples. A malformed span discards
the whole list and derives clauses from the cursor. The desktop
30b9bd6 pin passes an empty range for a reversed cursor. The workspace
pin orders the endpoints in `ime_clause`.

Run `python3 -B rune/ime/test_clauses.py` on both backends. The
[workspace oracle](clauses.rs) links Rune 6310d14246e7. It varies both
cursor endpoints, both middle clause endpoints and its target flag for
`a日🙂x`, including byte offsets inside scalars and past the end.
The digest covers all 29,282 replies. Each reply stores target start,
target end and clause count followed by the triples, all little-endian
u32. An absent target uses zero endpoints.

## Reconversion and document feed

[reconvert.kn](reconvert.kn) implements `TextEdit.ime_text` and
`ImeText.word_at`. Include it after the window and word segmentation
procedures, with a 28-byte `ime_feed` buffer. Use validated UTF-8 in
`gb_text`. Floor each endpoint with `ime_clamp(n, p)` for unsigned byte
offsets, then pass the ordered pair to
`ime_reconvert(n, a, b, version, secure, composing)`.

Zero means unavailable. On success, read seven little-endian u32 words.
The first pair delimits the document slice. The next pair gives the
conversion target in bytes relative to that slice. The last three give
conversion start, conversion length and document feed position in UTF-16
code units. The feed position uses the ordered selection end. A collapsed
selection needs up to 2,048 bytes in `wd_text` and 2,049 `wd_chars`.
Nonempty selections can exceed that capacity.

Run `python3 -B rune/ime/test_reconvert.py`. The
[reference probe](reconvert.rs) uses Rune 6310d14246e7 with Unicode
17 and desktop 30b9bd6 with Unicode 18. Each captured record contains
a success word followed by the seven words above, or 32 zero bytes for
a refusal. The version-specific digests cover 17,777 cases per pin.

To compare replies directly, pass `--rune-edit-17 PATH` and
`--rune-edit-18 PATH` to the same test with the pinned
`librune_edit.rlib` files. The test also accepts a hashed library
inside a Cargo `deps` directory. It links the probe separately for each
version, checks every record on each backend, then checks the digest.
