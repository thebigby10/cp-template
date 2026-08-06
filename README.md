# Competitive Programming Setup (macOS)

My competitive programming environment: **Sublime Text + FastOlympicCoding + CP Parser**, with a C++20 template and a stress-testing harness.

Lightweight by design — the whole stack is well under 100 MB and opens instantly, unlike a VS Code setup.

Written for macOS (Apple Silicon). Paths differ on Linux/Windows; those are noted where relevant.

## Contents

| File | Purpose |
|---|---|
| `template.cpp` | The C++20 template (readable, syntax-highlighted copy) |
| `template.txt` | Identical file — the `.txt` CP Parser expects for `SNIPPETS` |
| `cp.sublime-build` | Sublime build system |
| `stress.sh` | Random stress-testing harness |

---

## 1. Compiler

**Do not use the system `g++`.** On macOS it's a symlink to Apple Clang, which does not ship `bits/stdc++.h` — that header is a GCC extension, not standard C++.

```bash
brew install gcc
ls /opt/homebrew/bin/g++-*
```

Homebrew installs GCC **versioned** — `g++-16`, `g++-15`, etc. — never as bare `g++`. Note the exact name that command prints; every config below needs it. On Intel Macs the prefix is `/usr/local/bin/` instead of `/opt/homebrew/bin/`.

Verify against a real file:

```bash
/opt/homebrew/bin/g++-16 -std=gnu++20 -O2 -DLOCAL somefile.cpp -o /tmp/t && echo ok
```

Always use the **full path** in editor configs — Sublime does not inherit your shell's `PATH`.

> **Why GCC over Clang:** Codeforces runs GCC. Matching it means `__gcd`, `__builtin_popcount`, `__int128`, and `ext/pb_ds` behave identically locally and on the judge. `-D_GLIBCXX_DEBUG` also only works with libstdc++. Chasing a bug that only reproduces on the judge is miserable.

---

## 2. Sublime Text

Download from [sublimetext.com](https://www.sublimetext.com/), then install Package Control: `Cmd+Shift+P` → `Install Package Control`.

### Packages directory

Everything below lives here. Reach it via `Preferences → Browse Packages…`, or:

| OS | Path |
|---|---|
| macOS | `~/Library/Application Support/Sublime Text/Packages/` |
| Linux | `~/.config/sublime-text/Packages/` |
| Windows | `%APPDATA%\Sublime Text\Packages\` |

### Creating settings files

Sublime's console (`` Ctrl+` ``) is the least error-prone way — no path escaping, guaranteed correct directory:

```python
sublime.active_window().open_file(sublime.packages_path() + "/User/SomeFile.sublime-settings")
```

Sublime prints `Unable to open …` because the file doesn't exist yet, but it still opens a tab bound to that path. Paste your content and `Cmd+S` to create it.

---

## 3. FastOlympicCoding

The test runner: manages test cases, compiles, runs, diffs against expected output, and stress tests.

`Cmd+Shift+P` → `Package Control: Install Package` → **CppFastOlympicCoding**

### ⚠️ Settings filename — read this first

The package ships defaults as `FastOlympicCoding (OSX).sublime-settings`, but **your override must be named without the platform suffix**:

```
Packages/User/FastOlympicCoding.sublime-settings
```

The `(OSX)` / `(Linux)` / `(Windows)` convention is special-cased by Sublime for its own `Preferences` and **does not apply to third-party packages**. A plugin only gets platform-suffixed settings if it constructs the name itself, and this one does not.

Symptom if you get it wrong: `sublime.load_settings("FastOlympicCoding (OSX).sublime-settings")` returns your values correctly in the console, but the plugin keeps using its defaults. The file parses; the plugin just never asks for it. This is extremely confusing to debug — you can verify your settings are "loaded" and still have them ignored.

### ⚠️ `run_settings` replaces, it does not merge

`run_settings` is a JSON list. A User override **replaces the entire array**. Re-include every language you use — a C++-only override silently breaks Python and Java.

### Configuration

```json
{
    "contests_base": "~/Developer/CP",
    "stress_time_limit_seconds": 5,
    "run_settings": [
        {
            "name": "C++",
            "extensions": ["cpp"],
            "compile_cmd": "/opt/homebrew/bin/g++-16 '{source_file}' -std=gnu++20 -O2 -g -DLOCAL -Wall -Wextra -Wshadow -fsanitize=undefined -o '{file_name}'",
            "run_cmd": "./\"{file_name}\" {args}",
            "lint_compile_cmd": "/opt/homebrew/bin/g++-16 -std=gnu++20 -fsyntax-only '{source_file}' -I '{source_file_dir}'"
        },
        {
            "name": "Python",
            "extensions": ["py"],
            "compile_cmd": null,
            "run_cmd": "python3 '{source_file}'"
        }
    ]
}
```

Changes from the shipped defaults, and why:

- **`gnu++11` → `gnu++20`** — the template uses `enable_if_t`, `is_same_v` and digit separators, none of which compile under C++11. Keep the `gnu++` dialect rather than `c++`; it provides `__int128` and the `__builtin_*` family, matching Codeforces.
- **Full compiler path** — Sublime doesn't inherit shell `PATH`.
- **`-fsyntax-only` on the linter** — linting doesn't need codegen; this roughly halves keystroke lag.
- **Dropped `-debug` from `run_cmd`** — passes a stray argv the template ignores.
- **`stress_time_limit_seconds` 2 → 5** — sanitizers slow everything several-fold; 2s causes phantom TLEs during stress runs.
- **`python` → `python3`** — macOS has no bare `python`.
- **No `-fsanitize=address`, no `-D_GLIBCXX_DEBUG`** — GCC's AddressSanitizer is unreliable on macOS (Apple's toolchain expects Clang's runtime) and often fails at load with dyld errors. UBSan alone works fine. Try adding `address` back; if you get a *loader* error rather than a sanitizer report, that's why — drop it rather than debug it.

**`Cmd+Q` and reopen after any settings change.** The plugin reads `run_settings` at load, not per-run. Closing the window is not enough.

### Keybindings

| Action | macOS | Linux / Windows |
|---|---|---|
| Compile and run | `Ctrl+B` | `Ctrl+Alt+B` |
| New test | `Ctrl+Enter` | `Ctrl+Enter` |
| Delete test | `Ctrl+D` | `Ctrl+D` |
| Kill process | `Ctrl+C` | `Ctrl+X` |
| Run with debugger | `Ctrl+Shift+B` | *(macOS only)* |
| Toggle right panel | `Cmd+K, Cmd+P` | `Ctrl+K, Ctrl+P` |

Note: `Ctrl+B`, **not** `Cmd+B`. The latter is Sublime's own build command — a completely separate compile path with its own flags. Confusing the two is a common source of "I fixed the compiler but it's still broken."

---

## 4. CP Parser

Fetches problems and sample test cases into per-contest directories.

Installed at `Packages/CP Parser/` — **note the space in the folder name**. See Troubleshooting; it causes a cosmetic menu error.

### Configuration

Create `Packages/User/CPParser.sublime-settings`:

```json
{
    "CODEFORCES_DIR": "/Users/YOURNAME/Developer/CP/codeforces",
    "CODECHEF_DIR": "/Users/YOURNAME/Developer/CP/codechef",
    "EXTENSION": "cpp",
    "SNIPPETS": "/Users/YOURNAME/Developer/CP/template.txt"
}
```

Absolute paths only — `~` is not reliably expanded. Avoid spaces.

Create the directories yourself; the plugin does not:

```bash
mkdir -p ~/Developer/CP/codeforces ~/Developer/CP/codechef
cp template.txt ~/Developer/CP/template.txt
```

Verify the override took:

```python
print(sublime.load_settings("CPParser.sublime-settings").get("CODEFORCES_DIR"))
```

An empty string means the file didn't save where you think it did.

> **TODO — verify.** CP Parser exposes no `server-port` setting, so it appears to fetch by contest ID / URL rather than receiving from Competitive Companion. Confirm the actual invocation (right-click menu or command palette) and document it here.

---

## 5. Competitive Companion (optional)

Browser extension that parses problems from ~120 judges and pushes them to a listening tool. Available for Chrome and [Firefox](https://addons.mozilla.org/firefox/addon/competitive-companion/).

Only needed if you add a listener. **FastOlympicCoding does not speak Companion natively** — bridge it with [FastOlympicCodingHook](https://github.com/DrSwad/FastOlympicCodingHook):

1. Clone into the Packages folder, renamed to exactly `FastOlympicCodingHook`.
2. Set `template-file`, `parse-folder` (trailing slash required) and `server-port` in its settings.
3. Add that port to Competitive Companion's custom port list.
4. Restart Sublime.

---

## 6. Build system

`Tools → Build System → New Build System`, save as `cp.sublime-build`:

```json
{
    "shell_cmd": "/opt/homebrew/bin/g++-16 -std=gnu++20 -O2 -g -DLOCAL -Wall -Wextra -Wshadow -fsanitize=undefined \"$file\" -o \"${file_path}/${file_base_name}\"",
    "file_regex": "^(..[^:]*):([0-9]+):?([0-9]+)?:? (.*)$",
    "working_dir": "${file_path}",
    "selector": "source.c++"
}
```

This is **separate** from FastOlympicCoding's compile command. Both need the full GCC path; fixing one does not fix the other.

What the flags buy you:

- `-DLOCAL` — activates the `dbg()` macro. It compiles to nothing without this flag, so it is safe to leave debug prints in code you submit.
- `-fsanitize=undefined` — catches UB at runtime with a stack trace. Finds more bugs than any test-runner feature.
- `-Wshadow` — catches the classic local `n` shadowing a global `n`.
- `-Wall -Wextra` — catches unused variables, sign-comparison mistakes, missing returns.

Sanitizers cost 2–10× runtime. Fine for samples; use a plain `-O2` build when timing against a real limit.

### Precompiled header (optional, big win)

Recompiling `bits/stdc++.h` every run is most of your build time:

```bash
echo | /opt/homebrew/bin/g++-16 -std=gnu++20 -Wp,-v -x c++ - -fsyntax-only
```

That prints the include search paths. Find the `bits/stdc++.h` inside one of them, then:

```bash
/opt/homebrew/bin/g++-16 -std=gnu++20 -O2 -x c++-header /path/to/bits/stdc++.h
```

Cuts compile time roughly 70%. Regenerate after every GCC upgrade or you'll get stale-header errors.

---

## 7. The template

`template.cpp` provides:

- **Types** — `ll`, `ull`, `ld`, `pii`, `pll`, `minpq`
- **Constants** — `INF` (`0x3f3f3f3f`, safe to add two without overflow), `LINF`, `MOD`, `EPS`, `dx[]/dy[]`
- **`dbg(...)`** — prints line number, expressions and values to `stderr`, including containers and pairs. Compiles to nothing without `-DLOCAL`. Judges ignore `stderr`, so it's safe on submit.
- **`ckmin` / `ckmax`** — update-in-place min/max, returns whether a change happened
- **`power(b, e, m)`** — modular exponentiation
- **`rng` / `rnd(lo, hi)`** — seeded RNG for generators and randomized solutions
- **Fast I/O** and a multi-testcase `main`

### Check this every single problem

```cpp
int T = 1;
cin >> T;      // <-- DELETE for single-testcase problems
while (T--) solve();
```

Most Codeforces problems are multi-test; ICPC-style ones usually aren't. Get it wrong and the first integer is consumed as a test count, producing confusing garbage. Read the input format before writing anything.

### Fast I/O caveat

`ios::sync_with_stdio(false)` means you **cannot** mix `cin` with `scanf`, and you must use `'\n'` rather than `endl` on `cout` — `endl` flushes every call and destroys the entire benefit.

---

## 8. Stress testing

The highest-value habit here, and nothing in the editor does it for you.

Three programs in one directory:

- `sol.cpp` — your fast solution
- `brute.cpp` — obviously-correct slow solution
- `gen.cpp` — random small test, seeded from `argv[1]`

```bash
./stress.sh          # 1000 iterations
./stress.sh 5000
```

Stops at the first mismatch, prints input and both outputs, leaves the failing input in `in.txt`.

Keep generated cases **small** — `n ≤ 8`, values `≤ 10`. Tiny random tests find edge cases that large ones bury and samples never cover.

FastOlympicCoding has this built in too: name your generator `<name>__Generator.cpp` and run `FastOlympicCoding: Make Stress` from the command palette.

---

## 9. Snippets, not template bloat

Resist growing the template. A 300-line file with a full geometry library slows every file open, clutters every problem, and you'll still write the algorithm from scratch.

Keep the template under ~100 lines. Put DSU, sieve, segment tree, modular int and geometry in Sublime snippets (`Tools → Developer → New Snippet`) with tab triggers like `dsu`, `sieve`. One keystroke to summon, zero cost when unused.

---

## Troubleshooting

### `fatal error: 'bits/stdc++.h' file not found`

You're compiling with Apple Clang. Tell-tale: Clang ends with `1 error generated.` while GCC says `compilation terminated.` and prefixes `In file included from…`.

Fix in **all** places that compile — they're independent:

1. `Packages/User/cp.sublime-build` → full GCC path
2. `Packages/User/FastOlympicCoding.sublime-settings` → `compile_cmd` **and** `lint_compile_cmd`

Then `Cmd+Q` and reopen.

Isolate the layer first — this splits the problem cleanly in two:

```bash
/opt/homebrew/bin/g++-16 -std=gnu++20 -O2 -DLOCAL yourfile.cpp -o /tmp/t && echo ok
```

`ok` means the toolchain is fine and it's purely an editor-config problem. Failure means the Homebrew install is the issue.

### Settings look correct but the plugin ignores them

The single most time-wasting failure in this stack. Checklist in order:

1. **Filename** — `FastOlympicCoding.sublime-settings`, *not* the `(OSX)` variant. See §3.
2. **Full quit** — `Cmd+Q`, not window close.
3. **Valid JSON** — a trailing comma makes Sublime silently fall back to defaults.
4. **Actually saved** — `open_file` creates a tab, not a file. `Cmd+S`.

Confirm what's live:

```python
s = sublime.load_settings("FastOlympicCoding.sublime-settings")
print(s.get("run_settings")[0]["compile_cmd"])
```

Note this proves the *file* parses, not that the *plugin* reads that name — which is exactly why #1 is so hard to catch.

If it still misbehaves, read the source for the filename it actually requests:

```bash
cd ~/Library/Application\ Support/Sublime\ Text/Packages/CppFastOlympicCoding
grep -rn "settings_file" *.py
```

### `The settings file "res://Packages/CPParser/CPParser.sublime-settings" could not be opened`

Cosmetic. The menu points at `CPParser` but the folder is `CP Parser` (with a space) — a packaging bug.

Sublime resolves settings by *filename* across all packages, so `Packages/User/CPParser.sublime-settings` works regardless. Just don't use the menu item. Renaming the folder fixes the menu, but Package Control may revert it on update.

See what Sublime can actually find:

```python
sublime.find_resources("*.sublime-settings")
```

### `dbg()` prints nothing

`-DLOCAL` is missing from whichever path compiled it — remember `Cmd+B` and `Ctrl+B` use different configs.

### Problems parse, but FastOlympicCoding shows no test cases

Parser and FOC disagree on test-file location or suffix. FOC expects `<filename>:tests` on macOS/Linux and `<filename>__tests` on Windows (set via `"tests_file_suffix": "__tests"`). Check what was written:

```bash
ls -la ~/Developer/CP/codeforces/<contest>/
```

### Python or Java stopped working

Your `run_settings` override replaced the whole array. Re-add their entries. See §3.

### Sanitizer errors on correct-looking code

Usually genuine. Read the trace before assuming a false positive. The exception is a **dyld / loader** error on macOS — that's GCC's ASan being incompatible with Apple's runtime, not a bug in your code. Drop `address` from `-fsanitize`.

---

## Known limitations

CppFastOlympicCoding hasn't been meaningfully updated in ~4 years. It works, but expect rough edges like the settings-filename issue above and no native Competitive Companion support.

If this stack becomes more maintenance than it's worth, [Red Panda C++](https://sourceforge.net/projects/redpanda-cpp/) is a lightweight Qt IDE with a built-in test-case runner, native Competitive Companion support, and a working GDB debugger out of the box.

---

## License

MIT. Take whatever's useful.
