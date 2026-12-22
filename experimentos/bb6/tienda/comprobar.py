"""Comprueba que los registros forman una sola orbita desde B(1, 0)."""
import os

AQUI = os.path.dirname(os.path.abspath(__file__))
z = (0, 1, 0)
for nombre in ("inicio-1.txt", "inicio-2.txt", "inicio-3.txt", "orbita.txt"):
    with open(os.path.join(AQUI, nombre)) as f:
        filas = [tuple(map(int, l.split())) for l in f if l.endswith("\n")]
    if filas[0] != z:
        raise SystemExit(f"{nombre} empieza en {filas[0]}, pero la cadena va en {z}")
    if any(b[0] <= a[0] for a, b in zip(filas, filas[1:])):
        raise SystemExit(f"{nombre}: reglas fuera de orden")
    z = filas[-1]
print(f"cadena continua desde B(1, 0) hasta la regla {z[0]:,}: B({z[1]}, {z[2]})")
