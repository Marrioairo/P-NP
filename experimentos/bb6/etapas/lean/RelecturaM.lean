import StageReduction

/-!
# 1RB0LE_1LC0RE_0RA0LD_1LA1RB_0LC0RF_0LC---: casi todo evento vuelve a ser evento en 5 u 8 pasos

`Ev`, `linc`, `evNext`, `StageChanges` y `not_halts_of_stage_changes` son de `StageReduction.lean` y los archivos que importa
(fractal-geometry-explorer/busy-beaver-explorer, de sus autores). Aqui no se copia nada suyo.

La cinta se relee tres celdas a la derecha: Q del primer item pasa a ser Z, y (P del primero, principio del segundo) pasa a ser
el item. Si Z empieza con 1, ese digito pasa a la izquierda en 8 pasos. Por eso `StageChanges` solo hay que probarlo en el
final de la cadena y donde falla el acarreo de la izquierda (`not_halts_of_end_changes`). NO demuestra que la maquina no se detenga.
-/

namespace H55410M

open TM

/-- Una palabra Q seguida de 0 es 0 seguido de la misma palabra leida como Z. -/
theorem qd_as_zd (q : List Bool) (X : Tape) : enc qd q (cons false X) = cons false (enc zd q X) := by
  induction q with
  | nil => rfl
  | cons b w ih => cases b <;> simp only [enc, qd, zd, app, ih]

/-- Una palabra P seguida de 1 es 1 seguido de la misma palabra leida como Q. -/
theorem pd_as_qd (p : List Bool) (X : Tape) : enc pd p (cons true X) = cons true (enc qd p X) := by
  induction p with
  | nil => rfl
  | cons b w ih => cases b <;> simp only [enc, pd, qd, app, ih]

/-- Las cinco primeras transiciones de todo evento con Z vacia, cuando la celda tras el 11 es 0. -/
theorem five (L X : Tape) :
    steps 5 ⟨cons false L, cons false (cons true (cons true (cons false X))), .A⟩ =
      some ⟨cons false (cons false (cons true (cons false L))), cons false X, .A⟩ := rfl

/-- **Relectura.** Con Z vacia y al menos dos items, 5 pasos despues la configuracion es otra vez un evento. -/
theorem reread (BL B : Tape) (us : List LU) (i : Item) (rest : List Item) (l : Item) :
    ∃ c', steps 5 ⟨cons false (lenc BL us), cons false (enc zd [] (encT B (i :: rest) l)), .A⟩ = some c' ∧ Ev c' := by
  obtain ⟨q, p⟩ := i
  obtain ⟨Y, hY⟩ : ∃ Y, encT B rest l = cons true (cons true Y) := by
    cases rest with
    | nil => exact ⟨_, rfl⟩
    | cons j r => exact ⟨_, rfl⟩
  have hR : (enc zd [] (encT B ((q, p) :: rest) l)) =
      cons true (cons true (cons false (enc zd q (encT (cons true Y) [] (p, []))))) := by
    show cons true (cons true (enc qd q (cons false (cons true (enc pd p (cons true (cons false (encT B rest l)))))))) = _
    rw [qd_as_zd, pd_as_qd, hY]; rfl
  rw [hR]
  exact ⟨_, five _ _, BL, cons true Y, .d0 :: us, q, [], (p, []), rfl⟩

/-- **Un digito 1 de Z se pasa a la izquierda.** Si Z empieza con 1, 8 pasos despues la configuracion es otra vez un evento:
ese digito sale de Z y entra como separador en las palabras de la izquierda. -/
theorem z_true (BL B : Tape) (us : List LU) (w : List Bool) (its : List Item) (l : Item) :
    steps 8 ⟨cons false (lenc BL us), cons false (enc zd (true :: w) (encT B its l)), .A⟩ =
      some ⟨cons false (lenc BL (.sep :: us)), cons false (enc zd w (encT B its l)), .A⟩ := rfl

/-- **Relectura del ultimo item.** Un solo item, seguido de una cinta que empieza con 101: tambien basta. -/
theorem reread_last (BL Y : Tape) (us : List LU) (q p : List Bool) :
    steps 5 ⟨cons false (lenc BL us),
        cons false (enc zd [] (encT (cons true (cons false (cons true Y))) [] (q, p))), .A⟩ =
      some ⟨cons false (lenc BL (.d0 :: us)), cons false (enc zd q (encT Y [] (p, []))), .A⟩ := by
  have hR : (enc zd [] (encT (cons true (cons false (cons true Y))) [] (q, p))) =
      cons true (cons true (cons false (enc zd q (encT Y [] (p, []))))) := by
    show cons true (cons true (enc qd q (cons false (cons true (enc pd p (cons true (cons false (cons true Y)))))))) = _
    rw [qd_as_zd, pd_as_qd]; rfl
  rw [hR]; exact five _ _

/-- Lo que falta de `StageChanges` tras las tres reglas: los eventos de la corrida donde la ley no esta definida y ademas
(i) Z es vacia, se lee un solo item y la cinta que sigue no empieza con 101 (el final de la cadena), o
(ii) Z empieza con 0 (entonces el lado derecho si tiene ley: lo que falla es el acarreo de la izquierda). -/
def EndChanges : Prop :=
  (∃ t c, steps t init = some c ∧ Ev c) ∧
  ∀ (t : Nat) (BL B : Tape) (us : List LU) (z : List Bool) (its : List Item) (l : Item),
    ((z = [] ∧ its = [] ∧ ¬ ∃ Y, B = cons true (cons false (cons true Y))) ∨ ∃ w, z = false :: w) →
    steps t init = some ⟨cons false (lenc BL us), cons false (enc zd z (encT B its l)), .A⟩ →
    (∀ (n : Nat) (us' : List LU) (r : List Bool × List Item × Item), linc n us = some us' → evNext z its l ≠ some r) →
    ∃ s c', steps (s + 1) ⟨cons false (lenc BL us), cons false (enc zd z (encT B its l)), .A⟩ = some c' ∧ Ev c'

theorem stageChanges_of_end (H : EndChanges) : StageChanges := by
  refine ⟨H.1, fun t BL B us z its l ht hn => ?_⟩
  cases z with
  | cons b w =>
    cases b with
    | false => exact H.2 t BL B us _ its l (Or.inr ⟨w, rfl⟩) ht hn
    | true => exact ⟨7, _, z_true BL B us w its l, BL, B, .sep :: us, w, its, l, rfl⟩
  | nil =>
    cases its with
    | cons i rest =>
      obtain ⟨c', h1, h2⟩ := reread BL B us i rest l
      exact ⟨4, c', h1, h2⟩
    | nil =>
      by_cases hB : ∃ Y, B = cons true (cons false (cons true Y))
      · obtain ⟨Y, rfl⟩ := hB
        obtain ⟨q, p⟩ := l
        exact ⟨4, _, reread_last BL Y us q p, BL, Y, .d0 :: us, q, [], (p, []), rfl⟩
      · exact H.2 t BL B us [] [] l (Or.inl ⟨rfl, rfl, hB⟩) ht hn

/-- En el caso (ii) la ley del lado derecho siempre esta definida: solo puede fallar `linc`. -/
theorem evNext_false (w : List Bool) (its : List Item) (l : Item) : ∃ r, evNext (false :: w) its l = some r := by
  exact ⟨_, rfl⟩

/-- La reduccion de sus autores, con la condicion recortada. -/
theorem not_halts_of_end_changes (H : EndChanges) : ¬ H55410.HaltsFromBlank :=
  not_halts_of_stage_changes (stageChanges_of_end H)

end H55410M

#print axioms H55410M.reread
#print axioms H55410M.not_halts_of_end_changes
#print axioms H55410M.z_true
#print axioms H55410M.evNext_false
