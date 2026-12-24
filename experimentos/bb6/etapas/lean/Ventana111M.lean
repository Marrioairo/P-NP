import MirrorStage

/-!
# 1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---: para detenerse, B tiene que leer 0 con 1 1 a su derecha

El metodo es del archivo `No111.lean` de fractal-geometry-explorer/busy-beaver-explorer (de sus autores), que lo hace para otra
maquina, 1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---. Aqui se adapta la idea (un invariante local que conserva cada paso salvo uno)
con un invariante recalculado para esta tabla; `TM`, `trans`, `init` y `halts_iff_mirror_A` se importan de su repositorio.

Lo que se demuestra, para toda cinta: las unicas transiciones que pueden dejar una ventana 111 a la derecha de la cabeza son B0 y D0,
las unicas que escriben 1 y van a la izquierda; D siempre llega con un 0 recien escrito a su derecha, asi que solo queda B0.
Toda parada pasa antes por el evento `P`: B lee 0, a su derecha hay 1 1 y a su izquierda 1.

NO demuestra que la maquina no se detenga, ni el lema de que una mitad izquierda sin 111 no se detiene: para eso falta demostrar que `P`
no ocurre.
-/

namespace H55410M

open TM

/-- Ventana 111 que empieza en la celda `k` de la cinta `t`. -/
def W3 (t : Tape) (k : Nat) : Prop := t k = true ∧ t (k + 1) = true ∧ t (k + 2) = true

/-- El invariante: ninguna ventana 111 a la derecha de la cabeza, y lo que cada estado sabe de sus vecinas. -/
structure Good (c : Config) : Prop where
  right : ∀ k, ¬ W3 c.r (k + 1)
  fB : c.st = .B → c.l 0 = true ∧ ¬ W3 c.r 0
  fD : c.st = .D → c.r 1 = false
  fE : c.st = .E → c.r 0 = false ∨ c.r 1 = false
  fF : c.st = .F → c.r 0 = false

/-- El evento: B lee 0 con 1 1 a la derecha y 1 a la izquierda (escribe la ventana 111 y se va a la izquierda). -/
def P (c : Config) : Prop := c.st = .B ∧ c.r 0 = false ∧ c.r 1 = true ∧ c.r 2 = true ∧ c.l 0 = true

theorem good_init : Good init := by
  refine ⟨?_, ?_, ?_, ?_, ?_⟩ <;> simp [W3, init, TM.blankCfg, TM.blank]

theorem good_no_halt (c : Config) (hg : Good c) : step c ≠ none := by
  obtain ⟨l, r, s⟩ := c
  have hF := hg.fF
  intro h
  cases s <;> cases hr : r 0 <;> simp_all [step, TM.step, trans]

theorem right_R (r : Tape) (hR : ∀ k, ¬ W3 r (k + 1)) : ∀ k, ¬ W3 (TM.tail r) (k + 1) :=
  fun k h => hR (k + 1) h

theorem right_L (a w : Bool) (r : Tape) (hR : ∀ k, ¬ W3 r (k + 1)) (h : ¬ (w = true ∧ r 1 = true ∧ r 2 = true)) :
    ∀ k, ¬ W3 (TM.cons a (TM.cons w (TM.tail r))) (k + 1)
  | 0 => h
  | j + 1 => hR j

/-- Todo paso conserva `Good`, salvo el evento `P`. -/
theorem good_step (c c' : Config) (hg : Good c) (hp : ¬ P c) (hs : step c = some c') : Good c' := by
  obtain ⟨l, r, s⟩ := c
  obtain ⟨hR, hB, hD, hE, hF⟩ := hg
  have hR0 : ¬ (r 1 = true ∧ r 2 = true ∧ r 3 = true) := hR 0
  simp only [P] at hp
  simp only [W3] at hB
  cases s <;> cases hr0 : r 0 <;> simp [step, TM.step, trans, hr0] at hs <;> subst hs <;>
    first
    | (refine ⟨right_R r hR, ?_, ?_, ?_, ?_⟩)
    | (refine ⟨right_L _ _ r hR (by simp_all), ?_, ?_, ?_, ?_⟩)
  all_goals (simp only [W3, TM.cons, TM.tail])
  all_goals (try simp_all)
  all_goals (cases h1 : r 1 <;> simp_all)

/-- Desde una configuracion `Good` la corrida no se detiene en `n` pasos si no pasa antes por `P`. -/
theorem good_run (n : Nat) : ∀ c : Config, Good c → (∀ m < n, ∀ d, steps m c = some d → ¬ P d) → steps n c ≠ none := by
  induction n with
  | zero => intro c _ _; simp [steps, TM.steps]
  | succ n ih =>
    intro c hg hno
    obtain ⟨c1, h1⟩ := Option.ne_none_iff_exists'.mp (good_no_halt c hg)
    have e : ∀ m, steps (m + 1) c = steps m c1 := fun m => TM.steps_succ_of_step trans m h1
    rw [e]
    exact ih c1 (good_step c c1 hg (hno 0 (by omega) c rfl) h1)
      (fun m hm d hd => hno (m + 1) (by omega) d (by rw [e]; exact hd))

/-- La parada, dicha con pasos: en algun momento no hay siguiente configuracion. -/
theorem steps_none_of_halts (h : HaltsFromBlank) : ∃ n, steps n init = none := by
  obtain ⟨n, c', hc', hstop⟩ := h
  refine ⟨n + 1, ?_⟩
  have key : ∀ (n : Nat) (c d : Config), steps n c = some d → step d = none → steps (n + 1) c = none := by
    intro n
    induction n with
    | zero =>
      intro c d h1 h2
      simp [steps, TM.steps] at h1; subst h1
      have h2' : TM.step trans c = none := h2
      simp [steps, TM.steps, h2']
    | succ n ih =>
      intro c d h1 h2
      cases hs : step c with
      | none => simp only [steps, TM.steps, step] at *; simp [hs] at h1
      | some c1 =>
        have e : ∀ m, steps (m + 1) c = steps m c1 := fun m => TM.steps_succ_of_step trans m hs
        rw [e]; rw [e] at h1; exact ih c1 d h1 h2
  exact key n init c' hc' hstop

/-- **Condicion necesaria para detenerse.** Si la maquina se detiene desde cinta vacia, antes pasa por `P`. -/
theorem halts_needs_P (h : HaltsFromBlank) : ∃ n c, steps n init = some c ∧ P c := by
  obtain ⟨n, hn⟩ := steps_none_of_halts h
  refine Classical.byContradiction fun hno => ?_
  exact good_run n init good_init (fun m _ d hd hp => hno ⟨m, d, hd, hp⟩) hn

/-- Lo mismo para la maquina original, 1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---. -/
theorem not_halts_of_no_P (h : ∀ n c, steps n init = some c → ¬ P c) : ¬ H55410.HaltsFromBlank := by
  intro hh
  obtain ⟨n, c, h1, h2⟩ := halts_needs_P (halts_iff_mirror_A.mp hh)
  exact h n c h1 h2

end H55410M

#print axioms H55410M.good_step
#print axioms H55410M.halts_needs_P
#print axioms H55410M.not_halts_of_no_P
