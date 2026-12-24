# Cambios de etapa (BB(6), 9 maquinas): trabajo en curso

**Ninguna maquina esta decidida.** Lo unico demostrado es lo de `lean/`; el resto es calculo u observacion.

## Demostrado en Lean: eventos legales que se detienen (24 dic 2026)

En tres de las nueve maquinas hay cintas con la forma de etapa exacta (tope a la izquierda, blanco mas alla) que se detienen:

| maquina `1RB0LE_1LC0RE_0RA0LD_1LA1LF_...` | cinta, estado A en `[ ]` | pasos |
|---|---|---|
| `0LC0RE_0LC---` | `101100100101010[0]1101` | 135 |
| | `10110010010[0]110001011010` (solo Z vacia) | 199 |
| `0LC0RE_1LA---` | `10100110[0]1101` | 74 |
| | `10110110[0]110001011010` (solo Z vacia) | 166 |
| `0LC0RA_0LE---` | `10110010110[0]1101` | 87 |
| | `10110010[0]110001011000` (solo Z vacia) | 140 |

`pasos` = pasos dados antes de leer la transicion de alto (la cuenta de bbchallenge es uno mas).
Consecuencia (`not_every_event_returns`): el lema es falso si se pide para todo evento. **No** dice que la maquina se detenga
desde la cinta en blanco, ni contradice `not_halts_of_stage_changes`, que solo habla de los eventos de la corrida real.
Cada fila es la de menos celdas de su tipo que halla `enumera.cpp` con limite de 20000 pasos.

Comprobar: `python3 -I verifica_altos.py`; en Lean 4.34.0, compilar la carpeta `lean/` de cada maquina en
busy-beaver-explorer y despues `lean/AltoH9169.lean`, `AltoH60779.lean`, `AltoH61234.lean` (con esa carpeta y `tools/lean/out` en LEAN_PATH).

Antecedente, de ese equipo: el 14 de diciembre ya vieron 49 altos de 32000 cadenas al azar en `...0LC0RA_0LB---`.

Calculado, no demostrado: en M y en `...1LF_0LC0RE_0LA---`, `...1LF_0LC0RE_1LE---` y `...0LF_0LC0RA_0RE---`, ninguno de los 558705 eventos
estrictos de hasta 32 celdas se detiene en 20000 pasos.

## Demostrado en Lean: la condicion que falta en M se recorta (24 dic 2026)

M = `1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---`, el espejo de `1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---`. `lean/RelecturaM.lean`,
sin `sorry`, sobre la definicion de evento (`Ev`) y la reduccion del otro equipo:

- `reread`: un evento con Z vacia y dos o mas items vuelve a ser evento en 5 pasos, tres celdas a la derecha. Q pasa a leerse como Z.
- `reread_last`: lo mismo con un solo item si la cinta que sigue empieza con 101.
- `z_true`: si Z empieza con 1, en 8 pasos vuelve a ser evento y ese digito pasa a la izquierda como separador.
- `not_halts_of_end_changes`: basta pedir el lema en dos casos: (i) el final de la cadena (Z vacia, un item, no sigue 101) y
  (ii) Z empieza con 0, donde el lado derecho siempre tiene ley y solo puede fallar el acarreo de la izquierda.

Cuidado con lo que vale: el `Ev` de la reduccion admite cualquier cinta mas alla del ultimo item, asi que releer pasa la dificultad
al siguiente evento, no la elimina. En una muestra de 499 cambios reales, 464 tienen Z vacia y dos o mas items.

## Calculado en M: tabla de la onda de regreso (24 dic 2026)

Punto de partida, de ese equipo (`mreturn_hit.py`): donde gira la onda segun las fases; acierta 217 de 233 regresos y deja abiertos los
items con P vacia. Aqui la regla se completa con el estado de entrada y las longitudes: `tabla_onda.json`, 259 renglones
(entrada, a, b, Q vacia o no, |P| en 0,1,2,3+) -> estado de salida.

- Ningun renglon es ambiguo y la lista no crece de 32000 a 100000 cadenas construidas (`regla.py`).
- Prueba con otras 100000 cadenas mas largas: 100000 aciertos.
- Corrida real (`clasifica.py`, `contra_real.py`): ninguna diferencia.
- Si la onda gira en un item casi siempre es un regreso; si cruza toda la cadena siempre fue celda nueva. Hay excepciones a lo primero
  (una segunda onda), contadas por `contra_real.py`.
- Las firmas completas de los cambios si crecen al doblar etapas; lo que crece son repeticiones dentro de la ley ya demostrada por ellos.

`vuelve.py`: 12000 acarreos al azar por el final, con cinta blanca en los dos lados, llegan todos a otro evento estricto en menos de 4000 pasos.

Mitad izquierda (`mitad_izquierda.py`, exhaustivo hasta 15 celdas): toda cinta que visitada en A acaba en alto contiene `111`.

## Exploracion

La reduccion `not_halts_of_stage_changes` y la forma de etapa son del repositorio
fractal-geometry-explorer/busy-beaver-explorer (commit a2d812c0). No se copian sus archivos.

M = `1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---` es `1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---` en espejo y renombrada.

- `azar.c`: cintas de etapa al azar; cuenta altos.
- `extremo.cpp`: igual, con el extremo izquierdo 1^k; mide si k crece.
- `real.c`: evolucion del extremo en la corrida real.
- `aprende.cpp`, `fase.cpp`: buscan un invariante regular. Ningun certificado hasta hoy.
- `corto.cpp`: camino abstracto corto a un alto. `cruce.cpp`: mezcla mitades de cintas de la misma clase.

Calculado: 0 altos en 27000 cintas con extremo normal (M y otras tres tablas); 153 de 6000 con el extremo 1^4 puesto a mano (M).
Sin verificar: que una cinta con extremo normal pueda llegar sola a 1^4 y detenerse.
