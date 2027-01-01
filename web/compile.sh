#!/bin/sh
# From a checkout with Zig 0.13.0. Public build omits the 26 recording buffers.
set -eu
cd "$(dirname "$0")"
set -- "${1:-synth.wasm}" "${2:-}"
if [ "$2" = samples ]; then
 extra="-Wl,--export=reserveNote -Wl,--export=noteReady"
else
 extra=""
fi
"${ZIG:-zig}" cc -O3 -s -target wasm32-wasi -mexec-model=reactor -ffunction-sections -fdata-sections \
  -Wl,--gc-sections -Wl,--export=init -Wl,--export=render -Wl,--export=set -Wl,--export=reading \
  $extra synth.c -o "$1" -lm
