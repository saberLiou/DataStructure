#!/bin/sh
# Link each skill in .ai/skills/ into every agent's skills directory,
# like `php artisan storage:link`. Run from anywhere: scripts/ai-link.sh
#
# Skills directory read by each agent, relative to the project root:
#   Claude Code       .claude/skills
#   Codex and others  .agents/skills
#
# POSIX sh only, so it runs in bash, zsh, dash and Git Bash on Windows.
set -eu

# On Windows (Git Bash/MSYS), make "ln -s" create a real symlink, or fail
# (enable Developer Mode), instead of silently copying the folder.
MSYS="${MSYS:-winsymlinks:nativestrict}"
export MSYS

root=$(cd "$(dirname "$0")/.." && pwd)
targets=".claude/skills .agents/skills"

# Skills: folders in .ai/skills/ that contain a SKILL.md.
skills=""
for d in "$root"/.ai/skills/*/; do
	[ -f "${d}SKILL.md" ] || continue
	skills="$skills $(basename "$d")"
done

is_skill() {
	case " $skills " in
	*" $1 "*) return 0 ;;
	esac
	return 1
}

for target in $targets; do
	dir="$root/$target"
	mkdir -p "$dir"

	# Remove links left behind by skills deleted or renamed in .ai/skills/.
	for path in "$dir"/*; do
		[ -L "$path" ] || continue
		name=$(basename "$path")
		case "$(readlink "$path")" in
		../../.ai/skills/*)
			if ! is_skill "$name"; then
				rm "$path"
				echo "removed  $target/$name"
			fi
			;;
		esac
	done

	for name in $skills; do
		path="$dir/$name"
		to="../../.ai/skills/$name"
		if [ -L "$path" ] && [ "$(readlink "$path")" = "$to" ]; then
			echo "exists   $target/$name"
			continue
		fi
		if [ -e "$path" ] && [ ! -L "$path" ]; then
			echo "skipped  $target/$name: a real file or folder is in the way" >&2
			continue
		fi
		rm -f "$path"
		ln -s "$to" "$path"
		echo "linked   $target/$name -> $to"
	done
done
