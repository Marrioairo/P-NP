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
- **No lo encontramos reportado** para las otras tres, en su repositorio (commit a2d812c0) ni en la wiki de bbchallenge.
  No se revisó el foro ni Discord.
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
