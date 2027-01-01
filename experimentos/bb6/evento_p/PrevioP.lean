import Ventana111M

/-!
# Lo que hay dos pasos antes del evento P en 1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---

`P` es el de `Ventana111M.lean`: B lee 0, con 1 1 a su derecha y 1 a su izquierda. Solo dos transiciones llevan a B
(A0 = `1RB` y D1 = `1RB`) y solo C1 = `0LD` lleva a D, asi que mirando la tabla hacia atras:

- `pre_P`: el paso anterior a `P` es A leyendo 0 con `0 1 1` a su derecha (`APre`) o D leyendo 1 con `0 1 1` a su
  derecha (`DPre`).
- `pre_DPre`: antes de `DPre`, C esta sobre la segunda celda de una racha `1 1 1 1`.
- `pre_APre`: antes de `APre`, C lee 0 con `0 0 1 1` a su derecha (A no puede venir de D0 = `1LA`, que deja un 1).

Solo lectura de la tabla; no dice que `P` no ocurra.
-/

namespace H55410M

open TM

/-- A lee 0 y a su derecha hay 0 1 1. -/
def APre (c : Config) : Prop := c.st = .A ∧ c.r 0 = false ∧ c.r 1 = false ∧ c.r 2 = true ∧ c.r 3 = true

/-- D lee 1 y a su derecha hay 0 1 1. -/
def DPre (c : Config) : Prop := c.st = .D ∧ c.r 0 = true ∧ c.r 1 = false ∧ c.r 2 = true ∧ c.r 3 = true

theorem pre_P (c c' : Config) (hs : step c = some c') (hp : P c') : APre c ∨ DPre c := by
  obtain ⟨l, r, s⟩ := c
  obtain ⟨hB, h0, h1, h2, _⟩ := hp
  cases s <;> cases hr : r 0 <;> simp [step, TM.step, trans, hr] at hs <;> subst hs <;>
    simp_all [APre, DPre, TM.tail, TM.cons]

theorem pre_DPre (b c : Config) (hs : step b = some c) (hd : DPre c) :
    b.st = .C ∧ b.l 0 = true ∧ b.r 0 = true ∧ b.r 1 = true ∧ b.r 2 = true := by
  obtain ⟨l, r, s⟩ := b
  obtain ⟨hD, h0, h1, h2, h3⟩ := hd
  cases s <;> cases hr : r 0 <;> simp [step, TM.step, trans, hr] at hs <;> subst hs <;>
    simp_all [TM.tail, TM.cons]

theorem pre_APre (b c : Config) (hs : step b = some c) (ha : APre c) :
    b.st = .C ∧ b.r 0 = false ∧ b.r 1 = false ∧ b.r 2 = false ∧ b.r 3 = true ∧ b.r 4 = true := by
  obtain ⟨l, r, s⟩ := b
  obtain ⟨hA, h0, h1, h2, h3⟩ := ha
  cases s <;> cases hr : r 0 <;> simp [step, TM.step, trans, hr] at hs <;> subst hs <;>
    simp_all [TM.tail, TM.cons]

end H55410M

#print axioms H55410M.pre_P
#print axioms H55410M.pre_DPre
#print axioms H55410M.pre_APre
