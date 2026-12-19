# Live message delivery

Include the declarations in `announcement_storage.kn` in a window's task and the procedures in `announcement.kn` after them. Call `ann_reset()` once before use. Each window retains one active message and at most eight pending items for each priority.

Call `ann_say(id, priority, active, now)` with a stable positive handle for an immutable string. Supply zero for a blank or whitespace-only label. Priorities 0, 1 and 2 mean off, polite and assertive. Set active to one for an attached reader and zero otherwise. Use monotonic milliseconds. Set `ann_sealed=1` on frame completion.

The native adapter reads `ann_current` and `ann_kind`. Append U+200B to the label when `ann_marker()` is one. Set `ann_done=1` after publication. Call `ann_advance(now)` for the next update. `ann_recent(now)` reports whether a newly attached client may still hear the latest item.

For independent live regions, start an external cursor at zero and call `ann_next(cursor,now)` repeatedly while positive. Read the current message and set the cursor to `ann_said` each time. A negative return indicates an invalid input. IDs belong to the application. Retain each string while its handle is current or in the occupied prefix of either lane.

Run `python3 -B rune/a11y/test_announce.py` to check both architectures. The queue does not connect to a system accessibility service on its own.
