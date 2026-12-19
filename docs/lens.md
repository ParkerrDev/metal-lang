# Metal Lang Lens

Follow a call from a program’s entry point to its implementation, then walk back through its callers. Lens is a [Metal Lang task](../utilities/lens.kn) that can explore itself.

```sh
make lens
build/metallang-lens utilities/lens.kn docs/bank
```

![The path through draw, tree and branches in Metal Lang Lens](lens-tree.png)

## Follow a call

Start at `main`. Press **Right**, **Down**, **Right**, **Right** to reach `scan` through `buildIndex` and `loadFile`. The left panel shows the declaration and the comment above it. The number beside a function counts the distinct project functions it calls.

Press **Enter** for source. Select a call on the right to highlight its occurrences, then press **Enter** to follow it. **Tab** switches to callers. **b** returns to the previous level of the current path. **Space** switches views without losing the selection.

![Source code for the node function with its callers and calls](lens-source.png)

## Compare two versions

The [pig demo](bank/README.md) has two attempts at the same function. The first passes two examples but fails for −1. The second adds a maximum operation.

1. Type `/round0` and press **Enter** to open the first attempt. Press **p** to pin it.
2. Type `/round1` and press **Enter**. Press **v**.
3. Compare the marked lines. The left column holds the pin. The right column holds the current definition.

Lens marks the block between the common leading and trailing lines. It reads the files you supply and leaves them unchanged. To inspect two revisions, open the two saved copies together.

## Keys

| Key | Action |
| --- | --- |
| ↑ ↓ or k j | Select a sibling, a search result or a row in the active side panel |
| ← → or h l | Return or descend in the tree. In source, choose a side and press again to follow it |
| Enter | Inspect source, follow a selected function or open a search result |
| Space | Switch between tree and source |
| Tab | Switch between callers and calls |
| / | Search names and paths, ignoring case. Enter starts a new path |
| b or Backspace | Go up one level |
| Home or g | Return to the entry point |
| End or G | Select the last sibling or side panel row |
| Page Up, Page Down | Scroll source or both comparison columns |
| [ and ] | Pan through long lines |
| p, v | Pin or unpin the current function, compare or close |
| Ctrl+L | Reread the terminal size and redraw |
| ?, Esc, q | Show help, leave the current view, quit |

## Projects and limits

Run `build/metallang-lens` with no paths to scan the working directory. Supply one or more files or directories to narrow the index. Use `build/metallang-lens --list utilities` for plain text. Each row gives the path, line, declaration kind, name and distinct calls in first-use order. The default entry is the `main` with the most direct calls, or the busiest declaration if there is no `main`.

Lens scans once at startup. It recognizes `fn`, `proc`, `def`, `law`, `never`, `axiom` and `spec`. It skips strings and comments and looks up direct calls against earlier definitions in the file and explicit includes within the scanned set. Relative includes take priority over unique path suffixes. Unresolved names, built-ins and indirect calls are omitted. This is a source index. Run the compiler to check program validity.

Directory scans include `.mlang`, `.kn` and `.pig` files. They skip symlink entries, dot names and the directories `build`, `target`, `vendor`, `node_modules` and `__pycache__`. Source and path storage is capped at 32 MiB across 4,096 files, 65,535 declarations and 262,144 distinct edges. Narrow the input for larger projects. The screen uses ASCII source text and UTF-8 drawing characters. Non-ASCII source bytes appear as question marks.

Lens targets x86-64 Linux. It uses a UTF-8 terminal with ANSI true color and `/usr/bin/stty` for terminal settings. The application runs in the alternate screen. `--list` works without a terminal. Run `make lens-test` for the graph and pseudo-terminal checks.

The tree and source views were inspired by [Kit Langton’s Blood Lens](https://x.com/kitlangton/status/2119667786230480976).
