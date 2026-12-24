# BB(6): busqueda en la maquina 151878

**Que es.** `1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE` esta **sin decidir** al 22
de diciembre de 2026: esta en la lista de 515 pendientes (linea 447) y no
encontramos ninguna prueba. Nadie sabe si se detiene.

**Que hay aqui.** Un motor propio que sigue su orbita. **Todavia no aporta un
resultado sobre si se detiene**. Lo comprobable hasta ahora: la regla de avance
rapido esta demostrada en Lean, y la orbita se ha seguido mas alla de las 2*10^14
reglas que el otro equipo reporta.

## La regla
B(x, y) es la cinta `1^(2x) F> 1^y`. La maquina se detiene si y solo si la orbita
de B(1, 0) llega a B(x, 2x+1), el centro exacto. La regla es de la wiki de
bbchallenge y de
[busy-beaver-explorer](https://github.com/fractal-geometry-explorer/busy-beaver-explorer)
(commit `050be45`); esta escrita al inicio de `src/main.rs`. La comprobamos contra
la maquina literal para x <= 30, y < 75 y en el primer millon de pasos
(`test_regla.py`).

**Demostrada para todo x, y** en `lean/Regla.lean` (propia, sin dependencias):
`regla_correcta` y `regla_alto` la ligan a la maquina paso a paso, y
`se_detiene_iff` dice que la maquina se detiene desde la cinta vacia si y solo si
la regla, iterada desde (1, 0), llega al alto. Axiomas: solo `propext` y
`Quot.sound`. En `Tent.lean`, el otro equipo aclara que esa regla no esta ligada
a la maquina; no sabemos si existe otra demostracion publicada.

La idea: con `G p q r` = `1^p 0 1^q F> 1^r`, B(x, y) es `G 0 (2x) y`, y cada
vuelta lleva `G p (q+2) (r+2)` a `G (p+4) q r`.

Lo que Lean no cubre: que el motor en Rust aplique bien la regla por bloques. Eso
descansa en la demostracion escrita en `src/main.rs` y en las comprobaciones de
abajo.

## Hasta donde se ha llegado
- Otro equipo: 6*10^13 reglas con estado publicado y, segun sus reportes
  internos, 2*10^14 (terminado el 14 de diciembre). Sin alto.
- Nosotros: en curso, por encima de 2*10^14 reglas y sin alto (ultima linea de
  `orbita.txt`). `orbita.txt` empieza en su estado publicado de 6*10^13
  reglas y tiene una linea "regla x y" cada 2*10^11; `orbita.txt.cerca` anota los
  casi-altos y el alto, si aparece. El tramo de 0 a 6*10^13 lo recalculamos
  completo en tres partes (`inicio-*.txt`): sin alto, y cada parte termina en el
  estado donde empieza la siguiente. La ultima llega al mismo estado que publico
  el otro equipo, asi que la orbita ya no depende de su calculo.

## Por que seguir
Es una heuristica, no una prueba. Los casi-altos aparecen a ritmo constante:
unos 0.26 altos esperados cada vez que las reglas se multiplican por 10. De
2*10^14 a 2*10^15 eso da cerca de 23 % de probabilidad. En contra: a estas
alturas ya se esperaban unos 4 y no hubo ninguno, asi que puede ser menos.

## El motor
36 reglas por paso, con una multiplicacion y una tabla. `src/main.rs` demuestra
por que es exacto y por que no puede saltarse un alto.

| comprobacion | resultado |
|---|---|
| bloques al azar y al borde del margen contra la regla paso a paso | iguales |
| primeras 10^10 reglas contra `tentfast` (otro equipo) | mismo estado y mismos casi-altos |
| 4*10^9 reglas desde 2*10^13, contra `tentfast` | mismo estado |
| 6*10^13 reglas desde `B(1,0)`, contra el estado publicado | mismo estado |
| regla de Lean contra la de Python, x < 60, y < 200 | iguales |
| velocidad, un hilo, maquina compartida | 1.3*10^9 reglas/s; `tentfast`, 0.47*10^9 |

    python3 -m unittest -v test_regla test_lean    # test_lean necesita Lean 4.34.0
    RUSTFLAGS="-C target-cpu=native" cargo test --release
    RUSTFLAGS="-C target-cpu=native" cargo build --release
    ./guardar.sh restaurar
    ./target/release/tienda vivo/orbita.txt 2000000000000000 200000000000   # retoma solo
    ./guardar.sh            # copia los registros de vivo/ para subirlos
    python3 comprobar.py    # la orbita es una sola cadena desde B(1, 0)
