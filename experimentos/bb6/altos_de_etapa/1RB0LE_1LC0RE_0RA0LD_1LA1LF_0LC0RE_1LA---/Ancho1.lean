import StageReduction
/-! Un evento de etapa (`Ev`, definicion del otro equipo) desde el que 1RB0LE_1LC0RE_0RA0LD_1LA1LF_0LC0RE_1LA--- se detiene tras 1606 pasos.
No es una configuracion de la corrida desde la cinta en blanco: no dice que la maquina se detenga. -/
namespace H60779
open TM

/-- El evento, como listas finitas. -/
def cinta : FCfg St := ⟨[false, false, true, false, true, true, false, false, true, false, true, true, false, false, true, false, false, true, false, false, true, false, true, false, true, false, true, true, false, false, true, false, true, true, false, true, false, false, true, true, false, false, true, false, true], [false, false, false, true, false, true, true, false, true, false, true, false, false, false, true, false, false, false, true, false, true, true, false, false, false, true, false, true, false, true, false, false, false], .A⟩

theorem cinta_es_evento : Ev cinta.toCfg :=
  ⟨blank, blank, [.d0, .d1, .d0, .d1, .d0, .d0, .d0, .sep, .d1, .d0, .d1, .d2, .d1, .d0, .top], [false], [], ([true, false, false], [false, true, false]), rfl⟩

theorem cinta_se_detiene : ∃ c', steps 1606 cinta.toCfg = some c' ∧ step c' = none := by
  have h : ((fsteps 1606 cinta).any fun c => (fstep c).isNone) = true := by decide +kernel
  cases e : fsteps 1606 cinta with
  | none => rw [e] at h; cases h
  | some c =>
    rw [e] at h
    refine ⟨c.toCfg, ?_, ?_⟩
    · show TM.steps trans 1606 cinta.toCfg = _
      rw [FCfg.steps_eq]; show (fsteps 1606 cinta).map _ = _; rw [e]; rfl
    · show TM.step trans c.toCfg = none
      rw [FCfg.step_eq]
      have h' : (fstep c).isNone = true := h
      show (fstep c).map _ = none
      rw [Option.isNone_iff_eq_none.mp h']; rfl

/-- "De todo evento se llega a otro evento" es falso para esta maquina. -/
theorem no_todo_evento_regresa :
    ¬ ∀ c : Config, Ev c → ∃ s c', steps (s + 1) c = some c' ∧ Ev c' := by
  intro H
  have U : ∀ k, ∃ t c, k ≤ t ∧ steps t cinta.toCfg = some c ∧ Ev c := by
    intro k
    induction k with
    | zero => exact ⟨0, _, Nat.le_refl _, rfl, cinta_es_evento⟩
    | succ k ih =>
      obtain ⟨t, c, hk, ht, hc⟩ := ih
      obtain ⟨s, c', hs, hc'⟩ := H c hc
      exact ⟨t + (s + 1), c', by omega, steps_seq trans ht hs, hc'⟩
  obtain ⟨c', h1, h2⟩ := cinta_se_detiene
  obtain ⟨t, c, hk, ht, _⟩ := U (1606 + 1)
  obtain ⟨d, hd⟩ := steps_le trans (a := 1606 + 1) (b := t - (1606 + 1)) (by rw [Nat.add_sub_cancel' hk]; exact ht)
  have hn := steps_halt trans h1 h2 0
  rw [show 1606 + (0 + 1) = 1606 + 1 from rfl] at hn
  rw [hn] at hd; cases hd

#print axioms cinta_es_evento
#print axioms cinta_se_detiene
#print axioms no_todo_evento_regresa
end H60779
