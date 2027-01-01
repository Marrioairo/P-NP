# Reporte: máquinas de Turing sin decidir en BB(6)

Carlos Mario Aguilar Castro (MAR), estudiante de Ingeniería en Ciberseguridad del TecNM, y equipo, con Claude como asistente de cálculo y programación. 22 al 26 de diciembre de 2026;
actualizado el 1 de enero de 2027 con lo que publicaron otros.

## Resumen
Trabajamos en máquinas de la lista de casos pendientes de BB(6). **No decidimos ninguna máquina y no resolvimos ningún
problema abierto.** Lo que entregamos son demostraciones parciales en Lean, cálculos más largos que los publicados que
conocemos y una reproducción independiente. Todo se puede volver a ejecutar.

| Trabajo | Qué logramos | Tipo de evidencia |
|---|---|---|
| 8084 | Reproducimos por completo un alto publicado por otro equipo: 3.47*10^41 pasos, igual dígito por dígito. Ya verificado en busycoq | Cálculo |
| 151878 | Regla de avance demostrada para todo tamaño; órbita seguida hasta 3.778*10^14 reglas, sin alto | Lean y cálculo |
| Contadores | Cota de espacio que mejora una condición anterior (k ≥ 2t en vez de k ≥ 4t + 2); 96,925 desbordes sin alto | Lean y cálculo |
| Etapas | En cuatro máquinas, una propiedad que se quería usar para demostrar que no paran es falsa en general | Lean |
| 55410 | Condición necesaria para detenerse: pasar por un evento P que no aparece en 8*10^9 pasos | Lean y cálculo |

## El problema
Una máquina de Turing de 6 estados y 2 símbolos es una tabla de 12 instrucciones. **BB(6)** es el mayor número de pasos que
puede dar una de ellas, empezando con la cinta vacía, antes de detenerse. Para conocerlo hay que decidir, para cada
máquina, si se detiene. La lista del 29 de noviembre de 2026 del proyecto colaborativo
[bbchallenge](https://bbchallenge.org) tenía 515 máquinas pendientes; la del 25 de diciembre, 465, y la
del 31 de diciembre, 436 ([busycoq](https://github.com/ccz181078/busycoq/tree/BB6), commit `7aac055`). De las ocho máquinas
de este reporte siguen siete; salió la 8084, porque su alto ya está demostrado (comparadas en todas sus formas
equivalentes). No existe un método general: es el problema de la parada. Cada máquina que falta suele esconder un
problema de aritmética, a veces parecido al de Collatz.

En la notación de las tablas, `1RB` significa: escribe 1, muévete a la derecha y pasa al estado B. `---` es el alto.

## Cómo trabajamos
- **Demostrado** quiere decir que Lean 4.34.0 lo acepta, sin `sorry` y con sus axiomas a la vista.
- **Calculado** quiere decir que un programa lo obtuvo y otro método independiente lo comprobó en parte. Confía en el
  programa, el compilador y el procesador.
- **Inferencia** es una explicación razonable, sin prueba.
- El trabajo ajeno se cita y no se copia. El principal es
  [busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), llamado aquí "el otro equipo".

## 1. Máquina 8084: reproducción de un alto
`1RB1LC_1LC1RD_1LA0LB_0RB1RE_1RF0RA_---0RC`. El otro equipo calculó que se detiene. Con un motor propio recorrimos las
79,859,656,218,974 visitas hasta el alto y obtuvimos el mismo total:
346,613,804,468,191,894,895,080,818,748,230,768,977,389 pasos. **El hallazgo es de ellos**; lo nuestro es la confirmación
independiente. El 30 de diciembre su demostración en Coq/Rocq se aceptó en busycoq
([PR 163](https://github.com/ccz181078/busycoq/pull/163)) y la máquina salió de la lista. Detalle: [`README.md`](README.md).

## 2. Máquina 151878: búsqueda del alto
`1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE`. **Sigue sin decidir.** Sus cintas se resumen con dos números, B(x, y), y se
detiene si y solo si llega al centro exacto, y = 2x + 1.

- *Demostrado:* que esa regla describe a la máquina para todo x, y (`se_detiene_iff`). El otro equipo ya tenía un teorema
  del mismo tipo para una descripción más fina de la máquina.
- *Calculado:* 377,800,000,000,000 reglas desde la cinta vacía, sin alto; el otro equipo reporta 2*10^14 y anunció el 28 de
  diciembre una búsqueda hasta 9*10^14, sin resultado publicado al 1 de enero. La nuestra está pausada.
- *Inferencia:* de ahí a 2*10^15 reglas habría cerca de 17 % de probabilidad de encontrar el alto. Es una estimación.

Detalle: [`tienda/README.md`](tienda/README.md).

## 3. Contadores: una cantidad que no baja
`1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---`. **Sigue sin decidir.** La cinta funciona como un contador que se llena y se
desborda.

- *Demostrado:* definimos una cantidad, el espacio, tal que si es positiva el desborde siguiente cabe. Cuando la cadena se
  llena y se relee, esa cantidad no baja. La condición que se usaba, k ≥ 4t + 2, se reduce a k ≥ 2t.
- *Calculado:* 96,925 desbordes, al menos ~10^58,145 pasos, sin alto. El otro equipo publicó 2,354 desbordes.
- *Falta:* acotar lo que ocurre entre un desborde y el siguiente. Ahí aparece un problema del tipo de Collatz que no
  supimos resolver. Todo se reduce a qué filas escribe el motor en la cadena tras cada desborde, y eso depende de las
  cifras del contador derecho. **Cerrada el 26 de diciembre como avance parcial.**
- *Después del cierre:* el otro equipo publicó una reducción que no necesita esa regla; ver la sección 6.

Detalle: [`contadores/README.md`](contadores/README.md).

## 4. Etapas: un camino de prueba que no sirve
Para una familia de nueve máquinas se buscaba demostrar que "de toda cinta de cierto tipo se llega a otra del mismo tipo",
lo que probaría que no se detienen. *Demostrado:* en cuatro de ellas eso es **falso**; damos una cinta de ese tipo que se
detiene en cada una (68, 224, 228 y 1310 pasos). No decide las máquinas, porque esas cintas están armadas a mano. Sirve para
saber que la prueba tiene que usar algo de la corrida real. Que existían esos altos en una de las cuatro ya lo había
calculado el otro equipo el 14 de diciembre, y el 25 publicó cintas concretas, también calculadas, para dos de ellas (61234 y
66280; 288 y 294 pasos). Detalle: [`altos_de_etapa/README.md`](altos_de_etapa/README.md). Otro grupo de cintas, más
cortas y halladas por separado para tres de esas máquinas, está en la [rama de etapas](https://github.com/Marrioairo/P-NP/tree/claude/determined-gauss-22ag57/experimentos/bb6/etapas).

## 5. Máquina 55410: una condición necesaria para detenerse
`1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---`, una de esas nueve. **Sigue sin decidir.** Se estudia en espejo, con los estados
renombrados: M = `1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---`.

- *Demostrado:* si M se detiene desde la cinta vacía, antes pasa por el evento **P**: el estado B lee 0, con `11` a su
  derecha y 1 a su izquierda. Por tanto, si P nunca ocurre, la máquina no se detiene (`not_halts_of_no_P`). La idea del
  método es del otro equipo, que la usó en otra máquina.
- *Calculado:* P no aparece en 8*10^9 pasos. Además, una mitad izquierda sin `111`, de hasta 42 celdas, no se detiene en una
  visita (37 millones de casos).
- *Demostrado (25 dic):* lo que hay justo antes de P. Un paso antes, A lee 0 o D lee 1, con `011` a su derecha; dos pasos
  antes, C lee 0 con `0011` a su derecha, o C está sobre cuatro unos seguidos. En 2*10^9 pasos ninguno de esos casos aparece,
  aunque la corrida queda a una celda de P más de 100 millones de veces.
- *Falta:* demostrar que P nunca ocurre. Los invariantes de memoria fija que probamos no alcanzan, porque la mitad
  izquierda lleva contadores binarios y olvidan sus cuentas. Un tercer intento, con ventanas prohibidas de hasta 10+10
  celdas, falló igual. Como dentro de una etapa ya está demostrado que no se detiene, P solo podría pasar en un cambio de
  etapa: no es un atajo. **Se cierra este camino.**
- *Después del cierre:* el otro equipo publicó otra reducción para esta máquina; ver la sección 6.

Detalle: [`evento_p/README.md`](evento_p/README.md) y la [carpeta `etapas` en su rama](https://github.com/Marrioairo/P-NP/tree/claude/determined-gauss-22ag57/experimentos/bb6/etapas).

## 6. Lo que publicó después el otro equipo
Entre el 24 y el 28 de diciembre (commit `9783741a` de su repositorio). **Es trabajo de ellos**; leímos los enunciados, no los
volvimos a compilar.

- **Un mismo esquema para seis de nuestras máquinas** (55410, contadores y las cuatro de etapas). Cada ronda de la corrida es
  una sola regla sobre una palabra. En Lean: si un programa sobre dígitos y separadores nunca se atora, la máquina no se
  detiene (`not_halts_of_program`), y si la máquina se detiene, el programa se atora (`stop_of_halts`). Falta demostrar que
  nunca se atora.
- Por eso lo que en las secciones 3 y 5 llamamos "falta" describe nuestro camino, no el más avanzado. Quien quiera seguir con
  estas seis máquinas debería empezar por ese esquema.
- Ninguna de las seis está decidida.

## Lo que no funcionó
- Seguir la 151878 hasta 3.778*10^14 reglas no encontró el alto.
- En la máquina de los contadores, la conjetura de que el espacio baja en un factor acotado resultó falsa.
- También ahí, no encontramos una ventana fija de la cinta que explique los desbordes.

## Límites
- Ninguno de estos resultados ha sido revisado por alguien externo. Los de la 55410 se volvieron a compilar y se
  comprobaron con un programa aparte, pero dentro del mismo equipo.
- Buscamos trabajo previo en el repositorio del otro equipo y en la wiki de bbchallenge; en el foro, para la 55410 y las
  cuatro de etapas. No revisamos Discord, así que "no lo encontramos" no significa "es nuevo".
- Las definiciones en Lean deben revisarse a mano: Lean comprueba la demostración, no que el enunciado sea el deseado.

## Comprobar
Cada carpeta explica cómo. Lo más rápido, solo con Python 3:

```bash
cd tienda && python3 comprobar.py && python3 -m unittest -v test_regla
```

El 25 de diciembre de 2026 volvimos a ejecutar las pruebas de la 151878 y las demostraciones en Lean de la 151878,
contadores, etapas y 55410, todo sin errores. La reproducción completa de la 8084 no se repitió ese día.
