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

## Ventana 111 en M (24 dic 2026)

**Demostrado en Lean** (`lean/Ventana111M.lean`; sin `sorry`; axiomas propext, Classical.choice, Quot.sound). El metodo (invariante local que
conserva cada paso salvo uno) es del `No111.lean` de fractal-geometry-explorer/busy-beaver-explorer, hecho para otra maquina; el invariante de aqui
se recalculo para la tabla de M y sus archivos se importan, no se copian.

- Solo B0 y D0 pueden dejar una ventana 111 a la derecha de la cabeza (son las que escriben 1 y van a la izquierda).
- D llega siempre con un 0 recien escrito a su derecha, asi que solo queda B0.
- `halts_needs_P`: si M se detiene desde blanco, antes pasa por `P`: B lee 0, con 1 1 a su derecha y 1 a su izquierda.
- `not_halts_of_no_P`: si `P` nunca ocurre, la maquina original no se detiene. Que `P` no ocurra NO esta demostrado.

Comprobacion aparte (`contraP.c`): 814914 cintas al azar que cumplen el invariante, 417073 se detienen, 0 sin pasar por `P`.
Corrida real (`ventana.c`): 0 eventos `P` en 8*10^9 pasos.

**Calculado, sin demostrar: lema del 111** (una mitad izquierda sin 111, visitada en A, C, D o E, no se detiene). Carpeta `lema111/`.

- `L.txt`: seis automatas pequenos (11 a 17 estados) con las palabras ya pisadas que hay en cada llegada a celda nueva. Se infirieron de datos
  (`junta_frontera.py`, `infiere_L.py`).
- `cierreL.cpp`: L es cerrado bajo un paso de frontera para toda palabra de hasta 41 celdas: 35123022 pares, 0 altos, 0 palabras fuera de L.
  De ahi: ninguna mitad sin 111 de hasta 42 celdas se detiene en una visita (antes: 20 celdas, exhaustivo, CHAT A; 15, aqui).
- `azarL.cpp`: 8400000 visitas al azar con 42, 80 y 300 celdas: 0 altos, 0 fuera de L.

**Verificacion aparte (24 dic 2026).** Codigo nuevo, con la tabla de la maquina original y sin usar L:

- `lema111/capas.cpp`: exhaustivo por capas hasta 42 celdas, 37032883 casos, 0 altos y 0 eventos `P`. Control con 111 permitido, 12 celdas: 75 altos.
- Corrida real de la maquina original: 0 eventos `P` en 6*10^9 pasos.
- Lean recompilado desde las fuentes (commit a2d812c0 de su repositorio), con los enunciados repetidos en `lema111/Auditoria.lean`.

**Busqueda previa (24 dic 2026).** Texto completo de la wiki de bbchallenge (551 paginas) y del foro (84 temas), con las 1440 formas
equivalentes de la maquina (renombres y espejo): ninguna mencion. En el repositorio fractal-geometry-explorer/busy-beaver-explorer
(commit 4d282e3f) la maquina sigue abierta y no aparece esta condicion; el metodo si es suyo. No se reviso el Discord de bbchallenge.

**Lo que no cierra: la prueba para todo largo.** Falta demostrar que un paso de frontera lleva L a L. La cabeza entra en la parte pisada con
llamadas anidadas y lo que devuelve depende de lo profundo de la palabra.

- Certificado FAR de un lado: ninguno con 8 clases o menos (exhaustivo); por refinamiento falla hasta 760 (`cegar2.cpp`).
- Saturacion por resumenes de llamada (`satur6.cpp`, con L fija): no cierra; deja un regreso falso, E lee 1 y sale en D.
- Refinamiento dirigido por ese camino falso (`lstar.cpp`): 135, 449, 1579, 4721 clases y sigue creciendo. Aqui se paro.
- El estado en que sale una llamada si parece regular (174 clases con ventana 9); la palabra que devuelve no da un numero finito de clases en
  estas pruebas. No esta demostrado que no exista un certificado regular.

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

## Intento de demostrar el lema del 111 (25 dic 2026, sin exito)

Carpeta `lema111/intento_cruces/`. Nada de esto es demostracion.

- **Calculado.** Una visita a la mitad izquierda equivale a 7 reglas de reescritura (`reglas.py`): la cabeza en A sobre
  un 0 salta `10` o `110` de un golpe, y en D o E retrocede sobre `1`, `01` o `11`. Comprobado contra la tabla de M en
  177,992 casos al azar, sin diferencias. Con esas reglas, `F.py` recorre todas las mitades sin 111 hasta 26 celdas:
  ninguna se detiene (coincide con lo ya calculado).
- **Lo que fallo.** Busque un conjunto regular cerrado de secuencias de cruce en cada frontera (`cruces.py`), con
  ventanas de hasta 12 letras y 12 de historia. Ninguna configuracion cierra: siempre aparece la misma secuencia falsa
  `aBdBcF` (la frontera recibe B, sale d, recibe B, sale c, recibe F y se detiene). `fantasma.py` la rastrea hasta un
  ensanchamiento que junta bloques repetidos un numero distinto de veces (`fan_6_6_8.txt`, `fan_6_4_12.txt`).
  Contar repeticiones modulo 2 no termina (crece sin limite).
- **Por que (observado).** En las respuestas reales los bloques se repiten 1, 2, 4, 8, 16, 32 veces (`cuentas.txt`):
  la mitad izquierda lleva contadores binarios y su respuesta depende de cuantas veces exactas se repite cada bloque.
  Un invariante regular con memoria fija olvida esas cuentas y deja pasar un alto falso. Es la misma razon por la que
  antes crecian los certificados regulares (135, 449, 1,579, 4,721 clases).
- **Lo que haria falta.** Una induccion sobre los contadores binarios de la izquierda (no regular), quiza apoyada en
  las leyes de los contadores binarios que el otro equipo ya demostro en Lean para esta maquina.
  Un error mio en este intento, ya corregido: una primera version decia "cerrado" porque descartaba el alto de la
  parte derecha; el control con 111 permitido lo detecto.

## Orden 3: las entradas a una racha de 111 en la corrida real (25 dic 2026)

Carpeta `orden3/`: `entradas111.c` y su salida `entradas_8e9.txt` (`./entradas111 8000000000`, 35 s). **Observado**, no demostrado.

- En 8*10^9 pasos desde blanco, la cabeza entra 9 veces, moviendose a la izquierda, sobre tres unos seguidos (lo mismo
  que conto el CHAT A con `real.c`). Pasos: 1390, 6208, 42684, 615470, 948596, 72078190, 106698057, 212347944, 7665968732.
  Celdas -23, -33, -69, -101, -45, -143, -132, -65, -77 (todas en la mitad izquierda).
- Las 9 son el mismo suceso. Llega D leyendo 0 (`1LA`), escribe el cuarto 1 y entra en A sobre el tercero: durante un paso
  hay `1111` en la cinta (celdas p-2 a p+1, forma `0111[1]1`). Los tres unos de la izquierda los escribio A leyendo 0
  (`1RB`), en momentos distintos (de 7 a 7,253 pasos antes).
- Siempre sigue `A1 E1 F0 C0 A0 B1 ...`: A borra su 1, E lee el 1 de su izquierda y pasa a F, y F lee la celda que A
  acaba de borrar, asi que lee 0 y no se detiene. La racha se rompe 2 pasos despues del evento en los 9 casos.
- Lo que no explica: por que llega D ahi en ese momento ni si estos sucesos siguen para siempre. Los intervalos crecen
  (de 5 mil a 7.4*10^9 pasos) y la cabeza no ha entrado nunca a una racha de 4.

## Cierre de la candidata 1 (25 dic 2026)

La maquina 1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB--- (id 55410) **sigue sin decidirse**.

- **Demostrado (Lean, sin `sorry`):** toda parada de M pasa antes por el evento P (B leyendo 0 con `11` a la derecha y
  1 a la izquierda); si P no ocurre nunca, M no se detiene (`not_halts_of_no_P`, `lean/Ventana111M.lean`). Ademas, los
  eventos de la forma de etapa que se detienen, en 3 maquinas (commit 1fc3106). Nadie aparte de quien lo hizo lo ha revisado: falta un revisor independiente.
- **Calculado:** lema del 111 (una mitad izquierda sin 111 no se detiene en una visita) hasta 42 celdas, por dos
  programas independientes; equivalencia de la visita con 7 reglas de reescritura.
- **Observado:** ningun evento P en 8*10^9 pasos de M y 6*10^9 de la maquina original; 9 entradas a 111, todas
  inofensivas por el mismo mecanismo.
- **Falta:** demostrar que P no ocurre. Los invariantes regulares no alcanzan porque la mitad izquierda lleva contadores
  binarios; haria falta una induccion sobre ellos. Antes de llamar nuevo al resultado de Lean, preguntar en el Discord
  de bbchallenge (no revisado).
- **Credito:** el metodo de ventana y la forma de etapa (`MirrorStage`, `No111.lean`) son de fractal-geometry-explorer/
  busy-beaver-explorer; aqui se importan, no se copian. Trabajo de MAR (TecNM) con ayuda de Claude.
