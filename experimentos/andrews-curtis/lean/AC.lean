/-!
Verificador de trivializaciones de Andrews-Curtis para 2 generadores,
con demostracion de que solo acepta soluciones correctas.

Letras: 1 = x, 2 = y, -1 y -2 sus inversos.
-/

namespace AC

abbrev Word := List Int
abbrev Pres := Word × Word

/-! ## Definiciones matematicas (lo que un humano debe revisar) -/

def Gen (a : Int) : Prop := a = 1 ∨ a = -1 ∨ a = 2 ∨ a = -2

def inv (w : Word) : Word := (w.map (fun a => -a)).reverse

/-- Igualdad en el grupo libre: cancelar `a a⁻¹` y cerrar por equivalencia. -/
inductive FreeEq : Word → Word → Prop
  | cancel (u v : Word) (a : Int) : Gen a → FreeEq (u ++ a :: -a :: v) (u ++ v)
  | refl (w) : FreeEq w w
  | symm {u v} : FreeEq u v → FreeEq v u
  | trans {u v w} : FreeEq u v → FreeEq v w → FreeEq u w

/-- Equivalencia de Andrews-Curtis entre presentaciones <x, y | r, s>. -/
inductive Equiv : Pres → Pres → Prop
  | refl (p) : Equiv p p
  | trans {p q t} : Equiv p q → Equiv q t → Equiv p t
  | free {r s r' s'} : FreeEq r r' → FreeEq s s' → Equiv (r, s) (r', s')
  | mulL (r s) : Equiv (r, s) (r ++ s, s)
  | mulLinv (r s) : Equiv (r, s) (r ++ inv s, s)
  | mulR (r s) : Equiv (r, s) (r, s ++ r)
  | mulRinv (r s) : Equiv (r, s) (r, s ++ inv r)
  | invL (r s) : Equiv (r, s) (inv r, s)
  | invR (r s) : Equiv (r, s) (r, inv s)
  | conjL (r s g) : Gen g → Equiv (r, s) (g :: r ++ [-g], s)
  | conjR (r s g) : Gen g → Equiv (r, s) (r, g :: s ++ [-g])

/-- Presentacion trivial: {x, y} salvo orden e inversos. -/
def Trivial (p : Pres) : Prop :=
  ∃ a b, p = ([a], [b]) ∧
    ((a.natAbs = 1 ∧ b.natAbs = 2) ∨ (a.natAbs = 2 ∧ b.natAbs = 1))

/-! ## El programa -/

def isGen (a : Int) : Bool := a == 1 || a == -1 || a == 2 || a == -2

def reduce : Word → Word
  | [] => []
  | a :: w =>
    match reduce w with
    | [] => [a]
    | b :: t => if b = -a then t else a :: b :: t

inductive Move
  | mul (left : Bool) (inverse : Bool)  -- r <- r * s^±1  (o s <- s * r^±1)
  | inv (left : Bool)
  | conj (left : Bool) (g : Int)

def step (p : Pres) : Move → Option Pres
  | .mul true false => some (reduce (p.1 ++ p.2), p.2)
  | .mul true true => some (reduce (p.1 ++ inv p.2), p.2)
  | .mul false false => some (p.1, reduce (p.2 ++ p.1))
  | .mul false true => some (p.1, reduce (p.2 ++ inv p.1))
  | .inv true => some (inv p.1, p.2)
  | .inv false => some (p.1, inv p.2)
  | .conj true g => if isGen g then some (reduce (g :: p.1 ++ [-g]), p.2) else none
  | .conj false g => if isGen g then some (p.1, reduce (g :: p.2 ++ [-g])) else none

def run : Pres → List Move → Option Pres
  | p, [] => some p
  | p, m :: ms => (step p m).bind (fun q => run q ms)

def isFinal : Pres → Bool
  | ([a], [b]) =>
    (a.natAbs == 1 && b.natAbs == 2) || (a.natAbs == 2 && b.natAbs == 1)
  | _ => false

def verify (p : Pres) (ms : List Move) : Bool :=
  p.1.all isGen && p.2.all isGen &&
    match run (reduce p.1, reduce p.2) ms with
    | some q => isFinal q
    | none => false

/-! ## Demostracion -/

def Valid (w : Word) : Prop := ∀ a ∈ w, Gen a

theorem gen_of_isGen {a} (h : isGen a = true) : Gen a := by
  simp [isGen] at h
  unfold Gen
  omega

theorem gen_neg {a} (h : Gen a) : Gen (-a) := by
  unfold Gen at *
  omega

theorem valid_append {u v} (hu : Valid u) (hv : Valid v) : Valid (u ++ v) := by
  intro a ha
  rcases List.mem_append.mp ha with h | h
  · exact hu a h
  · exact hv a h

theorem valid_inv {w} (h : Valid w) : Valid (inv w) := by
  intro a ha
  unfold inv at ha
  rw [List.mem_reverse, List.mem_map] at ha
  obtain ⟨b, hb, rfl⟩ := ha
  exact gen_neg (h b hb)

theorem valid_conj {g w} (hg : Gen g) (h : Valid w) : Valid (g :: w ++ [-g]) := by
  intro a ha
  simp at ha
  rcases ha with rfl | ha | rfl
  · exact hg
  · exact h a ha
  · exact gen_neg hg

theorem freeEq_prepend (w : Word) {u v} (h : FreeEq u v) : FreeEq (w ++ u) (w ++ v) := by
  induction h with
  | cancel u v a ha =>
    rw [← List.append_assoc, ← List.append_assoc]
    exact .cancel (w ++ u) v a ha
  | refl => exact .refl _
  | symm _ ih => exact .symm ih
  | trans _ _ ih₁ ih₂ => exact .trans ih₁ ih₂

theorem reduce_spec (w : Word) (h : Valid w) :
    FreeEq w (reduce w) ∧ Valid (reduce w) := by
  induction w with
  | nil => exact ⟨.refl _, h⟩
  | cons a w ih =>
    have ha : Gen a := h a (by simp)
    have hw : Valid w := fun b hb => h b (by simp [hb])
    obtain ⟨he, hv⟩ := ih hw
    have hcons : FreeEq (a :: w) (a :: reduce w) := freeEq_prepend [a] he
    unfold reduce
    split
    case h_1 heq =>
      rw [heq] at hcons
      refine ⟨hcons, ?_⟩
      intro b hb
      simp at hb
      exact hb ▸ ha
    case h_2 b t heq =>
      rw [heq] at hcons hv
      split
      case isTrue hb =>
        subst hb
        refine ⟨.trans hcons (.cancel [] t a ha), ?_⟩
        intro c hc
        exact hv c (by simp [hc])
      case isFalse =>
        refine ⟨hcons, ?_⟩
        intro c hc
        rcases List.mem_cons.mp hc with rfl | hc
        · exact ha
        · exact hv c hc

theorem step_spec {p q : Pres} {m : Move} (h₁ : Valid p.1) (h₂ : Valid p.2)
    (h : step p m = some q) : Equiv p q ∧ Valid q.1 ∧ Valid q.2 := by
  obtain ⟨r, s⟩ := p
  have redL : ∀ w, Valid w → Equiv (w, s) (reduce w, s) := fun w hw =>
    .free (reduce_spec w hw).1 (.refl _)
  have redR : ∀ w, Valid w → Equiv (r, w) (r, reduce w) := fun w hw =>
    .free (.refl _) (reduce_spec w hw).1
  have val : ∀ w, Valid w → Valid (reduce w) := fun w hw => (reduce_spec w hw).2
  cases m with
  | mul left inverse =>
    cases left <;> cases inverse <;> simp [step] at h <;> subst h
    · have hw := valid_append h₂ h₁
      exact ⟨.trans (.mulR r s) (redR _ hw), h₁, val _ hw⟩
    · have hw := valid_append h₂ (valid_inv h₁)
      exact ⟨.trans (.mulRinv r s) (redR _ hw), h₁, val _ hw⟩
    · have hw := valid_append h₁ h₂
      exact ⟨.trans (.mulL r s) (redL _ hw), val _ hw, h₂⟩
    · have hw := valid_append h₁ (valid_inv h₂)
      exact ⟨.trans (.mulLinv r s) (redL _ hw), val _ hw, h₂⟩
  | inv left =>
    cases left <;> simp [step] at h <;> subst h
    · exact ⟨.invR r s, h₁, valid_inv h₂⟩
    · exact ⟨.invL r s, valid_inv h₁, h₂⟩
  | conj left g =>
    cases left <;> simp [step] at h <;> obtain ⟨hg, rfl⟩ := h <;>
      have hg := gen_of_isGen hg
    · have hw := valid_conj hg h₂
      exact ⟨.trans (.conjR r s g hg) (redR _ hw), h₁, val _ hw⟩
    · have hw := valid_conj hg h₁
      exact ⟨.trans (.conjL r s g hg) (redL _ hw), val _ hw, h₂⟩

theorem run_spec (ms : List Move) : ∀ p q : Pres, Valid p.1 → Valid p.2 →
    run p ms = some q → Equiv p q := by
  induction ms with
  | nil =>
    intro p q _ _ h
    simp [run] at h
    exact h ▸ .refl _
  | cons m ms ih =>
    intro p q h₁ h₂ h
    unfold run at h
    cases ht : step p m with
    | none => rw [ht] at h; cases h
    | some t =>
      rw [ht] at h
      obtain ⟨he, v₁, v₂⟩ := step_spec h₁ h₂ ht
      exact .trans he (ih t q v₁ v₂ h)

theorem final_spec {q : Pres} (h : isFinal q = true) : Trivial q := by
  unfold isFinal at h
  split at h
  case h_1 a b =>
    simp at h
    exact ⟨a, b, rfl, h⟩
  case h_2 => simp at h

/-- Teorema principal: el verificador nunca acepta una solucion falsa. -/
theorem verify_sound (p : Pres) (ms : List Move) (h : verify p ms = true) :
    ∃ t, Trivial t ∧ Equiv p t := by
  unfold verify at h
  simp only [Bool.and_eq_true] at h
  obtain ⟨⟨a₁, a₂⟩, h⟩ := h
  have v₁ : Valid p.1 := fun a ha => gen_of_isGen (List.all_eq_true.mp a₁ a ha)
  have v₂ : Valid p.2 := fun a ha => gen_of_isGen (List.all_eq_true.mp a₂ a ha)
  split at h
  case h_2 => simp at h
  case h_1 q hq =>
    refine ⟨q, final_spec h, ?_⟩
    have red : Equiv p (reduce p.1, reduce p.2) :=
      .free (reduce_spec _ v₁).1 (reduce_spec _ v₂).1
    exact .trans red (run_spec ms _ q (reduce_spec _ v₁).2 (reduce_spec _ v₂).2 hq)

end AC

#print axioms AC.verify_sound
