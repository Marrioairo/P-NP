#!/bin/bash
# Recalcula las reglas 0 a 6*10^13 en tres tramos a la vez. Los puntos de
# arranque son los publicados por el otro equipo; comprobar.py exige que cada
# tramo termine donde empieza el siguiente. Se puede cortar y repetir.
cd "$(dirname "$0")" && ./guardar.sh restaurar
P=200000000000
nice ./target/release/tienda vivo/inicio-1.txt 20000000000000 $P 1 0 0 &
nice ./target/release/tienda vivo/inicio-2.txt 40000000000000 $P 21791717891646 3083227178433 20000000000000 &
nice ./target/release/tienda vivo/inicio-3.txt 60000000000000 $P 20201559542734 52930204078867 40000000000000 &
wait
