# Data Structure

Implement several concepts of data structure, organized by language.

## Project Structure

```
DataStructure/
├── c/                    # C implementations
│   ├── include/          # Shared headers (.h): declarations, macros, include guards
│   ├── lib/              # Shared implementations (.c) of the headers in include/
│   ├── .clang-format     # Code style (Linux kernel style)
│   ├── Makefile
│   ├── basic_concepts/
│   └── search_and_sort/
├── build/                # Compiled output (git-ignored)
│   └── c/
└── README.md
```

In `c/`, shared code follows the Linux/GNU convention: headers in `include/`, implementations in `lib/`. Programs include them by name, e.g. `#include "input.h"`.

Following the [GNU naming conventions](https://www.gnu.org/prep/standards/html_node/Names.html), functions, variables, files and directories use lower-case `snake_case`; upper case is reserved for macros and enum constants.

## Building and Running (C)

The C code is built with `c/Makefile`, which follows the Makefile conventions of the [GNU Coding Standards](https://www.gnu.org/prep/standards/html_node/Makefile-Conventions.html). Compiled files go into `build/c/`, mirroring the source path (e.g. `build/c/basic_concepts/sum`); the source directory is never modified.

Run these from the project root (or drop `-C c` when inside `c/`):

```sh
$ make -C c                            # Build every program
$ make -C c basic_concepts/sum         # Build one program
$ make -C c run P=basic_concepts/sum   # Build one program and run it
$ make -C c clean                      # Remove build/c/
```

Standard GNU targets (`all`, `install`, `uninstall`, `clean`, `distclean`) and variables (`CC`, `CFLAGS`, `CPPFLAGS`, `LDFLAGS`, `prefix`, `bindir`, `DESTDIR`) are supported, e.g.:

```sh
$ make -C c CC=clang CFLAGS='-O0 -g'
```

Every program links all of `c/lib/*.c`, and header dependencies are tracked, so editing a `.h` rebuilds only what includes it.

## Code Style

Code follows the [Linux kernel coding style](https://www.kernel.org/doc/html/latest/process/coding-style.html), defined in `c/.clang-format`:

```sh
$ make -C c format         # Format all C sources in place
$ make -C c format-check   # Only check, without changing files (as CI does)
```

On macOS this uses the `clang-format` bundled with the Xcode Command Line Tools if none is on your `PATH`.

## Continuous Integration

GitHub Actions runs one workflow per language. [`.github/workflows/c.yml`](.github/workflows/c.yml) runs on pushes and pull requests that touch `c/`:

| Job | Command |
| --- | --- |
| Format | `make -C c format-check` |

## License

[MIT](LICENSE) © saberLiou
