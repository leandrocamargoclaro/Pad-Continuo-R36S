#!/bin/sh
# Execute in an isolated folder, never touch the user's samples or presets.
set -eu
cd "$(dirname "$0")/.."
source_path="$(pwd)"
temp_dir="$(mktemp -d)"
trap 'rm -rf "$temp_dir"' EXIT
cc -O2 -Wall -Werror tests/engine.c -o "$temp_dir/engine" -ldl -lm
cd "$temp_dir"
./engine
node "$source_path/tests/web.cjs"
