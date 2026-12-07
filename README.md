# Data Structure

Implement several concepts of data structure in **C**.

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
$ gcc_exec codes/Basic_Concepts/Sum

# From a sub-directory
$ cd codes/Basic_Concepts
$ gcc_exec Sum.c
```

The executable is always placed under `exec/` in the project root, mirroring the source path (e.g. `exec/codes/Basic_Concepts/Sum`), and then run immediately.