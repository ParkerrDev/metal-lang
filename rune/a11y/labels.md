# Announcement labels

Include the queue storage and label storage before the queue and adapter procedures, as in `label_test.kn`. Call `al_reset()` once per window. The adapter owns the queue IDs. Put UTF-8 text in `al_input` and pass its byte length to `al_add(transaction, priority, size)`. Priority 0 is off, 1 polite and 2 assertive. The return value is 1 for an accepted label, 0 for disabled or whitespace-only input and -1 for malformed or oversized input or a full transaction. Check failures before committing.

Two transactions, 0 and 1, can hold a combined 64 pending labels of up to 4096 bytes each. The adapter reserves fixed storage and makes no heap allocations. `al_merge()` appends transaction 1 to transaction 0, preserving handler order. Inspect pending labels with `al_request(transaction, index)` and `al_last(transaction)`. Indexing starts at zero. Each reader returns a byte length and sets `al_how` and `al_output`. Zero means no label and -1 means invalid input.

Call `al_commit(active, now)` to merge, submit to the priority queue and release unused IDs. Use the same attachment flag and monotonic milliseconds as the announcement queue. Set `ann_sealed=1` after a frame. Call `al_words()` to read the current label with its alternating U+200B suffix. After successful publication set `ann_done=1`. A successful `ann_advance(now)` exposes the next label.

The independent text transforms read `al_input` and return a length in `al_output`. `al_strip(size)` removes only trailing U+200B markers. `al_clean(size)` removes all U+200B characters and trims surrounding Unicode whitespace. The extra three bytes of input and output space accommodate the repeat marker.

Run `python3 -B rune/a11y/test_labels.py` from the compiler checkout. These procedures prepare data only. They never open a speech or accessibility service.
