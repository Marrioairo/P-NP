#!/bin/bash
# El calculo escribe en vivo/ (fuera de git). Esto copia los registros aqui,
# solo lineas completas. Con "restaurar" hace lo contrario tras un reinicio.
cd "$(dirname "$0")" && mkdir -p vivo
if [ "$1" = restaurar ]; then cp -n orbita.txt* inicio-?.txt* vivo/; exit; fi
for f in vivo/*; do
  n=$(tail -c 1 "$f" | wc -l)
  if [ -s "$f" ] && [ "$n" -eq 0 ]; then head -n -1 "$f"; else cat "$f"; fi > "$(basename "$f")"
done
