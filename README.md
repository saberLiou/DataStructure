# Data Structure

Implement several concepts of data structure, organized by language.

## Project Structure

```
DataStructure/
├── c/                    # C implementations
│   ├── include/          # Shared headers (.h): declarations, macros, include guards
│   ├── lib/              # Shared implementations (.c) of the headers in include/
│   ├── .clang-format     # Code style (Linux kernel style)
│   ├── Dockerfile        # Toolchain image: gcc, make, clang-format
│   ├── tool-versions.env # Pinned tool versions, shared by Dockerfile and CI
│   ├── Makefile
│   ├── basic_concepts/
│   └── search_and_sort/
├── build/                # Compiled output (git-ignored)
│   └── c/
├── compose.yaml          # One Docker service per language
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

## Running in Docker

To build and run without installing a toolchain, on macOS, Windows or Linux, use Docker. Each language is a separate service in `compose.yaml` with its own image (`c/Dockerfile` for C).

- **Source code** (`c/`) is mounted into the container, so edits on the host are seen immediately: just run `make` again, no image rebuild needed. Rebuild the image (`docker compose build c`) only after changing `c/Dockerfile` or `c/tool-versions.env`.
- **Build output** stays in the container's memory (tmpfs), not in the host's `build/`. Binaries built in the container (Linux) and on the host (e.g. macOS) are kept apart, so switching between them never needs `make clean`, and nothing is left on your machine once the container stops. Builds are incremental while a container is running (`up -d` + `exec`); each `run --rm` starts from a clean build.

Services only start when named, so you choose which languages to bring up:

```sh
$ docker compose up -d c                               # Start the C environment
$ docker compose exec c make run P=basic_concepts/sum  # Run a command in it
$ docker compose exec c bash                           # Or open a shell
$ docker compose --profile '*' down                    # Stop all languages
```

For a one-off command without keeping a container running:

```sh
$ docker compose run --rm c make run P=basic_concepts/sum
```

The container runs as a user named `dev` with UID/GID 1000 by default, so files it writes to `c/` (e.g. with `make format`) are not owned by root. On Linux, if your IDs differ, create a `.env` file (git-ignored) and rebuild the image:

```sh
$ printf 'UID=%s\nGID=%s\n' "$(id -u)" "$(id -g)" > .env
$ docker compose build c
```

`.gitattributes` keeps every text file on LF line endings, so a Windows checkout still works inside the Linux container.

## Code Style

Code follows the [Linux kernel coding style](https://www.kernel.org/doc/html/latest/process/coding-style.html), defined in `c/.clang-format`:

```sh
$ make -C c format         # Format all C sources in place
$ make -C c format-check   # Only check, without changing files (as CI does)
```

On macOS this uses the `clang-format` bundled with the Xcode Command Line Tools if none is on your `PATH`.

## Continuous Integration

GitHub Actions runs one workflow per language. [`.github/workflows/c.yml`](.github/workflows/c.yml) runs on pushes and pull requests that touch `c/` or `compose.yaml`:

| Job | What it does |
| --- | --- |
| Format | `make -C c format-check`, directly on the runner for fast feedback |
| Build | Builds `c/Dockerfile` (with layer caching) and runs `make` in it, the same as `docker compose run c make` locally |

Tool versions (e.g. clang-format) are pinned once in `c/tool-versions.env` and read by both `c/Dockerfile` and the workflow, so local and CI results match. To upgrade a tool, change it there.

## License

[MIT](LICENSE) © saberLiou
