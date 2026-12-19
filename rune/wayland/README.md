# Linux Wayland presentation

The Metal client uses an already connected local stream. Include
[storage.kn](storage.kn), [keyboard.kn](keyboard.kn), [client.kn](client.kn) and [shm.kn](shm.kn)
inside a task built with `--io --spawn`. Keep the descriptor open
through the last callback and close it on any failure.

1. Call `wl_start(fd, timeout_ms, width, height)`. It queries the registry
   and binds version 1 of wl_compositor, wl_shm and xdg_wm_base. The
   supplied size is used when the compositor leaves either dimension open.
2. Put the title and application ID in `wl_name` in turn. Call
   `wl_label(2, n)` for the title and `wl_label(3, n)` for the application ID.
3. Call `wl_configure()` to commit the empty surface and acknowledge
   the compositor. Read `wl_width`, `wl_height` and `wl_formats`. Bit 0
   selects ARGB8888 and bit 1 selects XRGB8888.
4. Call `wl_pointer_bind()` after configuration and after changes to seat
   capabilities if the application needs pointer events. The client uses
   the first advertised version 5 or newer seat. Once the server retires
   the startup callbacks, their identifiers become available to the seat,
   pointer and keyboard. Removing the pointer while inside a surface produces a
   leave event. A replacement waits for the previous object's deletion.

## Frame loop

When `wl_slot()` returns a nonzero object ID, fill a new `memoryfile()`
with opaque BGRA pixels, four bytes per pixel without row padding.
`wl_submit(file, width, height)` accepts the configured dimensions up to
16384 on either axis and 64 MiB per frame. A successful submission
returns 1. Close the local descriptor after submission and never rewrite
the shared bytes.

When the socket becomes readable, set `wl_until` to an absolute monotonic
deadline in nanoseconds and call `wl_dispatch( -1)` for one message.
Code 0 signals failure, 1 ordinary activity, 3 a confirmed configuration,
4 close and 12 completion of a frame callback. Codes 5 through 11 report
enter, motion, leave, press, release, vertical scroll and horizontal scroll.
Use the signed 24.8 bits of `wl_x` and `wl_y` plus `wl_time` and `wl_value`.
Time is the compositor's wrapping millisecond count where available.
The value is a Linux button number or a signed 24.8 scroll delta.

A callback permits the next draw. The compositor may still be displaying
the previous buffer. Three sets of object IDs bound the number of shared
frames. A pool is destroyed after buffer creation, a buffer after release,
and a callback by the compositor. Each ID stays unavailable until its
delete_id arrives. A repeated release queued before deletion has no effect.
`wl_retire()` makes a final bounded attempt to flush pending replies on
disconnect. It never waits for the displayed buffer to be released.

The [test peer](server.c) uses libwayland-server and the system xdg-shell
protocol. It verifies the title, application ID, ping, configure serial,
damage, stride, format and every supplied row. In sequence mode it keeps
the last buffer until the next frame commits and requests resizes at
reference size changes. It has no desktop connection. Output scale,
cursor images and touch remain open.

## Keyboard input

Pack the bytes returned by [keysyms.py](keysyms.py) `bank()` alongside
the executable with the suffix `.keys`. This build step uses libxkbcommon.
Launch with the executable path as argv[0]. Call `kb_clear()` on every
exit path to close any descriptors still queued. The client expects a
trusted compositor and trusted application assets.

Event 13 is a press and 14 a release. Read `kb_sym`, `kb_char`, `kb_mods`
and `kb_code` for the keysym, Unicode scalar, combined XKB modifier bits
and evdev code. Event 15 reports focus with `kb_code` set to one on entry
and zero on leave. Focus entry does not retype held keys. Losing the
keyboard capability clears focus internally. When `kb_repeat_at` is
nonzero, include that monotonic nanosecond deadline in the poll timeout.
Process incoming events first. Pass the current time to `kb_tick` on idle
or upload ticks and dispatch its result if nonzero.

The parser accepts a bounded subset of serialized XKB maps, up to 1 MiB,
keycodes 8 through 1023, four groups and eight stored symbols per group.
It selects the first four levels using conventional Shift, Caps Lock,
Num Lock and Mod5 masks. It supports canonical names in the generated
bank and direct Unicode symbols. Unknown symbols produce zero. Full XKB
types, actions, custom repeat policies, dead key composition and IME
protocols remain open.

## Receive clipboard text

Include `rune/wayland/receive.kn` after `client.kn` in clipboard clients.
Set `wl_clip_enabled=1` before startup and keep calling `wl_pointer_bind()`
in the frame loop. On a paste gesture call `wl_clip_begin()`. The version
3 manager and device take the next two contiguous client IDs.
A new text selection returns event 16. Other selection changes return 1.
The receiver prefers UTF-8 text. Drag offers are tracked separately and never used for clipboard reads.

While `wl_clip_due` is nonzero, include `wl_pipe[0]` in the poll set and
bound the wait by this absolute monotonic deadline. Call `wl_clip_read()`
once per readable event. A return of 1 means EOF and exposes up to 131072
bytes at the start of `wl_clip_data`, with length `wl_clip_size`. Validate
the bytes and the current editor target before inserting. Call
`wl_clip_clear()` after consumption, on timeout, on input that changes
the target, on loss of keyboard focus and before shutdown. Errors and
overlong reads discard the whole transfer.

## Send clipboard text

Include `rune/wayland/publish.kn` after `client.kn` in clipboard writers.
On a fresh keyboard press, ask for a slot with `wl_copy_slot()`. A negative
result means the clipboard is unavailable. Copy 1 to 131072 UTF-8 bytes to
`wl_copies` at offset `slot*131072`. Call `wl_publish(slot,size,serial)`
using the keyboard event serial. A return of 1 means the selection request
was sent. Wayland does not acknowledge ownership. Keep serving requests
after keyboard focus leaves the window.

For each of four slots with nonzero `wl_tx_due[t]`, poll `wl_tx_fd[t]` for
writing and limit the wait to the earliest absolute monotonic deadline.
Call `wl_tx_step(t,writable,now)` after polling, including timeouts. Only
pipes are accepted. Each turn writes at most 4096 bytes per reader.

## Text input

Include `text_storage.kn` with task storage and `text_input.kn` after
`client.kn`. Call `ti_bind()` after seat setup. Event 17 carries input for
`ti_event()`. The client supports version 1 of zwp_text_input_v3. Send
`ti_enable()`, surrounding text, the cursor rectangle and `ti_commit()`
when the surface and editor have focus. Call `ti_disable()` before
changing editors or leaving a field.

Apply event 18 as one batch. Remove the old projection, apply any deletion
and committed text, then project the new preedit. Call `ti_clear()` after
consumption. Event 19 cancels the old projection on enter, leave or invalid
input. Event 20 completes an empty batch. While `ti_wait` is set, defer
outgoing updates until the matching serial. Check deletion ranges against
the exact context supplied to the compositor. Each string is limited to
4000 bytes. Cursor and deletion offsets are UTF-8 byte counts.
