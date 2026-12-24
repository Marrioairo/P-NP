import StageReduction

/-!
# 1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC0RE_0LC---: eventos de la forma de etapa que se detienen

`Ev`, `lenc`, `enc`, `encT` y `StageChanges` son de `StageReduction.lean`, `Stage.lean` y `Layers.lean`
(fractal-geometry-explorer/busy-beaver-explorer). Cada cinta de aqui es un evento con tope a la izquierda (`.top`) y blanco
mas alla en los dos lados, y se detiene. Esto NO dice que la maquina se detenga desde la cinta en blanco: solo que
"todo evento vuelve a un evento" es falso si se pide para cualquier evento y no solo para los de la corrida real.
-/

namespace H9169

open TM

/-- Cinta 1: `101100100101010[0]1101`, cabeza en A sobre la celda entre corchetes. -/
def w1 : FCfg St := ⟨[false, true, false, true, false, true, false, false, true, false, false, true, true, false, true], [false, true, true, false, true], .A⟩

theorem w1_layout : w1.toCfg =
    ⟨cons false (lenc blank [.sep, .d2, .d2, .d1, .top]), cons false (enc zd [] (encT blank [] ([], []))), .A⟩ := rfl

theorem w1_ev : Ev w1.toCfg := ⟨blank, blank, [.sep, .d2, .d2, .d1, .top], [], [], ([], []), w1_layout⟩

/-- Da exactamente 135 pasos y en el siguiente lee la transicion de alto. -/
theorem w1_steps : (steps 135 w1.toCfg).isSome = true ∧ steps 136 w1.toCfg = none := by
  constructor
  · show (TM.steps trans 135 w1.toCfg).isSome = true
    rw [FCfg.steps_eq, Option.isSome_map]; decide +kernel
  · show TM.steps trans 136 w1.toCfg = none
    rw [FCfg.steps_eq, Option.map_eq_none_iff]; decide +kernel

/-- Cinta 2: `10110010010[0]110001011010`, cabeza en A sobre la celda entre corchetes. -/
def w2 : FCfg St := ⟨[false, true, false, false, true, false, false, true, true, false, true], [false, true, true, false, false, false, true, false, true, true, false, true, false], .A⟩

theorem w2_layout : w2.toCfg =
    ⟨cons false (lenc blank [.d2, .d2, .d1, .top]), cons false (enc zd [] (encT blank [] ([false], [true]))), .A⟩ := rfl

theorem w2_ev : Ev w2.toCfg := ⟨blank, blank, [.d2, .d2, .d1, .top], [], [], ([false], [true]), w2_layout⟩

/-- Da exactamente 199 pasos y en el siguiente lee la transicion de alto. -/
theorem w2_steps : (steps 199 w2.toCfg).isSome = true ∧ steps 200 w2.toCfg = none := by
  constructor
  · show (TM.steps trans 199 w2.toCfg).isSome = true
    rw [FCfg.steps_eq, Option.isSome_map]; decide +kernel
  · show TM.steps trans 200 w2.toCfg = none
    rw [FCfg.steps_eq, Option.map_eq_none_iff]; decide +kernel

/-- La version "para todo evento" del lema de los cambios de etapa es falsa en esta maquina. -/
theorem not_every_event_returns : ¬ ∀ c : Config, Ev c → ∃ s c', steps (s + 1) c = some c' ∧ Ev c' := by
  intro H
  have U : ∀ k, ∃ t c, k ≤ t ∧ steps t w2.toCfg = some c ∧ Ev c := by
    intro k
    induction k with
    | zero => exact ⟨0, _, Nat.le_refl _, rfl, w2_ev⟩
    | succ k ih =>
      obtain ⟨t, c, hk, ht, hc⟩ := ih
      obtain ⟨s, c', hs, hc'⟩ := H c hc
      exact ⟨t + (s + 1), c', by omega, steps_seq trans ht hs, hc'⟩
  obtain ⟨t, c, hk, ht, _⟩ := U 200
  obtain ⟨d, hd⟩ := steps_le trans (a := 200) (b := t - 200) (by rw [Nat.add_sub_cancel' hk]; exact ht)
  have h0 := w2_steps.2
  rw [show steps 200 w2.toCfg = some d from hd] at h0
  cases h0

#print axioms w1_ev
#print axioms w1_steps
#print axioms w2_steps
#print axioms not_every_event_returns

end H9169
