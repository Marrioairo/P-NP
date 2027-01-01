# Cambios

## 1.0.0 (2026-12-22)
- Catalogo complementario inicial.

## 1.1.0 (2026-12-22)
- Se agrega `contexto_base.json` (con nombre y TecNM; sin empresa ni infraestructura).

## 1.1.1 (2026-12-22)
- Se restauran el nombre del autor y el TecNM en `contexto_base.json`.

## 1.2.0 (2026-12-22)
- Carpeta experimentos/andrews-curtis con verificador y plan.

## 1.3.0 (2026-12-22)
- Linea base greedy/BFS para Andrews-Curtis con soluciones verificadas.

## 1.4.0 (2026-12-22)
- Miller-Schupp n<=7, |w|<=7: primera pasada greedy (547/1197).

## 1.5.0 (2026-12-22)
- Segunda pasada de Miller-Schupp (2000 nodos) completada.

## 1.6.0 (2026-12-22)
- Comparacion de busqueda guiada contra greedy en casos no vistos.

## 1.7.0 (2026-12-22)
- Evaluacion en 5 particiones: la busqueda guiada no mejora a greedy.

## 1.8.0 (2026-12-22)
- Motor greedy en Rust, identico a Python y 12x mas rapido.

## 1.9.0 (2026-12-22)
- 10000 nodos con el motor en Rust sobre los casos pendientes.

## 1.10.0 (2026-12-22)
- Verificador de Andrews-Curtis en Lean con demostracion de correccion.

## 1.11.0 (2026-12-22)
- BB(6), maquina 8084: reproduccion independiente completa; el total de pasos
  coincide con el publicado por busy-beaver-explorer. No es un descubrimiento.
- BB(6), maquina 151878 (sin decidir): motor propio y busqueda en curso, sin
  resultado todavia.

## 1.12.0 (2026-12-24)
- BB(6) 151878: demostracion en Lean, para todo x, y, de que la regla de avance rapido es la maquina (`experimentos/bb6/tienda/lean/Regla.lean`). No decide si se detiene.
