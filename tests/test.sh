#!/bin/sh
set -eu
cd "$(dirname "$0")/.."
src="$PWD"
work=$(mktemp -d)
trap 'rm -rf "$work"' EXIT
cc -O2 -std=gnu11 -Wall -Wextra -Werror tests/pad26.c -o "$work/pad" -ldl -lm -pthread
cd "$work"
./pad
node "$src/tests/web.cjs"
