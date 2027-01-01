# Eventos de etapa que se detienen (BB(6), cuatro máquinas)

**No decide ninguna máquina.** Son cintas armadas a mano: no aparecen en la corrida desde la cinta en blanco, que se sepa.

La definición de evento (`Ev`), la ley de etapa y la reducción `not_halts_of_stage_changes` son del repositorio
fractal-geometry-explorer/busy-beaver-explorer; aquí se importan, no se copian. Las cintas salieron de una búsqueda al azar nuestra.

## Demostrado en Lean

Para cada máquina hay un evento `Ev` desde el que se detiene. Por tanto es falso que "de todo evento se llega a otro evento".

| Máquina 1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC… | Pasos | Con todas las palabras de 3+ dígitos |
|---|---|---|
| 0RE_1LA--- | 68 | sí, 1606 pasos |
| 0RA_0LE--- | 224 | no encontrado en 12,000 cintas |
| 0RA_0LB--- | 228 | no encontrado en 12,000 cintas |
| 0RE_0LC--- | 1310 | sí, 42457 pasos |

Axiomas: `propext` y `Quot.sound`. Sin `sorry` ni `native_decide`. Un simulador aparte da los mismos pasos.
Dos versiones alteradas a propósito (un paso menos, un dígito cambiado) no compilan.

## Qué aporta y qué ya se sabía

- **Ya se sabía (14 dic, otro equipo)** para 0RA_0LB---: 49 de 32,000 cadenas al azar se detienen. Calculado, no demostrado.
- **25 dic, otro equipo**, para 0RA_0LE--- y 0RA_0LB---: cintas concretas que se detienen (288 y 294 pasos) y conteos al azar
  (162 y 168 de 40,000). Calculado, no demostrado (`py/layout_halts.py`, su commit `c6062750`).
- **No lo encontramos reportado** hasta el 24 de diciembre para las otras tres, en su repositorio (commit a2d812c0) ni en la wiki de bbchallenge.
- **Foro de bbchallenge, revisado el 26 dic 2026** (`foro/`): los 84 temas y sus 428 mensajes; el último es del
  16 sep 2026. Ninguna de las cuatro máquinas aparece en ninguna de sus 1440 formas (renombres y espejo), ni sus ids
  (60779, 61234, 66280, 9169), ni "two-word sweeper", "F02" o "G11". En la wiki, la búsqueda de los ids, de las
  cuatro tablas (ya en forma normal) y de "two-word sweeper" da 0 resultados; la misma búsqueda sí encuentra la
  tabla de Antihydra, como control.
- **No revisado: Discord.** No se puede leer desde aquí. Como el foro no tiene mensajes desde septiembre, es probable
  que la conversación reciente esté ahí, así que "no lo encontramos" no significa "es nuevo".
- Su tabla pone el lema de las nueve máquinas en clase S ("perturbed runs of the lemma's own model never fail"). Esa medición
  se hizo en 0RE_1LE--- cambiando solo dígitos izquierdos, y ellos avisan que faltan las palabras cortas o vacías y que las otras ocho
  descansan en compartir la ley. Para estas cuatro, una prueba que valga para cualquier evento es imposible: tiene que usar
  algo de la corrida real.
- En 0RE_1LE--- y 0RE_0LA--- no hubo altos en 36,000 cintas al azar por máquina (hasta 100,000 pasos). No es una demostración.

Comprobar: `python3 comprobar.py` y `./compilar.sh CARPETA_DEL_REPO`.

## Otra máquina de la misma familia
`lema_111/` guarda cálculos, sin demostrar, sobre `1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---`: hasta 20 celdas, solo se
detiene si antes aparece `111` en la cinta. Un cálculo posterior del mismo equipo llega a 42 celdas y demuestra en Lean una
condición necesaria para detenerse: ver la [rama de etapas](https://github.com/Marrioairo/P-NP/tree/claude/determined-gauss-22ag57/experimentos/bb6/etapas), que también tiene cintas más cortas para tres de las
cuatro máquinas de arriba.
