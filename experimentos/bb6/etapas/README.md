# Cambios de etapa (BB(6), 9 maquinas): trabajo en curso

**No hay nada demostrado aqui.** Son programas de exploracion, sin segundo verificador.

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
