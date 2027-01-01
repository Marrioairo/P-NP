# BB(6): reproduccion de la maquina 8084

El resumen de todo el trabajo en BB(6) esta en [`REPORTE.md`](REPORTE.md).

**Que es.** `1RB1LC_1LC1RD_1LA0LB_0RB1RE_1RF0RA_---0RC` es una de las 515
maquinas de la lista de pendientes de BB(6) del 29 de noviembre de 2026, y seguia en la del 25 de diciembre (465).
Ya no esta en la del 31 de diciembre (436): su alto quedo demostrado.
El repositorio
[busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer)
(commit `050be45`) calculo que **se detiene** tras unos 3.47*10^41 pasos. Su
prueba en Coq, [busycoq PR 120](https://github.com/ccz181078/busycoq/pull/120),
no estaba fusionada el 22 de diciembre de 2026; se acepto el 30 de diciembre
como [PR 163](https://github.com/ccz181078/busycoq/pull/163).

**Que aportamos.** Una reproduccion independiente, con un motor propio.
**No es un descubrimiento nuestro** ni decide BB(6).

## La regla
A(a, b) es la cinta `1^a 0 C> 1^b`. Desde la cinta en blanco se llega a A(2, 9)
en 52 pasos. Despues:

| caso | siguiente |
|---|---|
| b = 3 | **se detiene** (11 pasos) |
| b = 2 | A(a-3, 7) |
| a >= b | A(a-b+1, 2b+3) |
| b = a+1 | A(4, 2a+4) |
| b = a+2 | A(1, 2a+7) |
| b = a+3, a impar | A(2a+1, 9) |
| a par | A(2a+4, b-a-1) |
| a impar | A(2a+3, b-a) |

La regla y su demostracion en Lean para todo a y b (`halts_iff_rules`) **son del
otro equipo**. Nosotros la comprobamos contra la maquina literal para a <= 40 y
b <= 90, con el numero exacto de pasos (`test_maquina.py`).

## El motor
Con S = a + b, una visita normal hace a -> 2a (mod S) mas una constante chica.
Por eso 36 visitas salen de los primeros 36 bits de a/S: una division y tres
consultas a tablas. `rust/src/main.rs` explica por que es exacto y cuando debe
volver a la regla paso a paso. `rust/src/simd.rs` hace lo mismo con 8 tramos a
la vez (AVX-512).

## Como se verifica
    cargo test --release --manifest-path rust/Cargo.toml
    cargo build --release --manifest-path rust/Cargo.toml
    python3 -m unittest -v test_maquina
    python3 lanzar.py 4      # horas; se puede cortar y reanudar
    python3 cadena.py

- `puntos.txt` son 80 puntos intermedios publicados por el otro equipo. Solo
  reparten el trabajo: cada tramo se recalcula entero y `cadena.py` exige que
  termine exactamente donde empieza el siguiente, desde A(2, 9) hasta el alto.
- `resultados.jsonl` tiene una linea por tramo de hasta 5*10^10 visitas.

## Resultado (22 de diciembre de 2026)
**La reproduccion coincide.** La cadena de 1598 tramos va sin huecos de A(2, 9)
al alto:

- visitas hasta el alto: 79,859,656,218,974, en A(279508792558980, 3);
- pasos desde la cinta en blanco:
  346,613,804,468,191,894,895,080,818,748,230,768,977,389, **el mismo numero,
  digito por digito, que publico el otro equipo**.

Tomo unas 4 h 20 min con 4 hilos (Xeon a 2.1 GHz, AVX-512), en parte compartidas
con otro calculo.

Tambien recompilamos desde cero, sin cache, su prueba en Lean 4.34.0 de que la
maquina se detiene si y solo si la orbita de (2, 9) llega a un par (a, 3).
`#print axioms halts_iff_rules` da solo `propext`, `Classical.choice` y
`Quot.sound`. Esa prueba no incluye el numero de pasos de cada visita.

## Limites
- Es un calculo, no una demostracion formal: confia en este programa, el
  compilador y el procesador.
- Que la regla valga para numeros grandes descansa en la prueba en Lean del otro
  equipo.
