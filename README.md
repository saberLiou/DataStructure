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
└── gcc_exec.sh
```

In `c/`, shared code follows the Linux/GNU convention: headers in `include/`, implementations in `lib/`. Programs include them by name, e.g. `#include "input.h"`.

## gcc_exec.sh

A helper to compile and run a C program in one command. Works in **bash** and **zsh**.

### Setup

Load the `gcc_exec` function into your current shell (it must be `source`d, not executed):

```sh
$ source gcc_exec.sh
```

To load it automatically in every new terminal, add it to your shell config (e.g. `~/.zshrc`):

```sh
source /path/to/DataStructure/gcc_exec.sh
```

### Usage

```sh
$ gcc_exec <path-to-c-file>
```

The path can be relative to your current directory, and the `.c` extension is optional. You can run it from the project root or any sub-directory:

```sh
# From the project root
$ gcc_exec c/Basic_Concepts/Sum

# From a sub-directory
$ cd c/Basic_Concepts
$ gcc_exec Sum.c
```

It compiles with `-I c/include`, links all of `c/lib/*.c`, places the executable under `build/c/` in the project root mirroring the source path (e.g. `build/c/Basic_Concepts/Sum`), and then runs it immediately.