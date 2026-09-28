# ax

A fast, lightweight CLI utility for competitive programmers to instantly scaffold C++ solution templates.

[![Build and Release](https://github.com/Sanskar-Awachar-commits/ax/actions/workflows/release.yml/badge.svg)](https://github.com/Sanskar-Awachar-commits/ax/actions/workflows/release.yml)
[![License: MIT](https://img.shields.io/badge/License-MIT-blue.svg)](LICENSE)
[![C++20](https://img.shields.io/badge/C%2B%2B-20-00599C?logo=c%2B%2B)](https://en.wikipedia.org/wiki/C%2B%2B20)

---

## Features

- **Customizable `template.cpp`**: Automatically searches for a template in the working directory, binary folder, or user config directory (`~/.config/ax/template.cpp`), with an embedded fallback.
- **CP Helpers Included**: Pre-configured with common competitive programming type aliases (`ll`, `ull`, `ld`, `pii`, `pll`, `vi`, `vll`), macros (`all`, `rall`, `sz`), and fast I/O setup.
- **Instant Template Generation**: Scaffolds clean, standard C++ boilerplate in milliseconds.
- **Automatic Problem Name Capitalization**: Automatically normalizes problem names (e.g., `ax 1899a` -> `1899A.cpp`).
- **Overwrite Protection**: Prevents accidental overwrites if a file already exists in the current directory.
- **Interactive & CLI Argument Modes**: Accepts problem names via command-line arguments or interactive prompt.
- **fetchd Compatible**: Fully compatible with the [`fetchd`](https://github.com/Sanskar-Awachar-commits/fetchd) auto-sync daemon.

---

## Generated Boilerplate Template

When executing `ax 111A`, `ax` produces `111A.cpp`:

```cpp
// g++ -O2 -std=c++20 111A.cpp -o 111A
#include <bits/stdc++.h>
using namespace std;

using ll = long long;
using ull = unsigned long long;
using ld = long double;
using pii = pair<int, int>;
using pll = pair<ll, ll>;
using vi = vector<int>;
using vll = vector<ll>;
using vpii = vector<pii>;
using vpll = vector<pll>;

#define all(x) (x).begin(), (x).end()
#define rall(x) (x).rbegin(), (x).rend()
#define sz(x) (int)(x).size()
#define pb push_back
#define fi first
#define se second

void solve() {
    
}

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);

    int t = 1;
    cin >> t;
    while (t--) {
        solve();
    }

    return 0;
}
```

---

## Template Customization

`ax` resolves `template.cpp` in the following order:

1. **Current Directory**: `./template.cpp`
2. **Executable Directory**: Same directory where `ax` is located
3. **User Config Directory**: `~/.config/ax/template.cpp` (or `~/.ax/template.cpp` / `%APPDATA%\ax\template.cpp` on Windows)
4. **Embedded Default**: Built-in fallback template if no external template file is found

Placeholders supported inside `template.cpp`:
- `{{PROBLEM_NAME}}`
- `{{PROBLEM}}`
- `{{NAME}}`
- `$PROBLEM_NAME$`
- `$PROBLEM$`

All placeholder occurrences will be replaced with the capitalized problem name upon generation.

---

## Installation

### Option 1: Automatic Sync with fetchd (Recommended)

If you use [`fetchd`](https://github.com/Sanskar-Awachar-commits/fetchd), add `ax` to your `config.json`:

```json
{
  "repo": "Sanskar-Awachar-commits/ax",
  "binary_name": "ax",
  "env": true,
  "build_command": "g++ -O3 -std=c++20 ax.cpp -o ax"
}
```

`fetchd` will automatically download the latest release binary for your platform or compile from source.

---

### Option 2: Prebuilt Binaries

Download standalone binaries directly from [GitHub Releases](https://github.com/Sanskar-Awachar-commits/ax/releases):

- **Linux**: `ax-linux`
- **macOS**: `ax-macos`
- **Windows**: `ax-windows.exe`

Move the executable into a folder located in your system `$PATH` (e.g., `~/bin`, `/usr/local/bin`, or `C:\Program Files`).

---

### Option 3: Build from Source

#### Prerequisites
- A C++ compiler supporting C++20 (`g++`, `clang++`, or MSVC).

#### Linux / macOS
```bash
git clone https://github.com/Sanskar-Awachar-commits/ax.git
cd ax
c++ -O3 -std=c++20 ax.cpp -o ax
sudo mv ax /usr/local/bin/
```

#### Windows (PowerShell / Command Prompt)
```powershell
git clone https://github.com/Sanskar-Awachar-commits/ax.git
cd ax
g++ -O3 -std=c++20 ax.cpp -o ax.exe
```

---

## Usage

### CLI Argument
```bash
ax 1899A
# Output: Successfully created 1899A.cpp
```

```bash
ax 1899b
# Output: Successfully created 1899B.cpp
```

### Interactive Prompt
```bash
ax
# Enter problem name (e.g., 111A): 2038C
# Output: Successfully created 2038C.cpp
```

---

## License

This project is licensed under the [MIT License](LICENSE).
