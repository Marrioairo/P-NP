# M = 1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC--- (espejo de 1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---)

**Nada de esto esta demostrado.** Son calculos con programas propios.

- `visita.c` (`./visita 20`): la cabeza entra por la derecha a una mitad izquierda (blanco despues de 20 celdas) en A, C, D o E.
  Si no contiene `111`, no hay ningun alto: 223,317 cintas por estado, exhaustivo. Con `1111` prohibido en lugar de `111` si hay altos.
- `rachas.c`: exhaustivo a 17 celdas, con racha de entrada de hasta 5: en una visita la racha mas larga de unos crece como maximo 1.
- La ausencia de `111` NO se conserva: 25,451 de 223,317 salen con `111` al entrar en A. No es un invariante por si sola.
- `real.c` (`./real 8000000000`): en 8*10^9 pasos desde blanco la cabeza entra 9 veces, moviendose a la izquierda, en una racha de 3 unos, y ninguna en una de 4.

Consecuencia, si el primer punto vale para todo largo: M solo puede detenerse si antes aparecio `111` en la cinta. Razon: el alto lee
un 1 al que se llego por la izquierda; esa celda no es nueva, asi que la cabeza ya habia cruzado su borde derecho.
