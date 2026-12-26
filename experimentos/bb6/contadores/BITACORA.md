# Bitácora: máquina `1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---`

**Es el registro cronológico del 24 y 25 de diciembre de 2026, tal como se escribió.** Varias secciones quedaron
corregidas por las siguientes: la conjetura "el motor baja el espacio en un factor acotado" es **falsa** en general, y las
"2 excepciones" de la ley del contador eran cintas mal alineadas. El estado vigente está en `README.md`.

Carlos Mario Aguilar Castro (MAR), estudiante de Ingeniería en Ciberseguridad del TecNM, y equipo, con Claude. 24 de diciembre de 2026.

**La máquina sigue sin decidir.** Esto es un avance parcial.

## De quién es cada cosa

- **Del otro equipo** ([busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), commit
  `a2d812c0`): la descripción de la máquina, la cascada `casc`, la relectura `rr`, sus demostraciones en Lean y el
  registro de 464 desbordes. Recompilamos sus 25 archivos desde cero, sin caché: pasan. Ese repositorio no trae
  licencia, así que aquí no se copian sus archivos; `Espacio.lean` los importa. La demostración de `paso_t1`
  sigue el análisis por casos de su `step_t1_room`.
- **Nuestro**: la cantidad `espacio`, los teoremas de `Espacio.lean` y los programas de esta carpeta.
- **Novedad**: no encontramos algo equivalente en ese repositorio al 24 de diciembre. No revisamos otras fuentes.

## El problema

La cinta guarda a la izquierda una cadena de dígitos binarios y bloques `110`. Un dígito pasa una llamada de cada dos
y un bloque pasa tres por cada una. Cuando la cadena se llena hay un *desborde*, que la reescribe. Para demostrar
que la máquina no se detiene hay que mostrar, entre otras cosas, que la cadena siempre tiene lugar para lo que le llega.

## Resultado

`espacio`: empezar con `2^k` (`k` dígitos de la corrida superior), duplicar por cada dígito y dividir entre 3, hacia
abajo, por cada bloque.

| Teorema | Qué dice |
|---|---|
| `casc_espacio` | Si `espacio > 0`, el desborde cabe y todavía quedan al menos `espacio − 1` llamadas libres |
| `ovf_dos` | En particular basta `k ≥ 2t` con `t` bloques; antes se pedía `k ≥ 4t + 2` |
| `espacio_denso` | Basta tener dos dígitos por bloque en cada tramo, contado desde la corrida superior |
| `espacio_no_baja` | **Cuando la cadena se llena y se relee para el desborde siguiente, el espacio no baja** |
| `espacio_monotono` | Lo mismo, pidiendo solo que la cadena se haya llenado, que es lo que provoca el desborde siguiente |
| `ciclo_lleno` | Lo mismo dicho sobre la cinta, cuando el desborde se absorbe: la cinta vuelve a ser una cadena de desborde y su desborde también cabe |

Compila sin `sorry` ni `native_decide`; axiomas `propext`, `Classical.choice` y `Quot.sound`.

`espacio_no_baja` pedía además que el llenado tocara la unión `110` que a veces deja un desborde. `llena_sinUnion`
demuestra que eso pasa siempre que la cadena se llena, y `espacio_monotono` ya no lo pide.

## El extremo del motor: intento acotado (24 dic, 2 h como máximo; se paró antes)

Pregunta: ¿lo que el motor escribe en un desborde depende solo de unas pocas palabras del contador derecho? Si fuera así,
el último paso se podría demostrar revisando una lista finita de casos.

**Respuesta medida: no.** `ventana.py` lee, justo antes de 68 desbordes, la palabra del motor y el contador derecho, y los
compara con cuánto se mueve el motor en ese desborde (la posición es del archivo `engpos` del otro equipo):

- el motor llega a tomar 61 celdas del contador (unas 17 palabras); lo más común es moverse 2, 0 o 6 celdas;
- con las primeras 6 palabras hay dos desbordes iguales que se mueven distinto (0 y 2 celdas). Con 8 ya no hay choques,
  pero entonces cada uno de los 68 casos tiene su propia clave, así que eso no prueba nada.

El criterio para parar era justo este: el movimiento no cabe en una ventana fija. Haría falta un modelo del transitorio
completo, que es el punto que el otro equipo tiene abierto desde el 9 de diciembre.

**Lo que sí sale, y es útil.** El otro equipo midió el 24 de diciembre que, leyendo la cadena desde la corrida superior hacia el
motor, los dígitos nunca quedan más de 2 por debajo del doble de los bloques (464 de 464). Propone usarlo como hipótesis de
densidad en lugar de `k >= 4t + 2`. Nuestro `espacio_denso` es esa hipótesis ya demostrada: si `k + dígitos - 2·bloques`
nunca baja de 0, el espacio es al menos `2^(ese margen)` y `ovf_espacio` da el desborde. En sus 464 desbordes el margen
mínimo es **17**, contra 3 de `k >= 4t + 2` (desborde 13). Comprobado con su archivo `events_5.4e279.txt`, que no cambió
entre su commit del 22 y el del 24 de diciembre.

## Qué falta

Entre un desborde y el siguiente, el extremo del motor escribe filas nuevas en la cadena. Los teoremas no lo cubren.
Medido (`corrida.py`) sobre el registro del otro equipo, no demostrado:

- **La dinámica propia conserva el espacio**: igual en los 420 desbordes cuyo corte llega al motor, y 2^5.2 mayor
  en los 44 absorbidos. Todo cambio restante viene del motor.
- **En los 55 pares de desbordes cuya cadena se leyó entera, el motor nunca baja el espacio** (media: lo sube 2^1.17).
- En el registro completo aparecen 104 bajadas, pero 102 son de cadenas leídas cortas: el registro lee desde la
  cabeza del último acarreo y en esos desbordes faltan las filas más cercanas al motor. Las otras dos (desbordes 238 y
  447) agregan un bloque y un dígito (`T1`), lo que baja el espacio a 2/3. No sabemos si esas dos lecturas están
  enteras.
- El espacio pasa de 2^15 a 2^920 en la corrida registrada.
- **Con cintas propias** (regeneradas con el acelerador del otro equipo hasta 10^140 pasos, 234 desbordes, sin alto)
  leímos la cadena entera, sin acarreos pendientes, justo antes de 68 desbordes (`entera.py`). **El espacio nunca baja
  entre esas lecturas**: sube de 2^23 (desborde 9) a 2^452 (desborde 230), 1.95 bits en promedio por desborde en los
  37 pares consecutivos. En las demás no hay un momento así antes del desborde.
  Esta lectura usa la gramática de conteo, no la de los teoremas. Comparadas en los mismos 68 desbordes, dan el mismo
  log2 (parte entera) en 65; en los otros 3 (42, 100 y 138) la nuestra es mayor, lo que cuadra con un registro cortado,
  pero no lo comprobamos uno por uno.

Conjetura que sale de esto: **el motor baja el espacio, como mucho, en un factor pequeño y acotado**. Con ella, el
espacio nunca llegaría a 0 y todo desborde cabría. Para decidir la máquina faltaría además ligar esto con el momento
de cada "P2 largo" (el teorema `halts_needs_unabsorbed_long_p2` del otro equipo), que cae dentro del transitorio
del motor.

## Comprobar

```bash
LEAN_CACHE=off holdouts/1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---/lean/check.sh   # en el repositorio del otro equipo
./compilar.sh CARPETA_DE_busy-beaver-explorer                                       # aqui, con lean 4.34.0
python3 probar_espacio.py CARPETA_DE_LA_MAQUINA SEMILLA 20000
python3 probar_no_baja.py CARPETA_DE_LA_MAQUINA SEMILLA 15000
python3 corrida.py CARPETA_DE_LA_MAQUINA
python3 entera.py CARPETA_DE_LA_MAQUINA CINTAS.log 1 234        # ver la cabecera del programa
```

Antes de demostrarlo intentamos refutarlo: 60,000 cadenas al azar para `casc_espacio` (más de 2,500 comparadas con la
máquina celda por celda, fuera del alcance de la cota anterior) y unas 37,000 para `espacio_no_baja`, sin fallos. Una versión
alterada a propósito (dividir entre 2) no compila.

## El transitorio despues del desborde, revisado completo (24 dic, tarde)

Hechos (calculados, no demostrados en Lean). Programas en `transitorio/`.

* Despues del desborde la cadena queda reiniciada con mucho espacio; el transitorio solo depende de la fase del
  motor y del contador derecho. `trans.c` simula **todos** los contadores de n palabras en las 4 fases, con 20
  digitos `1010` delante. Para n = 0..11 (16.8 millones de casos, `prof2.c` en 3 partes): **0 altos, todos se
  asientan otra vez en la forma `counting` y todos vuelven a desbordar**. Maximo 4,959,984 pasos.
  Comprobacion cruzada: 300 cintas al azar en el `transient.c` del otro equipo: 300 asentadas, 0 altos.
* Al azar, con frentes de bloques y contadores de hasta 14 palabras (`transaz.c`, 420,000 casos): 0 altos.
  Hubo 16 casos sin asentarse en el limite de pasos y 84 sin desbordar en el limite; todos con contadores
  largos de 2s. Es un limite de pasos, no un fallo; no lo revise mas.
* Desde cintas cortas con la forma `counting` (`altos2.c`, sin restriccion `TTT`, hasta 9 filas): 0 altos en
  ~560,000 cintas. Control positivo (`control.c`): cintas cortas cualesquiera si se detienen (~25%), asi que el
  programa si detecta altos.
* **Se cae la conjetura "el extremo del motor nunca baja el espacio"** para contadores arbitrarios: con fase
  `100` y contador `2^L 1 ...` el resultado es +2 digitos, +(L+2) bloques (pierde ~1.585 L bits).
  Causa: en estado C la maquina cruza cada palabra `100` (un 2) en 7 pasos y deja `101` (regla `t_Cr_100`,
  ya demostrada por el otro equipo en `Rules.lean`); esos 2s quedan como bloques de la cadena.
* **Ley del tramo de 2s** (`ley4.py`, sin excepciones en los 16.8 millones): con L >= 1 doses al inicio del
  contador (lado del motor), las palabras tocadas son L + c, y el cambio (digitos, bloques) depende solo de la
  fase y de las palabras despues del tramo; los bloques son constantes o L + constante.
* En la corrida real (233 desbordes, cintas T de `bj/run.log`): el tramo inicial de 2s es 0 en 187, 1 en 33,
  2 en 10 y 3 en 3 (al azar se esperarian ~78 con L >= 1). Palabras tocadas: media 4.66, maximo 19.
  Perdida posible <= ~6 bits contra espacio minimo medido de 15 bits.

Inferencia (no demostrada): para que el espacio llegue a 0 el contador derecho tendria que terminar en un
tramo de 2s de largo comparable al espacio en bits / 1.585. No hay argumento que lo impida en general; es el
mismo tipo de problema aritmetico que deja abierta la maquina. Intento de automata finito para las mitades
izquierdas (`far` sobre lo visto): no converge (clases crecen con el largo); era de esperar, bbchallenge ya
corrio esos deciders.

## Intento de acotar el tramo de 2s (24 dic, noche)

Hechos (calculados en la corrida real; cintas S asentadas con `transient.c ... snaps.txt` del otro equipo y cintas
T de `bj/run.log`; programas `transitorio/cuenta.py`, `umbral.py`):

* La cadena izquierda es un contador: cada digito `1000`/`1010` es binario y pasa `(b+n)//2` hacia afuera; cada
  bloque `110` multiplica por 3 las llamadas que lo cruzan (misma semantica que `absorb`/`threshold` de
  `py/chain_check.py` del otro equipo). `umbral(cadena)` = menor numero de llamadas que desborda el extremo.
* **Regla del contador derecho:** con V0 = contador al asentarse (base 3, cifra baja junto al motor) y V1 = contador
  antes del desborde siguiente, V1 = V0 + N con N = floor((umbral(cadena al asentarse) + r)/3), r en {0,1,2}.
  Se cumple exacto modulo 3^m (m = cifras antes del primer `X`, hasta 88) en **75 de 77** desbordes medibles;
  los 2 restantes (71 y 72) difieren en 4-5 unidades, sin explicacion todavia.
* Por lo tanto el tramo de 2s en el desborde es L = numero de 2s finales de V0 + N, es decir la valuacion 3-adica de
  V0 + N + 1. Con la cadena reiniciada (casi todos los digitos 0), umbral = 2^j0 * y0 - v0 con
  y_(i-1) = ceil((2^j_i * y_i - v_i) / 3): techos anidados de potencias de 2 entre 3.

Inferencia: acotar L en general es acotar la valuacion 3-adica de esas expresiones (potencias de 2 con techos entre 3),
un problema del tipo Collatz. No encontre forma de acotarlo y no creo que se pueda con estas herramientas. Si los
residuos fueran al azar, P(L >= j) seria 3^-j y L creceria como log_3 del numero de desbordes, mientras el espacio
crece ~2 bits por desborde: argumento heuristico, no prueba. Datos: L = 0/1/2/3 en 187/33/10/3 (menos que al azar).

## Saltador exacto de desborde a desborde (25 dic, madrugada)

**Correccion de la seccion anterior.** La ley del contador derecho no necesita redondeo ni tiene excepciones. Leyendo la
palabra del motor como la cifra mas baja (010=0, 110=1, 100=2; 000 cuenta como 1) y W = 3*V + motor, se cumple
W(desborde) = W(asentado) + umbral(cadena) en **77 de 77** desbordes medibles (`salto/ley_exacta.py`). Las 2
"excepciones" (71 y 72) eran cintas registradas 16 llamadas antes del desborde. **No es un hallazgo nuestro**: es
consecuencia del teorema `counting` (`lean/Engine.lean`) del otro equipo, que ya incluye los bloques `1010` (x2) y el extremo.

**El programa.** `salto/salto.cpp` salta cada fase de conteo con ese teorema (enteros exactos) y simula celda por celda
todo lo demas. Un salto solo se hace si la cinta cumple las hipotesis, asi que no puede saltarse un alto (depende de los
teoremas del otro equipo y de que el programa este bien escrito).

Comprobaciones:
* 196,993 saltos en cintas al azar comparados con simulacion directa, celda por celda: todos iguales.
* Las 234 cintas del acelerador del otro equipo (hasta 10^140 pasos): 234 iguales al desbordar y en orden.
* Conteos publicados por ellos: 149 P2 y 56 largos con el extremo en -960, iguales; el cuarto minimo 1,472,895 cae en
  nuestro 2^21 (salto 8). Con el extremo en -4234 contamos 653 P2 (ellos 652 hasta 2.1*10^1253, corte no identico).

**Medido (no demostrado):**
* El tramo superior de la cadena nunca pierde cifras: 0 bajadas en 19,777 desbordes desde el 5; tope >= desborde + 10 desde el desborde 21.
* Bloques `110` en la cadena: media ~ 1.17*raiz(k) (cociente 1.10 a 1.24 en cinco duplicaciones de k, 400 a 20,000).
  En la ventana del otro equipo parecia lineal (+0.05 por desborde). 4*bloques/tope baja de 0.42 a 0.04, asi que la
  condicion k >= 4t+2 de `ovf_long` se cumple cada vez con mas margen.
* El motor no se queda en [-45, +61] celdas: hay retrocesos de hasta 66,426 celdas (24% de la cinta), que pierden hasta
  43% del espacio. Duran un desborde en 799 de 871 casos (>= 200 celdas), maximo 3. Interpretacion (inferencia): son los
  desbordes "absorbidos", contados en el punto donde se absorben.
* Queda descartado que las perdidas de espacio por desborde sean pequenas y acotadas.

**Que falta para decidir la maquina:** demostrar que el tramo superior crece siempre y que los bloques que agrega el
motor no lo alcanzan. La ley de la raiz es la que darian bloques que caminan al azar y se aniquilan por pares
(inferencia); no es una prueba.

**Corrida larga terminada (25 dic, 02:56 UTC).** 100,000 saltos = unos 96,925 desbordes reales (el extremo izquierdo
avanza 2 celdas por desborde y quedo en -193,850); el otro equipo publico 2,354. Umbral final 2^193,155, o sea al menos
~10^58,145 pasos. **Sin alto.** 29,817 ventanas P2, 11,408 largas; en ninguna la cadena estuvo cerca de llenarse: desde
el salto 50, su cuarto nunca bajo de 0.975 (en bits) del umbral anterior. Transitorio mas largo: 27,113,321 pasos.
Tramo de 2s mas largo en el contador: 9. (Los "saltos" incluyen ~3% de relecturas que no son desbordes.)
En la cinta final (desborde 96,925): tope 103,673, 437 bloques = 1.40*raiz(k), un solo punto, algo arriba de la media 1.17 medida hasta 20,000: el exponente exacto queda por confirmar; lo lineal (+0.05 por desborde, ~4,800) queda descartado. Margen k-4t-2 = 101,923.

## El extremo del motor, y cierre (26 dic 2026)

**Situacion del otro equipo** (leido en su commit a2d812c0, 24 dic): les falta (1) su potencial Phi = k + 2f para las
formas de cadena que `FarEnd.lean` no cubre (cubre 413 de 464 desbordes), (2) una cota de los bloques que agrega el
extremo del motor en cada epoca, y (3) cuantas llamadas recibe la corrida superior durante el transitorio. Sobre el
extremo del motor escriben que no tienen regla: depende de las cifras del contador derecho junto al motor.

**Lo nuestro frente a eso.** `espacio_monotono` ya da, a nivel de cadena, que el espacio no baja de un desborde al
siguiente para toda cadena y los dos desenlaces (absorbido o roto hasta el motor). En la cinta solo esta el caso
absorbido (`ciclo_lleno`). Lo unico que falta es lo mismo que les falta a ellos: el transitorio del motor despues de un
desborde roto (420 de sus 464), que escribe filas nuevas en el extremo de la cadena.

**Medido** (`salto/salto_vuelca.cpp` con `VOL0`, `motor/par.py`, `motor/come.py`; desbordes 20 a 398, 379 pares):
- 160 veces el motor avanza un numero entero de palabras del contador derecho ("se las come") y al resto le suma
  0 (96), 1 (63) o 2 (1), comparado hasta 12 cifras;
- 107 avances no coinciden con palabras enteras, 94 veces el motor retrocede, 18 con un bloque `1010` muy cerca.
Calculado, no demostrado; muestra pequena. El modo `prueba` del saltador sigue pasando (171 saltos al azar iguales).

**Cierre.** Cuanto espacio se pierde por epoca depende de las cifras del contador derecho (cada 2 que el motor se come
se vuelve un bloque y quita unos 1.6 bits): el mismo problema de tipo Collatz que freno acotar el tramo de doses y la
ventana fija. Tercera vez por la misma razon, asi que se cierra la candidata 2 como avance parcial (decision de MAR,
26 dic). Para retomarla haria falta la regla del motor: pasar a Lean al menos el caso en que se come palabras enteras.
