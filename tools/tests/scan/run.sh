#!/bin/sh
# psp5 – made by 08Weber
# Testar kategorierna i spelskanningen (src/scan.c) på datorn:  sh tools/tests/scan/run.sh
set -e
here=$(cd "$(dirname "$0")" && pwd)
src="$here/../../../src"
out=$(mktemp -d)
trap 'rm -rf "$out"' EXIT
cc -std=gnu99 -g -Wall -fsanitize=address,undefined -fno-sanitize-recover=all \
   -I "$here/inc" -I "$src" "$here/test.c" "$src/scan.c" "$src/sfo.c" -o "$out/test"
cd "$out" && ./test
