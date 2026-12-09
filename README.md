# Data Structure

Implement several concepts of data structure, organized by language.

## Project Structure

```
DataStructure/
├── c/                    # C implementations
│   ├── include/          # Shared headers (.h): declarations, macros, include guards
│   ├── lib/              # Shared implementations (.c) of the headers in include/
│   ├── Basic_Concepts/
│   └── Search_and_Sort/
├── build/                # Compiled output (git-ignored)
│   └── c/
└── .clang-format         # Code style (Linux kernel style)
```

In `c/`, shared code follows the Linux/GNU convention: headers in `include/`, implementations in `lib/`. Programs include them by name, e.g. `#include "input.h"`.

## Building and Running (C)

The C code is built with `c/Makefile`, which follows the Makefile conventions of the [GNU Coding Standards](https://www.gnu.org/prep/standards/html_node/Makefile-Conventions.html). Compiled files go into `build/c/`, mirroring the source path (e.g. `build/c/Basic_Concepts/Sum`); the source directory is never modified.

Run these from the project root (or drop `-C c` when inside `c/`):

```sh
$ make -C c                            # Build every program
$ make -C c Basic_Concepts/Sum         # Build one program
$ make -C c run P=Basic_Concepts/Sum   # Build one program and run it
$ make -C c clean                      # Remove build/c/
```

Standard GNU targets (`all`, `install`, `uninstall`, `clean`, `distclean`) and variables (`CC`, `CFLAGS`, `CPPFLAGS`, `LDFLAGS`, `prefix`, `bindir`, `DESTDIR`) are supported, e.g.:

```sh
$ make -C c CC=clang CFLAGS='-O0 -g'
```

Every program links all of `c/lib/*.c`, and header dependencies are tracked, so editing a `.h` rebuilds only what includes it.

## Code Style

Code follows the [Linux kernel coding style](https://www.kernel.org/doc/html/latest/process/coding-style.html), defined in `.clang-format`. Format all C sources with:

```sh
$ make -C c format
```

On macOS this uses the `clang-format` bundled with the Xcode Command Line Tools if none is on your `PATH`.
