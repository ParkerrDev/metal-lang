# SVG path data

The scanner implements the path commands in
[Rune's SVG reader](https://github.com/anomalyco/rune/blob/6310d14246e7dc3955f74990ef5604388c18e086/crates/rune-core/src/shape/svg_path.rs).
It takes the contents of a path's `d` attribute. XML, transforms, stroke
rasterization and color are separate operations.

## Command iterator

Inside a task, declare a byte buffer named `svg_data`. Include `storage.kn`
with the globals, then `number.kn` and `path.kn` with the procedures.
Call `svg_begin(start, end)` with a half-open byte range. Call `svg_next()`
for each command. Read the first `sv_arity(c)` entries of `svg_args` before
the next call. The result is the uppercase ASCII code below, zero at end
or negative one at the first invalid command. The scanner preserves the
valid prefix. A new begin resets the cursor and control history.

| Code | Command | Absolute binary32 arguments |
| --- | --- | --- |
| 77 | M | x, y |
| 76 | L | x, y |
| 81 | Q | control x, control y, x, y |
| 67 | C | first control pair, second control pair, x, y |
| 65 | A | x radius, y radius, degrees, large flag, sweep flag, x, y |
| 90 | Z | None |

The scanner resolves relative coordinates, implicit repetitions, horizontal
and vertical segments and reflected controls. It skips coincident arcs and
reduces zero radii to a straight line. Decimal digits accumulate in the
same order as Rune. Nonfinite numeric tokens end the scan.

## Drawing and flattening

Add `draw_storage.kn` and a byte buffer named `svg_ops`. Include `angles.kn`
and `arc.kn` after the parser. Choose either or both outputs.

* Include `draw.kn` and set `svg_used` to zero. Each `svg_draw(start, end)`
  appends commands to `svg_ops`. The first `svg_used` bytes hold 28-byte
  records. Each contains a little-endian u32 verb and six binary32 values
  for two control points and the endpoint. M, L and Z use zero controls.
  Quadratics become cubics. Ellipses use at most four cubic segments.
* Include `flat.kn`, declare `var svg_size;` and supply `buf svg_lines[N];`
  with capacity for the result. Each `svg_flatten(start, end)` resets the
  output and uses at least 112 bytes of `svg_ops` as temporary space.
  Read the first `svg_size` bytes of `svg_lines` in 12-byte records. Each
  has a little-endian u32 verb (M, L or Z) followed by binary32 x and y.
  Z stores the subpath start. Drawing after a close reopens there.
  Curves use Rune's control-polygon length and one to 256 samples per segment.

Both calls return zero on success or negative one for a syntax error.
Consume the valid prefix or discard it as appropriate for the caller.
Invalid buffer ranges, exhausted output and nonfinite drawing coordinates
fail the task. Input and output buffers must be distinct.

The trigonometric routines use binary64 arithmetic, with a separate low
term for quadrant reduction. Extreme rotations are reduced modulo 360
degrees. Exact agreement with every platform math library is open. At
297 degrees, a one-ulp sine difference from local libm changes some point
coordinates on a narrow ellipse. The regression test records this case.

## Provider documents

For a complete authored icon, add `document_storage.kn` to the globals
and `xml.kn`, `attributes.kn` and `document.kn` after `draw.kn`. Load the
document in `svg_data` and call `svg_document(n)`. It replaces the contents
of `svg_ops` and sets `svg_used` to the byte count. Invalid input fails
the task before the driver writes a packet.

The reader indexes up to 512 elements, 64 levels and 2,047 attributes.
It accepts quoted attributes, self-closing or paired tags, titles, opaque
RGB paths, both fill rules and user-space linear gradients. Local IDs
resolve independently of definition order. A masked group may contain
filtered paths using a transparent flood, source blend and Gaussian blur.
It omits general XML declarations, entities, CSS, transforms, references
to other files and arbitrary filter graphs. Metadata decimals allow 15
digits and exponents from -38 to 38. View dimensions follow Rune's
positive 4,096-unit limit. The path scanner keeps its own number rules.

The little-endian packet starts with four binary64 viewBox coordinates.
Each layer starts with four u32 values giving kind, even-odd flag, RGB
or stop count, and drawing byte count. The kind determines what precedes
the 28-byte drawing records.

| Kind | Additional fields |
| --- | --- |
| 0 solid | None |
| 1 gradient | Four binary64 endpoints followed by each binary64 offset and u32 RGB pair |
| 2 white mask | Four binary64 bounds in x, y, width, height order |
| 3 filtered solid | Four binary64 filter bounds and one binary64 standard deviation |

## Image operations

Declare a byte buffer named `pixels`. Include `pixel_storage.kn` and
`rune/paint/blur_storage.kn` with the globals. Supply `floor32`, then
include `rune/paint/gaussian.kn` and `pixels.kn` with the procedures.

* `svg_premultiply(n)` converts the first n bytes in place from straight
  RGBA to premultiplied BGRA, rounding down. It returns zero on success
  and one for invalid lengths.
* `svg_blur(side, pad, sigma)` consumes a square of tightly packed alpha
  bytes of width `side + 2 * pad`. Supply the entire padded square. The
  routine writes the inner square at the start of the buffer and returns
  the output byte count, or zero on error. The side ranges from 1 to
  256, sigma from 0.001 to 64 and padding from ceil(3 sigma) to 192.
  Each pass reconstructs discrete weights from Rune's paired texture taps.

## Coverage and compositing

Include `fill_storage.kn` with the globals, then `fill.kn` and
`composite.kn` after the image operations. Supply a byte buffer named
`svg_field` for four bytes per output pixel.

* `svg_fill(start, end, stride, even)` scans a half-open range of drawing
  records from `svg_ops` into the square alpha plane in `pixels`. Set
  `sf_scale`, `sf_dx`, `sf_dy` and the device-space clip edges
  `sf_left`, `sf_right`, `sf_top`, `sf_bottom` before each call. The
  stride includes padding and may reach 640. Pass zero for nonzero
  winding or one for even-odd fill. The reader closes open contours.
* `svg_filtered(side)` takes the output of `svg_document` for a square
  viewport with one white vector mask followed by filtered solids. It
  returns the byte offset after the mask and writes the unmasked BGRA
  field to `svg_field`. The caller draws the outline at display scale.
  Each layer clips its input and blurred result to its filter bounds.
  The source and destination contributions round separately.

For filter input, each pixel uses 16 horizontal samples with continuous coverage along
each span. Cubics subdivide in device space with a chord error target
of 1/256 pixel per axis. Each path allows 262,144 crossings, 8,388,608
sort steps and 2,048 segments per cubic. The renderer rejects larger
inputs.

## Color icons

Include `fill_storage.kn`, `fill.kn` and `color.kn` with a binary32
`floor32` helper. Provide the document in `svg_ops`, its size in
`svg_used`, a scratch alpha plane in `pixels` and an output buffer
`svg_color`. Call `svg_render(width, height, field_side)`. It fits and
centers the viewBox, then writes tightly packed premultiplied BGRA.
Each dimension must be in 1 through 640. The alpha plane needs room for
a square with the longer side. A color packet contains solid and linear
gradient paths or a single vector mask with a square BGRA field replacing
the filter list. For the latter, pass the field side in 2 through 256.
The caller can use `svg_filtered` to prepare that field.

The color path uses four sample rows and four horizontal coverage units
per pixel. It splits cubics at vertical extrema before advancing fixed
point edges. The edge rules draw from tiny-skia 0.12, the rasterizer
behind the pinned Rune color backend. See [its license](LICENSE.tiny-skia).
The separate filter input path retains its finer coverage grid.
Differences from Rune remain around clipped edges, gradient interpolation
and filtering.

## Round strokes

Include `stroke_storage.kn` with the globals and `stroke.kn` after
`fill.kn`. Supply the command stream in `svg_ops`, its byte count in
`svg_used` and a square alpha plane in `pixels`. After
`svg_stroke(side, view, width)`, the first side squared bytes of
`pixels` contain tightly packed coverage. The integer side ranges from
1 through 640. The view and stroke width are positive binary32 values
in user units. The scaled width cannot exceed 640 pixels.

The rasterizer follows Rune's choice of coverage rules for monochrome
icons. A single horizontal or vertical segment uses a distance ramp.
Strokes up to 257/256 pixel wide use line and curve coverage tents. Wider
strokes combine round segments on sixteen samples per row with quarter
pixel snapping at the edge ends. Each sample row stores disjoint spans,
so overlapping segments within one path share their ink. A move starts
a fresh contour. Only an explicit close adds the returning segment.

This is an approximation of Rune's analytic scan converter. Its conic
and quadratic hairline rules can differ after conversion to cubics.
Dashed strokes and other cap and join styles are still open.

## Verification

Run from the repository root after building the cross compiler.

```sh
PYTHONPATH=. python3 -B rune/svg/test_svg.py
PYTHONPATH=. python3 -B rune/svg/test_flat.py
PYTHONPATH=. python3 -B rune/svg/test_pixels.py
PYTHONPATH=. python3 -B rune/svg/test_document.py
PYTHONPATH=. python3 -B rune/svg/test_fill.py
PYTHONPATH=. python3 -B rune/svg/test_color.py
PYTHONPATH=. python3 -B rune/svg/test_stroke.py
```

The first test checks 66 paths, 130 curve cases and a full command buffer.
The second compares 127 flattened paths with a digest checked against
Rune, then checks the rotated ellipse, close behavior, subdivision bounds
and point capacity. The pixel test covers every byte and alpha
combination, six direct convolutions and invalid inputs. The document test
checks five exact packets and 45 refusals. The fill test includes analytic
area, winding, clipping and source-over checks. The color test checks
viewport fitting, gradients, bilinear masks and invalid packets. The stroke
test checks caps, hairlines, winding, clipping and invalid geometry.
All seven run on
x86-64 Linux and emulated AArch64 Linux.
