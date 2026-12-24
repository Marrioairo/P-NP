# Cambios de etapa (BB(6), 9 maquinas): trabajo en curso

**Ninguna maquina esta decidida.** Lo unico demostrado son los altos de `lean/`; el resto es exploracion.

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
