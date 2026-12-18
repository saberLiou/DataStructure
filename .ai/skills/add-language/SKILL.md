---
name: add-language
description: Use when adding a new programming language to the DataStructure repo, or when asked to create a language's directory, Dockerfile, compose service, GitHub Actions workflow or README, so it is wired up the same way as the existing C implementation.
---

# Add a Language

Each language is self-contained: its own directory, toolchain image, compose service, CI workflow and README. A new language must be registered in several places, or it cannot be started with `docker compose up -d <dir>`, is not checked by CI, or is missing from the README.

The examples below use the existing language **C**; substitute the new language's names for `c` / `C`. Read the C files named in each step before writing the new ones, and keep the same structure and comments.

## Naming

| Thing                                  | Form                                                     | C                      |
| -------------------------------------- | -------------------------------------------------------- | ---------------------- |
| Directory, compose service and profile | lower case, letters only                                 | `c`                    |
| Image                                  | `datastructure-<dir>`                                    | `datastructure-c`      |
| Workflow                               | `.github/workflows/<dir>.yml`, `name:` the language name | `c.yml`, `name: C`     |
| Code inside the directory              | the language's own conventions                           | `basic_concepts/sum.c` |

Ask the user for the language and, if not obvious, its build tool and formatter. Port the existing topics (`basic_concepts/`, `search_and_sort/`) only if asked.

## Steps

### 1. Directory `<dir>/`

Put the code in `<dir>/` with the language's usual build files. Like `c/Makefile`, it must provide these entry points, run from inside `<dir>/`, so the docs and CI look the same for every language:

| Entry point  | C (`c/Makefile`)    | Purpose                                 |
| ------------ | ------------------- | --------------------------------------- |
| build all    | `make`              | Compile everything                      |
| run one      | `make run P=<path>` | Build and run one program interactively |
| format       | `make format`       | Format all sources in place             |
| format check | `make format-check` | Fail if anything is unformatted (CI)    |

Build output must go to `../build/<dir>/` (the host's git-ignored `build/`), never into `<dir>/` itself. Add a formatter config in `<dir>/` (C: `c/.clang-format`).

### 2. Defaults `<dir>/defaults.env`

The service's defaults, mainly pinned tool versions. Copy the header comment of `c/defaults.env`. Plain `KEY=VALUE` lines only (no quotes, spaces or `export`): the file is sourced by `sh` in the Dockerfile, appended to `$GITHUB_ENV` in CI, and loaded by Compose for `${VAR}` in `<dir>/compose.yaml` (where the root `.env` overrides it). C:

```sh
CLANG_FORMAT_VERSION=20.1.8
```

Pin anything that would change results if it drifted, e.g. the formatter (and the compiler or SDK if the base image tag does not pin it).

### 3. Toolchain image `<dir>/Dockerfile`

Follow `c/Dockerfile`:

- Use an official glibc-based image (Debian/Ubuntu, or the language's official image built on them), not Alpine: glibc catches memory bugs that macOS hides, and matches CI.
- Read versions with `COPY defaults.env /tmp/defaults.env` + `RUN . /tmp/defaults.env && ...`.
- Keep only what is needed at the end (multi-stage builds), as C does by copying just the `clang-format` binary out of its PyPI wheel.
- End with the same user block, so files written to the mounted directory are owned by the host user:

  ```dockerfile
  ARG UID=1000
  ARG GID=1000
  RUN getent group "${GID}" >/dev/null || groupadd -g "${GID}" dev \
  	&& useradd -m -u "${UID}" -g "${GID}" -s /bin/bash dev
  USER dev

  WORKDIR /work/c
  CMD ["bash"]
  ```

  If the base image already has a user with UID 1000 (e.g. `ubuntu` in Ubuntu 24.04+ images), remove or reuse it first, or `useradd` fails.

### 4. Compose service `<dir>/compose.yaml`, included from `compose.yaml`

Copy `c/compose.yaml` (with its comments), identical except for the names. Paths stay relative to the project root, because the include sets `project_directory: .`. Every key matters:

```yaml
services:
  c:
    build:
      context: ./c
      args:
        UID: ${UID:-1000}
        GID: ${GID:-1000}
    image: datastructure-c
    profiles: [c]               # Its own profile: started when named or in COMPOSE_PROFILES.
    volumes:
      - ./c:/work/c             # Only its own directory.
    tmpfs:
      - /work/build:exec,mode=1777  # Build output in memory; "exec" or binaries cannot run.
    working_dir: /work/c
    hostname: c                 # Prompt: dev@c
    init: true                  # Stops promptly on "down".
    command: sleep infinity     # Stays up for "exec".
```

Then add an entry like C's to the `include` list of the root `compose.yaml`, keeping alphabetical order:

```yaml
include:
  - path: c/compose.yaml
    project_directory: .
    env_file: c/defaults.env
```

Do not put services, networks or volumes in the root `compose.yaml`; it only includes the languages.

### 5. Workflow `.github/workflows/<dir>.yml`

Copy `.github/workflows/c.yml` and replace `c` with `<dir>` everywhere: the header comment, `name`, both `paths` lists (`<dir>/**`, `!<dir>/**/*.md`, the root `compose.yaml`, the workflow file itself), the `defaults.env` path, the build `context`, `tags`, the cache `scope`, and the service in `docker compose run --rm -T <dir> ...`. Keep the two jobs:

- **Format**: installs the pinned formatter directly on the runner and runs the format check, for fast feedback.
- **Build**: builds `<dir>/Dockerfile` with the GHA layer cache and compiles everything in it via `docker compose run`.

### 6. README `<dir>/README.md`

Copy the section layout of `c/README.md`: Structure, Building and Running, Docker Service `<dir>`, Code Style (on the host **and** in the service, e.g. `docker compose exec c make format` / `docker compose run --rm c make format`), Continuous Integration. GitHub shows it when browsing `<dir>/`. Links to files outside `<dir>/` start with `../`.

### 7. README

- Add a row like C's to the **Languages** table, keeping alphabetical order:

  ```md
  | C | [`c/`](c) |
  ```

- Add the directory and workflow to **Project Structure**, next to C's.

## Files you do NOT touch

- `.gitignore`: `build/` already covers every language's host output.
- `.gitattributes`: LF line endings already apply to all files.
- `.env.example`: its `COMPOSE_PROFILES=*` already covers every language.
- Other languages' directories, Dockerfiles and workflows.

## Verify

Shown for C; use the new `<dir>` and its own entry points:

```sh
docker compose --profile '*' config --services   # Lists the new service
docker compose build c
docker compose run --rm c make                    # Build all
docker compose run --rm c make format-check       # Format check
docker compose up -d c && docker compose exec c bash   # Prompt: dev@c:/work/c$
docker compose --profile '*' down
```

Then push and check that both jobs of the new workflow pass, and that the other languages' workflows did not run (their `paths` do not match).

## Commit

Commit on `master`, following the history's style (lower case, ending with a period), e.g. for C:

```text
add C implementation with Docker service, CI and README.
```

## Common mistakes

| Mistake                                            | Effect                                                                       |
| -------------------------------------------------- | ---------------------------------------------------------------------------- |
| Service without `profiles`                         | Always active: every plain `up` starts it, `COMPOSE_PROFILES` cannot exclude it |
| tmpfs without `exec`                               | Compiled programs fail with "Permission denied"                              |
| Mounting the whole project instead of `./<dir>`    | Host and container builds share `build/` and get mixed up                    |
| No `dev` user in the Dockerfile                    | Prompt shows "I have no name!"; files on Linux owned by root                 |
| Formatter version only in the workflow             | Local (Docker) and CI formatting disagree                                    |
| Service written into the root `compose.yaml`       | Breaks the one-directory-per-language layout                                 |
| `<dir>/compose.yaml` not in the root `include`     | `docker compose up -d <dir>` says "no such service"                          |
| `.` in `<dir>/compose.yaml` meant as `<dir>/`      | Resolves from the project root and mounts the whole project; write `./<dir>` |
| Copied `c.yml` but left `c` in `paths` / `scope`   | Workflow runs on C changes, or shares C's build cache                        |
| Alpine base image                                  | musl hides memory bugs that glibc (and CI) catches                           |
