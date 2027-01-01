# Máquina 55410: el evento P (25 dic 2026)

`1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---` (bbchallenge 55410). **Sigue sin decidirse.** Esta carpeta cierra el intento de
demostrar que el evento P nunca ocurre: no se logró, y aquí queda lo que sí salió.

Se trabaja en espejo con los estados renombrados: M = `1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---` (`MirrorStage.lean`, del
otro equipo). P es el de `Ventana111M.lean` (rama `claude/determined-gauss-22ag57`, carpeta `experimentos/bb6/etapas/lean/`):
el estado B lee 0, con `11` a su derecha y 1 a su izquierda. Ahí está demostrado que toda parada de M pasa antes por P.

## Demostrado en Lean (`PrevioP.lean`)

Sin `sorry`; solo usa el axioma `propext`. Es una lectura de la tabla hacia atrás:

- `pre_P`: un paso antes de P, A lee 0 con `011` a su derecha, o D lee 1 con `011` a su derecha.
- `pre_DPre`: en el caso de D, un paso antes C está sobre la segunda celda de cuatro unos seguidos (`1[1]11`).
- `pre_APre`: en el caso de A, un paso antes C lee 0 con `0011` a su derecha.

No dice que P no ocurra.

Comprobar (Lean 4.34.0 en el PATH; el repositorio de busy-beaver-explorer en el commit a2d812c0):

```bash
./compilar.sh RUTA/busy-beaver-explorer RUTA/etapas/lean/Ventana111M.lean
```

## Calculado en la corrida real (no demostrado)

`precursores.c` (`./precursores 2000000000 0`, arranca en A como el `init` de Lean; con `1` arranca en B; mismos números):

| en 2*10^9 pasos de M | veces |
|---|---|
| P | 0 |
| C sobre la segunda celda de `1111` (antes del caso D) | 0 |
| C lee 0 con `0011` a la derecha (antes del caso A) | 0 |
| tres y cuatro pasos antes del caso A (E o F en `0[0]011`; A en `00[1]11`; B o E en `[1]0011`), derivados a mano | 0 |
| A lee 0, luego 0, luego `01` | 71,428,491 |
| A lee 0, luego 0, luego `10` | 35,714,360 |
| A lee 0, luego 0, luego `11` | 0 |

La corrida pasa todo el tiempo a una celda de P y nunca llega.

`ventanas_der.c` (`./ventanas_der 1000000000 997`: una muestra de 1 de cada 997 pasos): dentro de la parte usada, a la derecha
de la cabeza nunca aparecen `111`, `0011`, `11001` ni `001001` (leídas desde la cabeza hacia fuera). `ventanas_izq.c` hace
lo mismo a la izquierda; su lista incluye `111`, que sí aparece 9 veces en 8*10^9 pasos (lo midió el chat B), así que esa
lista es solo de la muestra.

## Lo que no funcionó

`ventanas.cpp` (`./ventanas a b 111 0011 11001 001001`): busca un invariante con esas ventanas prohibidas a la derecha y la
cinta exacta en `a` celdas a la izquierda y `b` a la derecha. No cierra: aparecen pasos que crean una ventana prohibida, y
crecen al agrandar la ventana (12, 80, 576 y 2,816 con a+b = 9, 12, 15 y 18). `ventanas2.cpp` agrega ventanas prohibidas a la
izquierda (con el defecto ya dicho de `111`) y tampoco cierra (207, 295 y 1,305 hasta 10+10).

Es la misma razón por la que fallaron los dos intentos del chat B (certificados regulares y secuencias de cruce): una regla
con memoria fija no lleva la cuenta de los contadores binarios de la mitad izquierda.

## Conclusión (inferencia, no demostrada)

P no es un atajo. Dentro de una etapa el otro equipo ya demostró que la máquina no se detiene (`chain_event`), así que P
solo podría ocurrir durante un cambio de etapa, que es justo la parte abierta (`StageChanges` en su `StageReduction.lean`).
Demostrar que P no ocurre cuesta lo mismo que resolver los cambios de etapa. Aquí se cierra este camino.

## Actualización (1 de enero de 2027)
El otro equipo publicó entre el 25 y el 27 de diciembre (commit `9783741a`) una reducción en Lean para esta máquina que no usa
el evento P: si un programa sobre dígitos y separadores nunca se atora, no se detiene (`not_halts_of_program`, `lean/Front.lean`). Falta
demostrar que nunca se atora. Es trabajo de ellos y no lo recompilamos. Quien retome la máquina debería empezar por ahí.

Crédito: el método de ventana y la forma de etapa son de fractal-geometry-explorer/busy-beaver-explorer; aquí se importan,
no se copian. Trabajo de Carlos Mario Aguilar Castro (MAR), estudiante de Ingeniería en Ciberseguridad del TecNM, con ayuda de Claude. Nadie externo lo ha revisado.
