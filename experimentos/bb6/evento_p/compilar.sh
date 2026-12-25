#!/bin/bash
# ./compilar.sh REPO_busy-beaver-explorer RUTA_A_Ventana111M.lean     (lean 4.34.0 en el PATH). Trabaja en una copia temporal.
# Ventana111M.lean esta en la rama claude/determined-gauss-22ag57, experimentos/bb6/etapas/lean/.
set -e
aqui="$(cd "$(dirname "$0")" && pwd)"; t="$(mktemp -d)"; L="$(dirname "$(readlink -f "$(command -v lean)")")/../lib/lean"
m='1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---'
cp -r "$1/tools/lean" "$t/tl"; LEAN=lean LEANLIB="$L" LEAN_CACHE=off bash "$t/tl/check.sh"
cp -r "$1/holdouts/$m/lean" "$t/m"; cp "$2" "$aqui/PrevioP.lean" "$t/m/"; mkdir -p "$t/m/out"; cd "$t/m"
for x in Machine MMachine MVisit MLayers MStage MirrorStage Ventana111M PrevioP; do echo "$x"; LEAN_PATH="$L:$t/tl/out:out" lean "$x.lean" -o "out/$x.olean"; done
grep -n sorry PrevioP.lean Ventana111M.lean && { echo "HAY sorry"; exit 1; }
echo TODO PASA
