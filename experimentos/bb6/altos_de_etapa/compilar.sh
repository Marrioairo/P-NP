#!/bin/bash
# ./compilar.sh REPO_busy-beaver-explorer      (lean 4.34.0 en el PATH). Trabaja en una copia temporal.
# Compila solo los archivos de los que dependen los certificados; Cascade.lean y Xlayer*.lean no se usan.
set -e
aqui="$(cd "$(dirname "$0")" && pwd)"; t="$(mktemp -d)"; L="$(dirname "$(readlink -f "$(command -v lean)")")/../lib/lean"
cp -r "$1/tools/lean" "$t/tl"; LEAN=lean LEANLIB="$L" LEAN_CACHE=off bash "$t/tl/check.sh"
for d in "$aqui"/1RB*/; do m="$(basename -- "$d")"; cp -r "$1/holdouts/$m/lean" "$t/$m"; cp "$d"*.lean "$t/$m/"; mkdir -p "$t/$m/out"; cd "$t/$m"
  for x in Machine Visit Layers Stage StageReduction $(cd "$d" && ls *.lean | sed 's/\.lean$//'); do echo "$m $x"; LEAN_PATH="$L:$t/tl/out:out" lean "$x.lean" -o "out/$x.olean"; done; done
echo TODO PASA
