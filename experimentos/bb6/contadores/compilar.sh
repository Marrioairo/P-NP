#!/bin/bash
# Compila Espacio.lean contra los archivos del otro equipo, ya compilados con su check.sh.
#   ./compilar.sh CARPETA_DEL_REPO_busy-beaver-explorer      (lean 4.34.0 en el PATH)
set -e
aqui="$(cd "$(dirname "$0")" && pwd)"
m="$1/holdouts/1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---/lean/out"
LEAN_PATH="$(dirname "$(command -v lean)")/../lib/lean:$1/tools/lean/out:$m" lean "$aqui/Espacio.lean"
