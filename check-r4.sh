#!/bin/sh
set -eu
cd "$(dirname "$0")"
build="$(mktemp -d)"
trap 'rm -rf -- "$build"' EXIT
n=0
for src in tests/*.c tools/test-genie*.c; do
    name="$(basename "$src" .c)"
    cc -std=gnu11 -O2 -Itools -I. -Idock "$src" -lm -o "$build/$name"
    "$build/$name"
    n=$((n+1))
done
test "$n" = 38
python3 tools/test-genie-mesh.py
printf '%s\n' 'All 38 C checks and the mesh geometry script passed.'
