# Competitive Programming Setup

My competitive programming environment: Sublime Text + FastOlympicCoding + CP Parser on macOS, with a C++20 template and a stress-testing harness.

Lightweight by design — the whole stack is under 100 MB and opens instantly, unlike a VS Code setup.

## Contents

| File | Purpose |
|---|---|
| `template.cpp` | The C++20 template (readable, syntax-highlighted copy) |
| `template.txt` | Identical file, the `.txt` CP Parser expects for `SNIPPETS` |
| `cp.sublime-build` | Sublime build system with debug flags |
| `stress.sh` | Random stress-testing harness |

---

## 1. Prerequisites

A C++ compiler. macOS ships with Apple Clang via Xcode Command Line Tools:

```bash
xcode-select --install
```

Optionally install real GCC, which matches Codeforces more closely (Apple Clang lacks `bits/stdc++.h` and has different UB behaviour):

```bash
brew install gcc
```

Homebrew installs it as `g++-14` (or similar), not `g++`. Check with `ls /opt/homebrew/bin/g++*` and use that exact name in the build system below.

Verify:

```bash
g++ --version
```

---

## 2. Sublime Text

Download from [sublimetext.com](https://www.sublimetext.com/). Then install Package Control: `Cmd+Shift+P` → `Install Package Control`.

### Packages directory

Everything below lives here. Reach it via `Preferences → Browse Packages…`, or:

- **macOS** — `~/Library/Application Support/Sublime Text/Packages/`
- **Linux** — `~/.config/sublime-text/Packages/`
- **Windows** — `%APPDATA%\Sublime Text\Packages\`

---

## 3. FastOlympicCoding

The test runner: manages test cases, compiles, runs, diffs against expected output, and stress tests.

`Cmd+Shift+P` → `Package Control: Install Package` → **CppFastOlympicCoding**

### Keybindings

| Action | macOS | Linux / Windows |
|---|---|---|
| Compile and run | `Ctrl+B` | `Ctrl+Alt+B` |
| New test | `Ctrl+Enter` | `Ctrl+Enter` |
| Delete test | `Ctrl+D` | `Ctrl+D` |
| Kill process | `Ctrl+C` | `Ctrl+X` |
| Run with debugger | `Ctrl+Shift+B` | — (macOS only) |
| Toggle right panel | `Cmd+K, Cmd+P` | `Ctrl+K, Ctrl+P` |

Note the macOS binding is `Ctrl+B`, not `Cmd+B` — the latter is Sublime's own build command.

Settings: `Cmd+Shift+P` → `FastOlympicCoding: Open Settings`.

---

## 4. CP Parser

Fetches problems and sample test cases into a per-contest directory.

Installed as `Packages/CP Parser/`. **Note the space in the folder name** — see Troubleshooting.

### Configuration

Create `Packages/User/CPParser.sublime-settings`. Easiest way, from the Sublime console (`` Ctrl+` ``):

```python
sublime.active_window().open_file(sublime.packages_path() + "/User/CPParser.sublime-settings")
```

Sublime prints "Unable to open" because the file doesn't exist yet, but it still opens a tab bound to that path. Paste and save:

```json
{
    "CODEFORCES_DIR": "/Users/YOURNAME/cp/codeforces",
    "CODECHEF_DIR": "/Users/YOURNAME/cp/codechef",
    "EXTENSION": "cpp",
    "SNIPPETS": "/Users/YOURNAME/cp/template.txt"
}
```

Absolute paths only — `~` is not reliably expanded. Avoid spaces in these paths.

Then create the directories, since the plugin does not:

```bash
mkdir -p ~/cp/codeforces ~/cp/codechef
cp template.txt ~/cp/template.txt
```

Verify the override took:

```python
print(sublime.load_settings("CPParser.sublime-settings").get("CODEFORCES_DIR"))
```

An empty string means the file didn't save where you think it did.

> **TODO — verify.** CP Parser's settings expose no `server-port` key, so it appears to fetch by contest ID / URL rather than receiving from Competitive Companion. Confirm the actual invocation (right-click menu or command palette) and document it here.

---

## 5. Competitive Companion (optional)

Browser extension that parses problems from ~120 judges and pushes them to a listening tool. Available for [Chrome](https://chrome.google.com/webstore) and [Firefox](https://addons.mozilla.org/firefox/addon/competitive-companion/).

Only needed if you add a listener. FastOlympicCoding does **not** speak Companion natively — bridge it with [FastOlympicCodingHook](https://github.com/DrSwad/FastOlympicCodingHook):

1. Clone into the Packages folder, renamed to exactly `FastOlympicCodingHook`.
2. Set `template-file`, `parse-folder` (trailing slash required), and `server-port` in its settings.
3. Add that port to Competitive Companion's custom port list.
4. Restart Sublime.

---

## 6. Build system

`Tools → Build System → New Build System`, save as `cp.sublime-build`:

```json
{
    "shell_cmd": "g++ -std=c++20 -O2 -g -DLOCAL -Wall -Wextra -Wshadow -fsanitize=address,undefined -D_GLIBCXX_DEBUG \"$file\" -o \"${file_path}/${file_base_name}\"",
    "file_regex": "^(..[^:]*):([0-9]+):?([0-9]+)?:? (.*)$",
    "working_dir": "${file_path}",
    "selector": "source.c++"
}
```

What the flags buy you:

- `-DLOCAL` — activates the `dbg()` macro. **Never** include this in code you submit; it's a compile flag, so it can't leak, but the point is the macro compiles to nothing without it.
- `-fsanitize=address,undefined` — catches out-of-bounds access and undefined behaviour at runtime, with a stack trace. Finds more bugs than any test runner feature.
- `-D_GLIBCXX_DEBUG` — bounds-checks STL containers. GCC only; drop it on Apple Clang.
- `-Wshadow` — catches the classic `int n` shadowing a global `n`.

Sanitizers cost 2–10x runtime. Fine for samples; use a plain `-O2` build when timing against a real limit.

### Precompiled header (optional, big win)

Compiling `bits/stdc++.h` fresh every run is most of your build time. Precompile it once:

```bash
g++ -std=c++20 -O2 -x c++-header /path/to/bits/stdc++.h -o /path/to/bits/stdc++.h.gch
```

Find the path with `echo | g++ -std=c++20 -Wp,-v -x c++ - -fsyntax-only`. Cuts compile time roughly 70%.

---

## 7. The template

`template.cpp` provides:

- Type aliases (`ll`, `ld`, `pii`, `minpq`) and constants (`INF`, `LINF`, `MOD`, `EPS`)
- `dbg(...)` — prints line number, expressions and values to `stderr`, including containers and pairs. Compiles to nothing without `-DLOCAL`, so it is safe to leave in on submit. Judges ignore `stderr`.
- `ckmin` / `ckmax` — update-in-place min/max returning whether a change happened
- `power(b, e, m)` — modular exponentiation
- `rng` / `rnd(lo, hi)` — seeded RNG, needed for generators and randomized solutions
- `dx[] / dy[]` — 4-directional grid moves
- Fast I/O and a multi-testcase `main`

### The one thing to check every problem

```cpp
int T = 1;
cin >> T;      // <-- DELETE for single-testcase problems
while (T--) solve();
```

Most Codeforces problems are multi-test; ICPC-style ones usually aren't. Getting this wrong reads the first integer as a test count and produces confusing garbage. Read the input format first.

### Fast I/O caveat

`ios::sync_with_stdio(false)` means you cannot mix `cin` with `scanf`, and you must use `'\n'` rather than `endl` on `cout` — `endl` flushes on every call and destroys the benefit.

---

## 8. Stress testing

The highest-value habit here, and nothing in the editor does it for you. You need three programs:

- `sol.cpp` — your fast solution
- `brute.cpp` — an obviously-correct slow solution
- `gen.cpp` — generates a random small test, seeded from `argv[1]`

Then:

```bash
./stress.sh
```

It runs until outputs diverge and leaves the failing input in `in.txt`. Small random tests find edge cases that samples never do.

FastOlympicCoding also has this built in: name your generator `<name>__Generator.cpp` and run `FastOlympicCoding: Make Stress` from the command palette.

---

## 9. Snippets, not template bloat

Resist growing the template. A 300-line file with a full geometry library slows every file open and clutters every problem — and you'll still write the algorithm from scratch.

Keep the template under ~100 lines. Put DSU, sieve, segment tree, modular int, and geometry in Sublime snippets (`Tools → Developer → New Snippet`) with tab triggers like `dsu`, `sieve`. One keystroke to summon, zero cost when unused.

---

## Troubleshooting

**`The settings file "res://Packages/CPParser/CPParser.sublime-settings" could not be opened`**

The menu points at `CPParser` but the folder is `CP Parser` (with a space). A packaging bug, harmless. Sublime resolves settings by *filename* across all packages, so your `Packages/User/CPParser.sublime-settings` override works regardless — just don't use the menu item. Renaming the folder fixes the menu but Package Control may revert it on update.

Diagnose what Sublime can actually see:

```python
sublime.find_resources("*.sublime-settings")
```

**`dbg()` prints nothing**

`-DLOCAL` is missing from your build system, or you're building with `Cmd+B` (Sublime's build) while expecting FastOlympicCoding's runner, or vice versa. They are separate compile paths with separate flags.

**Problems parse, but FastOlympicCoding shows no test cases**

The parser and FOC disagree on where test files live or what suffix they use. FOC expects `<filename>:tests` on macOS/Linux and `<filename>__tests` on Windows — the latter set via `"tests_file_suffix": "__tests"` in FOC's settings. Check what the parser actually wrote:

```bash
ls -la ~/cp/codeforces/<contest>/
```

**Apple Clang: `bits/stdc++.h` not found**

Not a real header — a GCC extension. Either `brew install gcc` and use `g++-14`, or create the header manually under your include path.

**Sanitizer errors on correct-looking code**

Usually genuine. `-D_GLIBCXX_DEBUG` flags out-of-range `vector` access that silently "works" without it. Read the trace before assuming a false positive.

---

## License

MIT. Take whatever's useful.
