#!/usr/bin/env bash

# Set output styles of echo by tput.
RED=`tput setaf 1;`
BOLD=`tput bold;`
RESET=`tput sgr0;`

# Record the project root (the directory of this script) when sourced,
# so gcc_exec works from any sub-directory. Supports both bash and zsh.
if [ -n "${BASH_SOURCE[0]}" ]; then
	_GCC_EXEC_SCRIPT="${BASH_SOURCE[0]}"
elif [ -n "${ZSH_VERSION}" ]; then
	eval '_GCC_EXEC_SCRIPT="${(%):-%x}"'
else
	_GCC_EXEC_SCRIPT="${0}"
fi
GCC_EXEC_ROOT="$(cd "$(dirname "${_GCC_EXEC_SCRIPT}")" && pwd)"
unset _GCC_EXEC_SCRIPT

# Set compiling and executing by gcc in one alias function.
# Usage: gcc_exec <path-to-c-file-without-extension>
#   The executable is placed at <project-root>/exec/<path relative to project root>.
function gcc_exec() {
	if [ -z "${1}" ]; then	# Check whether the first parameter exist or not.
		echo "${RED}Please input the filename of ${BOLD}.c${RESET}"
		return 1
	fi

	local name="${1%.c}"	# Allow both "Sum" and "Sum.c".
	local src_dir
	src_dir="$(cd "$(dirname "${name}")" 2>/dev/null && pwd)"
	if [ -z "${src_dir}" ] || [ ! -f "${src_dir}/$(basename "${name}").c" ]; then
		echo "${RED}File not found: ${BOLD}${name}.c${RESET}"
		return 1
	fi
	local src="${src_dir}/$(basename "${name}")"	# Absolute path without .c.

	# Mirror the source path under exec/ if it is inside the project,
	# otherwise put the executable directly under exec/.
	local rel
	case "${src}" in
		"${GCC_EXEC_ROOT}"/*) rel="${src#${GCC_EXEC_ROOT}/}" ;;
		*) rel="$(basename "${src}")" ;;
	esac
	local out="${GCC_EXEC_ROOT}/exec/${rel}"

	mkdir -p "$(dirname "${out}")"	# Create exec/ and its sub-directories if not exist.

	if gcc -o "${out}" "${src}.c"; then
		"${out}"
	fi
}
