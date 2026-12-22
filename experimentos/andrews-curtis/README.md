# Andrews-Curtis: plan de trabajo

**Problema.** Toda presentacion balanceada del grupo trivial, <x1..xn | r1..rn>,
se reduce a <x1..xn | x1..xn> con movimientos AC? Abierto desde 1965.
Algunos candidatos a contraejemplo (familias Akbulut-Kirby y Miller-Schupp) han
ido cayendo: [Shehper et al., arXiv 2408.15332](https://arxiv.org/pdf/2408.15332)
resolvio varios con aprendizaje por refuerzo. Quedan casos sin resolver.

**Por que este problema.** Una solucion es una lista de movimientos que se
comprueba en milisegundos con `ac_verify.py`. No hay que confiar en nadie.

## Contenido
- `ac_verify.py`: verificador (movimientos `mul`, `inv`, `conj`).
- `test_ac_verify.py`: pruebas. Ejecutar: `python3 -m unittest -v test_ac_verify`
- Formato de una solucion (JSON): `{"n": 2, "relatores": [[1,2],[2]], "movimientos": [["mul",0,1,-1]]}`
  y se comprueba con `python3 ac_verify.py solucion.json`.

## Fases
1. **Reproducir.** Obtener las presentaciones de Akbulut-Kirby y Miller-Schupp
   del articulo (pendiente: confirmar si los autores publicaron el codigo;
   no pude localizar un repositorio). Verificar con `ac_verify.py` las
   soluciones que el articulo reporta.
2. **Linea base.** Busqueda codiciosa (greedy) y BFS sobre los casos abiertos.
3. **Agente.** PPO o busqueda guiada sobre el entorno AC, medir contra la linea base.
4. **Reporte.** Cada caso nuevo se guarda con su solucion verificada, y se
   reporta tambien lo que no funciono.

## Reglas
- No se declara nada resuelto sin pasar por `ac_verify.py`.
- Antes de decir que un caso es nuevo, buscarlo en la literatura.
- El verificador solo cubre movimientos AC; no demuestra ni refuta la conjetura.

## Linea base (2026-12-22)
`python3 ac_search.py 500 2 5 50` (greedy 500 nodos, BFS 50, relatores <= 24;
MS con n <= 2 y |w| <= 5, mas AK(2) y AK(3)).

| Metodo | Resueltos | AK(2) | AK(3) |
|---|---|---|---|
| greedy | 181/182 | si | no |
| BFS | 49/182 | no | no |

Las soluciones estan en `resultados_linea_base.json` y pasan `ac_verify.py`.

- **No son resultados nuevos.** Son casos pequenos; sirven para comparar metodos.
- Los 182 casos no son todos distintos: hay presentaciones MS equivalentes.
- BFS y greedy usan presupuestos de nodos distintos; no es una comparacion justa.
- Siguiente paso: MS hasta n = 7 y |w| = 7, que es el rango del articulo.

## Rango del articulo: MS con n <= 7 y |w| <= 7
`python3 ms_completo.py` (1197 casos; el articulo usa 1190). Primera pasada,
greedy con 500 nodos y relatores <= 24: **547 resueltos, 650 sin resolver**.

| n | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| resueltos de 171 | 171 | 139 | 101 | 57 | 37 | 25 | 17 |

El [articulo](https://arxiv.org/pdf/2408.15332) reporta 533 de 1190 con greedy y
1 millon de nodos. **No es comparable ni es una mejora:** aqui cada nodo prueba
todas las rotaciones antes de multiplicar (mucho mas trabajo por nodo) y el
conjunto de casos no es identico. "Sin resolver" solo significa que este metodo,
con este presupuesto, no encontro solucion.

Archivos: `ms_resueltos.json` (con movimientos), `ms_sin_resolver.json`.

## Segunda pasada
`python3 ms_pasada2.py` sobre los 650 pendientes, greedy con 2000 nodos y
relatores <= 40 (en dos tandas; la segunda con `ms_pasada2.py 540`).
**34 soluciones nuevas** verificadas en `ms_pasada2.jsonl`.

Total: **581 resueltos, 616 sin resolver** de 1197.

| n | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| resueltos de 171 | 171 | 139 | 101 | 71 | 49 | 31 | 19 |

`ms_sin_resolver.json` es la lista tras la primera pasada; hay que restarle las
soluciones de `ms_pasada2.jsonl`.

## Busqueda guiada por modelo
**Ojo: esta primera particion (semilla 0) mostro una ventaja que no se repitio.
Ver la evaluacion en 5 particiones, mas abajo.**

`python3 guiada.py`: red de una capa que estima los pasos que faltan, entrenada
con 382 soluciones de casos de entrenamiento (separados por palabra w) y probada
en 357 casos que no vio. Ambos metodos: 500 nodos, relatores <= 24.

| Metodo | Resueltos de 357 |
|---|---|
| greedy | 188 |
| guiada | 197 |

Solo greedy: 1. Solo guiada: 10. Soluciones de casos que las pasadas
anteriores no habian resuelto: 2.

| n | greedy | guiada | casos |
|---|---|---|---|
| 1 | 51 | 51 | 51 |
| 2 | 45 | 45 | 51 |
| 3 | 37 | 37 | 51 |
| 4 | 21 | 28 | 51 |
| 5 | 15 | 14 | 51 |
| 6 | 11 | 11 | 51 |
| 7 | 8 | 11 | 51 |

Limites: una sola particion y una sola semilla; los rasgos cuestan mas tiempo por
nodo (se comparan nodos, no tiempo); el modelo aprende de caminos que encontro
greedy. Los resultados estan en `guiada_resultados.jsonl`.

## Evaluacion en 5 particiones (conclusion: sin ventaja)
`python3 cruzada.py cruzada && python3 resumen_cruzada.py`. Semillas 1 a 5,
500 nodos, relatores <= 24, 4 procesos en la misma maquina.

| particion | casos | greedy | guiada | solo guiada | solo greedy | seg totales greedy | seg totales guiada | seg por resuelto g/guiada |
|---|---|---|---|---|---|---|---|---|
| 1 | 357 | 149 | 149 | 3 | 3 | 773 | 1476 | 5.2 / 9.9 |
| 2 | 357 | 167 | 173 | 7 | 1 | 714 | 1743 | 4.3 / 10.1 |
| 3 | 357 | 179 | 184 | 7 | 2 | 683 | 1334 | 3.8 / 7.2 |
| 4 | 357 | 164 | 155 | 0 | 9 | 736 | 1155 | 4.5 / 7.4 |
| 5 | 357 | 153 | 152 | 4 | 5 | 752 | 1303 | 4.9 / 8.6 |

Sumando las 5 particiones: greedy 812, guiada 813; solo guiada 21, solo greedy
20. Diferencia media +0.1 puntos (de -2.5 a +1.7). La guiada tardo 1.9 veces mas.

**Este modelo no mejora a greedy.** Las particiones comparten casos entre si,
asi que no son 5 experimentos independientes. No descarta otros modelos, rasgos
o datos de entrenamiento.

## Motor en Rust
`rust/` es una copia fiel de la busqueda greedy de `ac_search.py`.

    cargo build --release --manifest-path rust/Cargo.toml
    python3 motor_rust.py --comparar

A 500 nodos y relatores <= 24 da los mismos movimientos y nodos que Python en
los 1197 casos, **12x mas rapido** (210 s contra 2432 s sumados por caso, 4 en
paralelo). Cada solucion se sigue comprobando con `ac_verify.py`.

Con ese motor, 10000 nodos y relatores <= 40 sobre los 612 casos que nada
habia resuelto (`rust_10000.jsonl`): **26 nuevos**, verificados.
Total con todos los metodos: **611 resueltos, 586 sin resolver** de 1197.

| n | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|
| nuevos | 0 | 0 | 0 | 4 | 6 | 14 | 2 |
| resueltos de 171 | 171 | 139 | 101 | 77 | 57 | 45 | 21 |

## Verificador demostrado en Lean
`lean/AC.lean` define la equivalencia AC, programa el verificador y demuestra
`verify_sound`: si `verify` acepta, existe una cadena de movimientos AC hasta la
presentacion trivial. Sin `sorry`; axiomas: `propext`, `Quot.sound`.

    cd lean && lake build && cd ..
    python3 exportar_lean.py | lean/.lake/build/bin/comprobar

Resultado: **611 validas, 0 invalidas**.

Lo que la demostracion **no** cubre, y hay que revisar a mano:
- Que las definiciones `FreeEq`, `Equiv` y `Trivial` sean las correctas.
- La lectura del texto (`Main.lean`) y la generacion de los casos MS
  (`exportar_lean.py`, `ms_completo.py`).
- Es mas estricto que `ac_verify.py`: exige que los relatores finales sean ya
  una sola letra.
- No prueba ni refuta la conjetura de Andrews-Curtis.
