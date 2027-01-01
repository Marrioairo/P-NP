# La máquina `1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---`: cota de espacio y corrida larga

Carlos Mario Aguilar Castro (MAR), estudiante de Ingeniería en Ciberseguridad del TecNM, y equipo, con Claude. 25 de diciembre de 2026.

**La máquina sigue sin decidir.** Esto es un avance parcial. El registro cronológico, con intentos fallidos, está en
`BITACORA.md`.

## De quién es cada cosa
- **Del otro equipo** ([busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer), commit
  `a2d812c0`): la descripción de la máquina, la cascada `casc`, la relectura `rr`, el teorema `counting` y sus
  demostraciones en Lean. Ese repositorio no trae licencia, así que no copiamos sus archivos; `Espacio.lean` los
  importa. La demostración de `paso_t1` sigue el análisis por casos de su `step_t1_room`.
- **Nuestro**: la cantidad `espacio`, los teoremas de `Espacio.lean`, el saltador y los programas de esta carpeta.
- **Novedad**: no encontramos algo equivalente en ese repositorio al 24 de diciembre. No revisamos otras fuentes.

## El problema
A la izquierda la cinta guarda una cadena de dígitos binarios y bloques `110`. Un dígito deja pasar una llamada de cada
dos; un bloque pasa tres por cada una. A la derecha hay un contador en base 3. Cuando la cadena se llena hay un
*desborde*, que la reescribe. Para que la máquina se detenga, la cadena tendría que estar casi llena en un momento
preciso (un "P2 largo" del otro equipo).

## Demostrado en Lean (`Espacio.lean`)
`espacio`: empezar con `2^k` (`k` dígitos del tramo superior), duplicar por cada dígito y dividir entre 3, hacia abajo,
por cada bloque.

| Teorema | Qué dice |
|---|---|
| `casc_espacio` | Si `espacio > 0`, el desborde cabe y quedan al menos `espacio − 1` llamadas libres |
| `ovf_dos` | En particular basta `k ≥ 2t` con `t` bloques; antes se pedía `k ≥ 4t + 2` |
| `espacio_denso` | Basta tener dos dígitos por bloque en cada tramo, contado desde el tramo superior |
| `espacio_monotono` | Cuando la cadena se llena y se relee para el desborde siguiente, el espacio no baja |
| `ciclo_lleno` | Lo mismo sobre la cinta, cuando el desborde se absorbe: el siguiente también cabe |

Sin `sorry` ni `native_decide`; axiomas `propext`, `Classical.choice` y `Quot.sound`.

**Lo que no cubren:** entre un desborde y el siguiente, el extremo del motor escribe filas nuevas en la cadena.

## Calculado, no demostrado
- **Corrida larga** (`salto/`): 100,000 saltos, unos 96,925 desbordes reales, al menos ~10^58,145 pasos. **Sin alto.** El
  otro equipo publicó 2,354 desbordes y 4.2*10^1397 pasos.
- En esa corrida hubo 11,408 P2 largos. Desde el salto 50, el lugar libre en la cadena nunca bajó de 0.975 (en bits) del
  umbral anterior: ninguno estuvo cerca de detener la máquina.
- El tramo superior nunca perdió dígitos en 19,777 desbordes (desde el 5). Los bloques crecen más o menos como la raíz
  del número de desbordes (cociente 1.10 a 1.24 hasta 20,000; un solo punto a 96,925 da 1.40).
- **Transitorios cortos** (`transitorio/`): con contadores de hasta 11 palabras, en las 4 fases (16.8 millones de casos),
  ninguno se detiene y todos vuelven a desbordar.

El saltador usa el teorema `counting` del otro equipo para brincar las fases de conteo y simula lo demás celda por celda.
Lo comparamos con simulación directa en 196,993 saltos al azar y con 234 cintas del acelerador del otro equipo: todo igual.
Aun así confía en el programa, el compilador y el procesador.

## Qué no funcionó
- **"El motor baja el espacio, como mucho, en un factor acotado"**: falso. Un tramo de L doses en el contador quita unos
  1.585*L bits, y en la corrida larga hay retrocesos que pierden hasta 43 % del espacio; casi siempre se recupera en el desborde siguiente.
- **Describir el motor con una ventana fija**: llega a tomar 61 celdas del contador en 68 desbordes medidos.
- **Acotar el tramo de doses**: no encontramos cómo. Depende de potencias de 2 divididas entre 3 con redondeo, un problema
  del tipo de Collatz. En la corrida larga el tramo más largo fue de 9.

## Qué falta para decidirla
1. Demostrar que el tramo superior siempre crece.
2. Demostrar que los bloques nunca lo alcanzan.
3. Acotar el transitorio del motor después de cada desborde.

Las tres se reducen a una pieza: qué filas escribe el motor en la cadena después de un desborde que llega hasta él.
`espacio_monotono` ya cubre todo lo demás a nivel de cadena. Esa pieza depende de las cifras del contador derecho.

## Cierre (26 de diciembre de 2026)
Se cierra como avance parcial. Medido en los desbordes 20 a 398 (`motor/`): en 160 de 379 el motor se come un número
entero de palabras del contador derecho y al resto le suma 0, 1 o 2; los demás no siguen una regla tan simple. Cuánto
espacio se pierde depende de esas cifras, un problema de tipo Collatz con el que ya se toparon dos intentos anteriores.
Detalle en `BITACORA.md`. Para retomarla por este camino habría que pasar a Lean la regla del motor.

## Actualización (1 de enero de 2027)
El otro equipo publicó entre el 25 y el 27 de diciembre (commit `9783741a`) una reducción en Lean para esta máquina que no usa
la regla del motor: si un programa sobre dígitos y separadores nunca se atora, no se detiene (`not_halts_of_program`, `lean/Front.lean`). Falta
demostrar que nunca se atora. Es trabajo de ellos y no lo recompilamos. Quien retome la máquina debería empezar por ahí.

## Comprobar
```bash
LEAN_CACHE=off holdouts/1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---/lean/check.sh   # en el repositorio del otro equipo
./compilar.sh CARPETA_DE_busy-beaver-explorer                                       # aquí, con lean 4.34.0
python3 probar_espacio.py CARPETA_DE_LA_MAQUINA SEMILLA 20000
g++ -O3 -march=native -std=c++20 salto/salto.cpp -o /tmp/salto
/tmp/salto prueba 1 2000        # compara saltos al azar con la simulación directa
```
