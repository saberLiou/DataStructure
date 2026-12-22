# C

This directory holds the C implementations. This page covers the C-specific structure, conventions, build, Docker service, code style and CI. For what applies to every language, see the [project README](../README.md).

## Structure

```
c/
├── include/          # Shared headers (.h): declarations, macros, include guards
├── lib/              # Shared implementations (.c) of the headers in include/
├── basic_concepts/   # Programs, one main() per .c file
├── search_and_sort/
├── .clang-format     # Code style (Linux kernel style)
├── Dockerfile        # Toolchain image: gcc, make, clang-format
├── compose.yaml      # Docker Compose service "c", included by the root compose.yaml
├── defaults.env      # Pinned tool versions and service defaults, shared by Dockerfile and CI
├── README.md         # This page
└── Makefile
```

Shared code follows the Linux/GNU convention: headers in `include/`, implementations in `lib/`. Programs include them by name, e.g. `#include "input.h"`.

Following the [GNU naming conventions](https://www.gnu.org/prep/standards/html_node/Names.html), functions, variables, files and directories use lower-case `snake_case`; upper case is reserved for macros and enum constants.

## Building and Running

The code is built with `c/Makefile`, which follows the Makefile conventions of the [GNU Coding Standards](https://www.gnu.org/prep/standards/html_node/Makefile-Conventions.html). Compiled files go into `build/c/`, mirroring the source path (e.g. `build/c/basic_concepts/sum`); the source directory is never modified. The code is compiled as C17 with GNU extensions (`-std=gnu17`).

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

## Docker Service `c`

To build and run without installing gcc, make or clang-format, use the `c` service, defined in `c/compose.yaml` (see [Docker](../README.md#docker) for how services work). Its working directory is `c/`, so `make` needs no `-C c`:

```sh
$ docker compose up -d c                               # Start the C environment
$ docker compose exec c make run P=basic_concepts/sum  # Build and run a program
$ docker compose exec c bash                           # Or open a shell: dev@c:/work/c$
$ docker compose down c                                # Stop it
```

For a one-off command without keeping a container running:

```sh
$ docker compose run --rm c make run P=basic_concepts/sum
```

- Edits to `c/` on the host are seen immediately; just run `make` again. Rebuild the image (`docker compose build c`) only after changing `c/Dockerfile`, `c/defaults.env`, or `UID`/`GID` in `.env`.
- Build output stays in the container's memory, apart from the host's `build/c/`, so host (e.g. macOS) and container (Linux) binaries never mix. It is incremental while the container is running (`up -d` + `exec`), and gone once it stops.

## Code Style

Code follows the [Linux kernel coding style](https://www.kernel.org/doc/html/latest/process/coding-style.html), defined in `c/.clang-format`. Never split user-visible strings, so messages stay greppable.

On the host:

```sh
$ make -C c format         # Format all C sources in place
$ make -C c format-check   # Only check, without changing files (as CI does)
```

On macOS this uses the `clang-format` bundled with the Xcode Command Line Tools if none is on your `PATH`.

In the `c` service, with the exact clang-format version CI uses and nothing to install:

```sh
$ docker compose exec c make format              # With "docker compose up -d c" running
$ docker compose exec c make format-check
$ docker compose run --rm c make format          # Or one-off, without "up"
```

Formatted files are written back to your `c/` and owned by you (the container's `dev` user has your UID/GID; see [Docker](../README.md#docker)).

## Continuous Integration

[`.github/workflows/c.yml`](../.github/workflows/c.yml) runs on pushes and pull requests that touch `c/` (except Markdown files, such as this page) or the root `compose.yaml`:

| Job | What it does |
| --- | --- |
| Format | `make -C c format-check`, directly on the runner for fast feedback |
| Build | Builds `c/Dockerfile` (with layer caching) and runs `make` in it, the same as `docker compose run c make` locally |

Tool versions (e.g. clang-format) are pinned once in `c/defaults.env` and read by both `c/Dockerfile` and the workflow, so local and CI results match. To upgrade a tool, change it there.
