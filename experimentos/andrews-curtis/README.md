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
