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
