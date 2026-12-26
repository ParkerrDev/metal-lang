# Open and save files on Linux

Build from the repository root. Substitute `aarch64` for `x86_64` to build for Arm.

```sh
./kern-cross build rune/file_dialog/open.kn --target x86_64 --io --spawn -o build/rune-open
python3 -B rune/file_dialog/test_open.py
```

Start the executable without arguments and inherit the session environment. Keep the caller responsive and drain the stdout pipe while the child runs. Wait for EOF and a successful exit before using the selection. Each path is absolute. A single NUL separates adjacent paths and the last path has no terminator. Empty output on success means cancellation or an empty selection. Discard output on any nonzero exit.

The helper talks directly to the desktop portal through a filesystem Unix socket at `DBUS_SESSION_BUS_ADDRESS`, falling back to `$XDG_RUNTIME_DIR/bus` if the address is unset. It requests a standalone modal `OpenFile` dialog titled “Attach files” with multiple selection. Setup has a 30 second deadline. The user can take as long as needed to choose. A signal must match the request handle and the unique bus name that returned it. Closing the child disconnects its private bus connection.

The helper accepts little-endian messages up to 2 MiB and returns up to 1 MiB of raw path data including separators. A remote URI, decoded NUL or oversized selection fails the whole request. The caller enforces its own file count, type and size restrictions. Parenting, abstract socket addresses and custom filters remain unsupported.

The tests require `dbus-daemon`, Python with dbus-python and PyGObject, and `qemu-aarch64-static`. They run an isolated session bus with no service activation. For desktop integration, import `mock_portal` from `rune.file_dialog.test_open`, pass a sequence of absolute paths or `None` for cancellation, and merge the context manager's environment overrides into the child's environment.

For P3 Code's Save a copy action, pass the single argument `save`.
The helper requests a modal `SaveFile` dialog with no suggested name or
filters. It returns the first local selection as raw bytes. Cancellation
produces no output. Wait for a successful exit before using the result.
The caller writes the file and handles conflicts at the destination.

Pass `single` to choose a file or `folder` to choose a directory.
Both use a modal OpenFile request with an empty title and return the first
selection only. Use `single=True` or `folder=True` with the test helper.
