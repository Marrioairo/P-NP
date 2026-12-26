import Machine
import ReChain
import Break
import Ovf
import Room
import Reread

/-!
# 1RB0LD_0LC0RE_1LA0RD_0RB0LD_1RC1RF_1RA---: el espacio de una cadena que se desborda

Este archivo es nuestro (Carlos Mario Aguilar Castro, MAR, estudiante de Ingenieria en Ciberseguridad del TecNM, y equipo, con Claude). Se apoya en los archivos del equipo de
busy-beaver-explorer (commit a2d812c0): `casc`, `ovf`, `capOK` y los lemas de `Room.lean` son suyos.

`Room.lean` demuestra que el desborde de la cadena cabe si la corrida superior tiene `k >= 4 t + 2` digitos,
con `t` el numero de bloques `110`. Aqui se demuestra una condicion mas debil:

* `espacio rs k`: se empieza con `2^k`; cada digito duplica y cada bloque divide entre 3 (hacia abajo).
* `casc_espacio`: si `espacio rs k > 0`, el desborde cabe, y la cadena que queda admite todavia al menos
  `espacio rs k - 1` llamadas (`6 * espacio rs k - 1` si el corte sale en F o C).
* `espacio_denso`: basta con dos digitos por bloque en cada tramo contado desde la corrida superior.
* `espacio_k`: en particular basta `k >= 2 t`.
* `espacio_no_baja`: **el espacio no baja** cuando la cadena que deja un desborde se llena y se relee como la
  cadena del desborde siguiente. Falta el extremo del motor, que escribe filas nuevas y no esta cubierto.
* `ciclo_espacio`: lo mismo dicho sobre la cinta cuando el desborde se absorbe.
* `ovf_espacio`: el desborde de la cadena completa con esa hipotesis.

No decide la maquina.
-/

set_option linter.unusedSimpArgs false

namespace H122751

open TM

/-- `2^k`, duplicado por cada digito y dividido entre 3 por cada bloque. -/
def espacio : List TReg → Nat → Nat
  | [], k => 2 ^ k
  | .t1 :: rs, k => espacio rs k / 3
  | _ :: rs, k => 2 * espacio rs k

/-- Lo que conserva la cascada: la cadena encaja y admite `R - 1` llamadas (`6 R - 1` tras un corte en F o C). -/
def InvE : Res → Nat → Prop
  | .brk .D rows, R => okOut (.brk .D rows) = true ∧ capOK rows (R - 1) ∧
      ((∃ b rest, rows = .r (.t6 b) :: rest) ∨ (∃ rest, rows = .r .t7 :: rest) ∨ R < 3)
  | .brk .F rows, R => okOut (.brk .F rows) = true ∧ capOK rows (6 * R - 1)
  | .brk .C rows, R => okOut (.brk .C rows) = true ∧ capOK rows (6 * R - 1)
  | .abs rows, R => okOut (.abs rows) = true ∧ capOK rows (R - 1)
  | _, _ => False

theorem okOut_of_invE (o : Res) (R : Nat) (h : InvE o R) : okOut o = true := by
  match o, h with
  | .brk .D _, h => exact h.1
  | .brk .F _, h => exact h.1
  | .brk .C _, h => exact h.1
  | .abs _, h => exact h.1

theorem paso_t0 (b : Bool) (m0 : Nat) (o0 : Res) (R : Nat) (hR : 0 < R) (hi : InvE o0 R) :
    ∃ m o, cstep (.t0 b) m0 o0 = some (m, o) ∧ InvE o (2 * R) := by
  match o0, hi with
  | .abs rows, ⟨hok, hc⟩ =>
    rw [okA] at hok
    refine ⟨_, _, rfl, (okA _).2 ⟨fit_cons _ _ 0 hok.1 hok.2 rfl, rfl⟩, ?_⟩
    rw [cap_cons]; exact cap_by _ _ _ hc (by simp [PR.carry, TReg.carry]; omega)
  | .brk .D rows, ⟨hok, hc, _⟩ =>
    rw [okD] at hok
    refine ⟨_, _, rfl, (okD _).2 ⟨fit_cons _ _ 3 hok.1 hok.2 rfl, rfl⟩, ?_, Or.inl ⟨false, rows, rfl⟩⟩
    rw [cap_cons]; exact cap_by _ _ _ hc (by simp [t6f, PR.carry, TReg.carry]; omega)
  | .brk .F rows, ⟨hok, hc⟩ =>
    rw [okF] at hok
    obtain ⟨r2, hr2⟩ := pab_of_cap rows _ 2 hc (by omega)
    obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 2 2 hr2
    refine ⟨2 * m0 + 1 - b.toNat, .brk .D (.r .t7 :: r2), by simp [cstep, hr2], ?_⟩
    refine ⟨(okD _).2 ⟨fit_cons _ _ 2 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_, Or.inr (Or.inl ⟨r2, rfl⟩)⟩
    rw [cap_cons]
    exact cap_after rows 2 _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry]; omega))
  | .brk .C rows, ⟨hok, hc⟩ =>
    rw [okC] at hok
    obtain ⟨r2, hr2⟩ := pab_of_cap rows _ 2 hc (by omega)
    obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 2 2 hr2
    refine ⟨2 * m0 + 1 - b.toNat, .brk .D (.r .t7 :: r2), by simp [cstep, hr2], ?_⟩
    refine ⟨(okD _).2 ⟨fit_cons _ _ 2 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_, Or.inr (Or.inl ⟨r2, rfl⟩)⟩
    rw [cap_cons]
    exact cap_after rows 2 _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry]; omega))

/-- Un bloque: el analisis por casos sigue el de `step_t1_room` (Room.lean), con la cota nueva. -/
theorem paso_t1 (m0 : Nat) (o0 : Res) (R : Nat) (hR : 0 < R / 3) (hi : InvE o0 R) :
    ∃ m o, cstep .t1 m0 o0 = some (m, o) ∧ InvE o (R / 3) := by
  rcases (by omega : m0 % 3 = 0 ∨ m0 % 3 = 1 ∨ m0 % 3 = 2) with hj | hj | hj
  · -- 0 calls before
    match o0, hi with
    | .abs rows, ⟨hok, hc⟩ =>
      rw [okA] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ (2 - m0 % 3) hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 _ 0 hr2
      refine ⟨m0 / 3, .abs (.r .t1 :: r2), by simp [cstep, hr2], ?_⟩
      refine ⟨(okA _).2 ⟨fit_cons _ _ 0 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows _ _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry]; omega))
    | .brk .D rows, ⟨hok, hc, hshape⟩ =>
      rw [okD] at hok
      rcases hshape with ⟨b, rest, rfl⟩ | ⟨rest, rfl⟩ | hs
      · refine ⟨m0 / 3, .brk .D (.r .t7 :: .r (.t16 b) :: rest), by simp [cstep, hj], ?_⟩
        have hp := hok.1
        refine ⟨(okD _).2 ⟨?_, rfl⟩, ?_, Or.inr (Or.inl ⟨_, rfl⟩)⟩
        · have hr : pwfb (.r (.t16 b) :: rest) = true := by
            cases rest with
            | nil => rfl
            | cons r3 rest => simp only [pwfb, Bool.and_eq_true, beq_iff_eq] at hp ⊢; exact hp
          exact fit_cons _ _ 2 hr rfl rfl
        · rw [cap_cons] at hc
          rw [cap_cons, cap_cons]
          exact cap_by _ _ _ hc (by cases b <;> simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true] <;> omega)
      · refine ⟨m0 / 3, .brk .D (.r .t7 :: .r .t18 :: rest), by simp [cstep, hj], ?_⟩
        have hp := hok.1
        refine ⟨(okD _).2 ⟨?_, rfl⟩, ?_, Or.inr (Or.inl ⟨_, rfl⟩)⟩
        · have hr : pwfb (.r .t18 :: rest) = true := by
            cases rest with
            | nil => rfl
            | cons r3 rest => simp only [pwfb, Bool.and_eq_true, beq_iff_eq] at hp ⊢; exact hp
          exact fit_cons _ _ 2 hr rfl rfl
        · rw [cap_cons] at hc
          rw [cap_cons, cap_cons]
          exact cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry]; omega)
      · omega
    | .brk .F rows, ⟨hok, hc⟩ =>
      rw [okF] at hok
      refine ⟨m0 / 3, .abs (.j :: rows), by simp [cstep, hj], ?_⟩
      refine ⟨(okA _).2 ⟨fit_cons _ _ 2 hok.1 hok.2 rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      cases hn : R / 3 - 1 with
      | zero => exact cap_by _ _ _ hc (by simp only [PR.carry]; omega)
      | succ n => exact cap_by _ _ _ hc (by simp only [PR.carry, Bool.toNat_false]; omega)
    | .brk .C rows, ⟨hok, hc⟩ =>
      rw [okC] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ 1 hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 1 2 hr2
      refine ⟨m0 / 3, .abs (.r (.t4 false) :: r2), by simp [cstep, hj, hr2], ?_⟩
      refine ⟨(okA _).2 ⟨fit_cons _ _ 2 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows 1 _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true]; omega))
  · -- 1 calls before
    match o0, hi with
    | .abs rows, ⟨hok, hc⟩ =>
      rw [okA] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ (2 - m0 % 3) hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 _ 0 hr2
      refine ⟨m0 / 3, .abs (.r .t1 :: r2), by simp [cstep, hr2], ?_⟩
      refine ⟨(okA _).2 ⟨fit_cons _ _ 0 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows _ _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry]; omega))
    | .brk .D rows, ⟨hok, hc, _⟩ =>
      rw [okD] at hok
      refine ⟨m0 / 3, .brk .F (.r (.t16 false) :: rows), by simp [cstep, hj], ?_⟩
      refine ⟨(okF _).2 ⟨fit_cons _ _ 3 hok.1 hok.2 rfl, rfl⟩, ?_⟩
      rw [cap_cons]; exact cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true]; omega)
    | .brk .F rows, ⟨hok, hc⟩ =>
      rw [okF] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ 2 hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 2 2 hr2
      refine ⟨m0 / 3, .abs (.r (.t4 false) :: r2), by simp [cstep, hj, hr2], ?_⟩
      refine ⟨(okA _).2 ⟨fit_cons _ _ 2 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows 2 _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true]; omega))
    | .brk .C rows, ⟨hok, hc⟩ =>
      rw [okC] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ 2 hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 2 2 hr2
      refine ⟨m0 / 3, .abs (.r (.t4 false) :: r2), by simp [cstep, hj, hr2], ?_⟩
      refine ⟨(okA _).2 ⟨fit_cons _ _ 2 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows 2 _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true]; omega))
  · -- 2 calls before
    match o0, hi with
    | .abs rows, ⟨hok, hc⟩ =>
      rw [okA] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ (2 - m0 % 3) hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 _ 0 hr2
      refine ⟨m0 / 3, .abs (.r .t1 :: r2), by simp [cstep, hr2], ?_⟩
      refine ⟨(okA _).2 ⟨fit_cons _ _ 0 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows _ _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry]; omega))
    | .brk .D rows, ⟨hok, hc, _⟩ =>
      rw [okD] at hok
      refine ⟨m0 / 3, .brk .C (.r (.t16 false) :: rows), by simp [cstep, hj], ?_⟩
      refine ⟨(okC _).2 ⟨fit_cons _ _ 3 hok.1 hok.2 rfl, rfl⟩, ?_⟩
      rw [cap_cons]; exact cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true]; omega)
    | .brk .F rows, ⟨hok, hc⟩ =>
      rw [okF] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ 2 hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 2 2 hr2
      refine ⟨m0 / 3, .brk .C (.r .t18 :: r2), by simp [cstep, hj, hr2], ?_⟩
      refine ⟨(okC _).2 ⟨fit_cons _ _ 2 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows 2 _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true]; omega))
    | .brk .C rows, ⟨hok, hc⟩ =>
      rw [okC] at hok
      obtain ⟨r2, hr2⟩ := pab_of_cap rows _ 2 hc (by omega)
      obtain ⟨f1, f2⟩ := pabsorb_fit rows r2 2 2 hr2
      refine ⟨m0 / 3, .brk .C (.r .t18 :: r2), by simp [cstep, hj, hr2], ?_⟩
      refine ⟨(okC _).2 ⟨fit_cons _ _ 2 (f1.trans hok.1) (f2.trans hok.2) rfl, rfl⟩, ?_⟩
      rw [cap_cons]
      exact cap_after rows 2 _ r2 hr2 (cap_by _ _ _ hc (by simp only [PR.carry, TReg.carry, Bool.toNat_false, Bool.toNat_true]; omega))


/-- **El desborde cabe siempre que el espacio no llegue a 0.** -/
theorem casc_espacio (k : Nat) : ∀ rs : List TReg, OnlyQ0 rs → 0 < espacio rs k →
    ∃ m o, casc rs k = some (m, o) ∧ InvE o (espacio rs k) := by
  intro rs
  induction rs with
  | nil =>
    intro _ _
    have hok : okOut (.brk .D (List.replicate k t6f)) = true := by
      rw [okD]
      refine ⟨pwfb_zeros k, ?_⟩
      cases k <;> rfl
    refine ⟨0, .brk .D (List.replicate k t6f), by simp [casc, hok], hok, ?_, ?_⟩
    · exact cap_zeros k _ (by have := Nat.one_le_two_pow (n := k); simp only [espacio]; omega)
    · cases k with
      | zero => exact Or.inr (Or.inr (by simp [espacio]))
      | succ k => exact Or.inl ⟨false, List.replicate k t6f, rfl⟩
  | cons x rs ih =>
    intro hq hR
    obtain ⟨hx, hq'⟩ := hq
    rcases hx with rfl | ⟨b, rfl⟩
    · have hR' : 0 < espacio rs k / 3 := hR
      obtain ⟨m0, o0, hc, hi⟩ := ih hq' (by omega)
      obtain ⟨m, o, hs, hi'⟩ := paso_t1 m0 o0 _ hR' hi
      exact ⟨m, o, by simp [casc, hc, hs, okOut_of_invE o _ hi'], hi'⟩
    · have hR' : 0 < 2 * espacio rs k := hR
      obtain ⟨m0, o0, hc, hi⟩ := ih hq' (by omega)
      obtain ⟨m, o, hs, hi'⟩ := paso_t0 b m0 o0 _ (by omega) hi
      exact ⟨m, o, by simp [casc, hc, hs, okOut_of_invE o _ hi'], hi'⟩

/-- **Desborde de la cadena completa**, con `espacio rs k > 0` en lugar de `k >= 4 t + 2`. -/
theorem ovf_espacio (Z : Tape) (k : Nat) (rs : List TReg) (hq : OnlyQ0 rs) (hR : 0 < espacio rs k) :
    ∃ m o L1, casc rs k = some (m, o) ∧ InvE o (espacio rs k) ∧
      Pn Q0 m (tencs rs (dones k (wo (wz Z)))) L1 ∧ Out o L1 (wd0t Z) := by
  obtain ⟨m, o, hc, hi⟩ := casc_espacio k rs hq hR
  obtain ⟨L1, h1, h2⟩ := ovf Z k rs m o hc
  exact ⟨m, o, L1, hc, hi, h1, h2⟩

/-! ## Dos digitos por bloque -/

/-- `e` cuenta `k` mas los digitos menos dos por bloque; la condicion pide que nunca baje de 0. -/
def Denso : List TReg → Nat → Nat → Prop
  | [], k, e => e = k
  | .t1 :: rs, k, e => Denso rs k (e + 2)
  | _ :: rs, k, e => ∃ e', e = e' + 1 ∧ Denso rs k e'

theorem espacio_denso (k : Nat) : ∀ (rs : List TReg) (e : Nat), Denso rs k e → 2 ^ e ≤ espacio rs k := by
  intro rs
  induction rs with
  | nil => intro e h; cases h; exact Nat.le_refl _
  | cons x rs ih =>
    intro e h
    cases x with
    | t1 =>
      have h1 := ih (e + 2) h
      have h2 : 2 ^ (e + 2) = 2 ^ e * 4 := by rw [Nat.pow_add]
      show 2 ^ e ≤ espacio rs k / 3
      omega
    | _ =>
      obtain ⟨e', rfl, h⟩ := h
      have h1 := ih e' h
      have h2 : 2 ^ (e' + 1) = 2 ^ e' * 2 := Nat.pow_succ ..
      show 2 ^ (e' + 1) ≤ 2 * espacio rs k
      omega

/-- Basta `k >= 2 t`, sin condicion sobre los digitos; y el espacio es al menos `2^(k - 2t)`. -/
theorem espacio_k (k : Nat) : ∀ rs : List TReg, 2 * nT rs ≤ k → 2 ^ (k - 2 * nT rs) ≤ espacio rs k := by
  intro rs
  induction rs with
  | nil => intro _; exact Nat.le_refl _
  | cons x rs ih =>
    intro h
    cases x with
    | t1 =>
      simp only [nT] at h ⊢
      have h1 := ih (by omega)
      have h2 : 2 ^ (k - 2 * nT rs) = 2 ^ (k - 2 * (nT rs + 1)) * 4 := by
        rw [show k - 2 * nT rs = k - 2 * (nT rs + 1) + 2 by omega, Nat.pow_add]
      show _ ≤ espacio rs k / 3
      omega
    | _ =>
      have h1 := ih h
      show _ ≤ 2 * espacio rs k
      simp only [nT]; omega

/-- El desborde de la cadena completa con `k >= 2 t` (antes `k >= 4 t + 2`). -/
theorem ovf_dos (Z : Tape) (k : Nat) (rs : List TReg) (hq : OnlyQ0 rs) (hk : 2 * nT rs ≤ k) :
    ∃ m o L1, casc rs k = some (m, o) ∧ InvE o (espacio rs k) ∧
      Pn Q0 m (tencs rs (dones k (wo (wz Z)))) L1 ∧ Out o L1 (wd0t Z) :=
  ovf_espacio Z k rs hq (Nat.lt_of_lt_of_le (Nat.two_pow_pos _) (espacio_k k rs hk))

/-! ## El espacio no baja de un desborde al siguiente

La cadena que deja un desborde se llena y se vuelve a leer (`rr`, Reread.lean) como cadena de desborde. `medida` es el
espacio de una cadena reescrita, sin mirar el valor de sus digitos. Llenar no la cambia (`pabsorb_medida`), releer
la convierte exactamente en el espacio de la cadena nueva (`rr_medida`), y la cascada nunca la deja por debajo del
espacio de la cadena de partida (`casc_medida`). -/

def medida : List PR → Nat
  | [] => 1
  | .r .t1 :: rows => medida rows / 3
  | .r .t7 :: rows => medida rows / 3
  | .r .t18 :: rows => medida rows / 3
  | _ :: rows => 2 * medida rows

/-- Regiones que puede dejar una cascada. -/
def Sale : PR → Prop
  | .j => True
  | .r (.t0 _) => True
  | .r .t1 => True
  | .r (.t4 _) => True
  | .r (.t6 _) => True
  | .r .t7 => True
  | .r (.t16 _) => True
  | .r .t18 => True
  | _ => False

/-- La cadena encaja, responde al protocolo `t`, y al extremo lejano le llega el protocolo 3. -/
def Encaja : Nat → List PR → Prop
  | t, [] => t = 3
  | t, r :: rows => r.ty = t ∧ Sale r ∧ Encaja r.nx rows

theorem upd_medida (r : PR) (n : Nat) (rows rows2 : List PR) (h : medida rows2 = medida rows) :
    medida (r.upd n :: rows2) = medida (r :: rows) := by
  rcases r with x | _
  · cases x <;> simp only [PR.upd, TReg.upd, medida, h]
  · cases n <;> simp only [PR.upd, TReg.upd, medida, h]

theorem upd_sale (r : PR) (n : Nat) (h : Sale r) : Sale (r.upd n) := by
  rcases r with x | _
  · cases x <;> first | exact h | trivial
  · cases n <;> trivial

theorem pabsorb_medida : ∀ (rows : List PR) (n t : Nat) (rows2 : List PR), pabsorb rows n = some rows2 →
    Encaja t rows → Encaja t rows2 ∧ medida rows2 = medida rows := by
  intro rows
  induction rows with
  | nil =>
    intro n t rows2 h he
    simp only [pabsorb] at h
    by_cases hn : n = 0
    · subst hn; simp at h; subst h; exact ⟨he, rfl⟩
    · simp [hn] at h
  | cons r rows ih =>
    intro n t rows2 h he
    simp only [pabsorb, Option.map_eq_some_iff] at h
    obtain ⟨rs2, h1, rfl⟩ := h
    obtain ⟨h2, h3⟩ := ih _ _ _ h1 he.2.2
    refine ⟨⟨(pr_upd_tn r n).1.trans he.1, upd_sale r n he.2.1, ?_⟩, upd_medida r n _ _ h3⟩
    rw [(pr_upd_tn r n).2]; exact h2

/-- Lo que conserva la cascada sobre la medida. -/
def InvM : Res → Nat → Prop
  | .brk .D rows, R => Encaja 3 rows ∧ R ≤ medida rows
  | .brk .F rows, R => Encaja 2 rows ∧ 6 * R ≤ medida rows
  | .brk .C rows, R => Encaja 2 rows ∧ 6 * R ≤ medida rows
  | .abs rows, R => Encaja 0 rows ∧ R ≤ medida rows
  | _, _ => False

theorem med_t0 (b : Bool) (m0 m : Nat) (o0 o : Res) (R : Nat) (hs : cstep (.t0 b) m0 o0 = some (m, o))
    (hi : InvM o0 R) : InvM o (2 * R) := by
  match o0, hi with
  | .abs rows, ⟨he, hm⟩ =>
    simp only [cstep, Option.some.injEq, Prod.mk.injEq] at hs
    obtain ⟨-, rfl⟩ := hs
    exact ⟨⟨rfl, trivial, he⟩, by simp only [medida]; omega⟩
  | .brk .D rows, ⟨he, hm⟩ =>
    simp only [cstep, Option.some.injEq, Prod.mk.injEq] at hs
    obtain ⟨-, rfl⟩ := hs
    exact ⟨⟨rfl, trivial, he⟩, by simp only [t6f, medida]; omega⟩
  | .brk .F rows, ⟨he, hm⟩ =>
    simp only [cstep, Option.map_eq_some_iff, Prod.mk.injEq] at hs
    obtain ⟨r2, hr2, -, rfl⟩ := hs
    obtain ⟨h1, h2⟩ := pabsorb_medida _ _ _ _ hr2 he
    exact ⟨⟨rfl, trivial, h1⟩, by simp only [medida, h2]; omega⟩
  | .brk .C rows, ⟨he, hm⟩ =>
    simp only [cstep, Option.map_eq_some_iff, Prod.mk.injEq] at hs
    obtain ⟨r2, hr2, -, rfl⟩ := hs
    obtain ⟨h1, h2⟩ := pabsorb_medida _ _ _ _ hr2 he
    exact ⟨⟨rfl, trivial, h1⟩, by simp only [medida, h2]; omega⟩

theorem med_t1 (m0 m : Nat) (o0 o : Res) (R : Nat) (hs : cstep .t1 m0 o0 = some (m, o))
    (hi : InvM o0 R) : InvM o (R / 3) := by
  match o0, hi with
  | .abs rows, ⟨he, hm⟩ =>
    simp only [cstep, Option.map_eq_some_iff, Prod.mk.injEq] at hs
    obtain ⟨r2, hr2, -, rfl⟩ := hs
    obtain ⟨h1, h2⟩ := pabsorb_medida _ _ _ _ hr2 he
    exact ⟨⟨rfl, trivial, h1⟩, by simp only [medida, h2]; omega⟩
  | .brk .D rows, ⟨he, hm⟩ =>
    simp only [cstep] at hs
    split at hs
    · split at hs
      · simp only [Option.some.injEq, Prod.mk.injEq] at hs
        obtain ⟨-, rfl⟩ := hs
        exact ⟨⟨rfl, trivial, rfl, trivial, he.2.2⟩, by simp only [medida] at hm ⊢; omega⟩
      · simp only [Option.some.injEq, Prod.mk.injEq] at hs
        obtain ⟨-, rfl⟩ := hs
        exact ⟨⟨rfl, trivial, rfl, trivial, he.2.2⟩, by simp only [medida] at hm ⊢; omega⟩
      · simp at hs
    · split at hs <;>
      · simp only [Option.some.injEq, Prod.mk.injEq] at hs
        obtain ⟨-, rfl⟩ := hs
        exact ⟨⟨rfl, trivial, he⟩, by simp only [medida]; omega⟩
  | .brk .F rows, ⟨he, hm⟩ =>
    simp only [cstep] at hs
    split at hs
    · simp only [Option.some.injEq, Prod.mk.injEq] at hs
      obtain ⟨-, rfl⟩ := hs
      exact ⟨⟨rfl, trivial, he⟩, by simp only [medida]; omega⟩
    · split at hs <;>
      · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
        obtain ⟨r2, hr2, -, rfl⟩ := hs
        obtain ⟨h1, h2⟩ := pabsorb_medida _ _ _ _ hr2 he
        exact ⟨⟨rfl, trivial, h1⟩, by simp only [medida, h2]; omega⟩
  | .brk .C rows, ⟨he, hm⟩ =>
    simp only [cstep] at hs
    split at hs
    · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
      obtain ⟨r2, hr2, -, rfl⟩ := hs
      obtain ⟨h1, h2⟩ := pabsorb_medida _ _ _ _ hr2 he
      exact ⟨⟨rfl, trivial, h1⟩, by simp only [medida, h2]; omega⟩
    · split at hs <;>
      · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
        obtain ⟨r2, hr2, -, rfl⟩ := hs
        obtain ⟨h1, h2⟩ := pabsorb_medida _ _ _ _ hr2 he
        exact ⟨⟨rfl, trivial, h1⟩, by simp only [medida, h2]; omega⟩

theorem zeros_medida : ∀ k, Encaja 3 (List.replicate k t6f) ∧ medida (List.replicate k t6f) = 2 ^ k
  | 0 => ⟨rfl, rfl⟩
  | k + 1 => by
    obtain ⟨h1, h2⟩ := zeros_medida k
    refine ⟨⟨rfl, trivial, h1⟩, ?_⟩
    show 2 * medida (List.replicate k t6f) = _
    rw [h2, Nat.pow_succ]; omega

/-- La cascada nunca deja la medida por debajo del espacio de partida. -/
theorem casc_medida (k : Nat) : ∀ (rs : List TReg), OnlyQ0 rs → ∀ (m : Nat) (o : Res),
    casc rs k = some (m, o) → InvM o (espacio rs k) := by
  intro rs
  induction rs with
  | nil =>
    intro _ m o h
    simp only [casc] at h
    split at h
    · simp only [Option.some.injEq, Prod.mk.injEq] at h
      obtain ⟨-, rfl⟩ := h
      obtain ⟨h1, h2⟩ := zeros_medida k
      exact ⟨h1, by rw [h2]; exact Nat.le_refl _⟩
    · simp at h
  | cons x rs ih =>
    intro hq m o h
    obtain ⟨hx, hq'⟩ := hq
    simp only [casc] at h
    split at h
    · simp at h
    · rename_i m0 o0 hc
      split at h
      · simp at h
      · rename_i m' o' hs
        split at h
        · simp only [Option.some.injEq, Prod.mk.injEq] at h
          obtain ⟨-, rfl⟩ := h
          have hi := ih hq' m0 o0 hc
          rcases hx with rfl | ⟨b, rfl⟩
          · exact med_t1 m0 _ o0 _ _ hs hi
          · exact med_t0 b m0 _ o0 _ _ hs hi
        · simp at h

/-- Celdas pendientes de la relectura segun el protocolo de la cabeza. -/
def pdDe : Nat → Pd
  | 3 => .onezero
  | 2 => .one
  | _ => .e

/-- Ya no queda la union `110` sin tocar (la primera llamada la vuelve un digito). -/
def SinUnion : List PR → Prop
  | [] => True
  | .j :: _ => False
  | _ :: rows => SinUnion rows

/-- **La relectura siempre funciona y conserva la medida exactamente.** -/
theorem rr_medida : ∀ (rows : List PR) (t : Nat), Encaja t rows → SinUnion rows →
    ∃ W, rr rows = some (W, pdDe t) ∧ OnlyQ0 W ∧ espacio W 0 = medida rows := by
  intro rows
  induction rows with
  | nil => intro t he _; cases he; exact ⟨[], rfl, trivial, rfl⟩
  | cons r rows ih =>
    intro t he hj
    obtain ⟨rfl, hs, he'⟩ := he
    rcases r with x | _
    · have hj' : SinUnion rows := hj
      obtain ⟨W, h1, h2, h3⟩ := ih _ he' hj'
      have lee : ∀ w : TReg, (w = .t1 ∨ ∃ b, w = .t0 b) → rrStep (pdDe x.nx) (.r x) = some (some w, pdDe x.ty) →
          espacio (w :: W) 0 = medida (.r x :: rows) →
          ∃ W', rr (.r x :: rows) = some (W', pdDe x.ty) ∧ OnlyQ0 W' ∧ espacio W' 0 = medida (.r x :: rows) := by
        intro w hw hr hm
        have h1' : rr rows = some (W, pdDe x.nx) := h1
        exact ⟨w :: W, by simp only [rr, h1', hr, optCons], ⟨hw, h2⟩, hm⟩
      cases x with
      | t0 b => exact lee (.t0 b) (Or.inr ⟨_, rfl⟩) rfl (by simp only [espacio, medida, h3])
      | t4 b => exact lee (.t0 b) (Or.inr ⟨_, rfl⟩) rfl (by simp only [espacio, medida, h3])
      | t6 b => exact lee (.t0 b) (Or.inr ⟨_, rfl⟩) rfl (by simp only [espacio, medida, h3])
      | t16 b => exact lee (.t0 b) (Or.inr ⟨_, rfl⟩) rfl (by simp only [espacio, medida, h3])
      | t1 => exact lee .t1 (Or.inl rfl) rfl (by simp only [espacio, medida, h3])
      | t7 => exact lee .t1 (Or.inl rfl) rfl (by simp only [espacio, medida, h3])
      | t18 => exact lee .t1 (Or.inl rfl) rfl (by simp only [espacio, medida, h3])
      | _ => exact False.elim hs
    · exact absurd hj (by simp [SinUnion])

/-- **El espacio no baja.** Una cadena de desborde se desborda (`casc`), se llena con `n` llamadas y se relee: la
cadena nueva `W` existe y su espacio es al menos el de la anterior. (En `W` la corrida superior va incluida, por eso
`k = 0`.) -/
theorem espacio_no_baja (rs : List TReg) (k m n : Nat) (o : Res) (rows full : List PR) (hq : OnlyQ0 rs)
    (hc : casc rs k = some (m, o)) (ho : o = .abs rows ∨ ∃ a, o = .brk a rows)
    (hf : pabsorb rows n = some full) (hj : SinUnion full) :
    ∃ W p, rr full = some (W, p) ∧ OnlyQ0 W ∧ espacio rs k ≤ espacio W 0 := by
  have hi := casc_medida k rs hq m o hc
  have key : ∀ t, Encaja t rows → espacio rs k ≤ medida rows →
      ∃ W p, rr full = some (W, p) ∧ OnlyQ0 W ∧ espacio rs k ≤ espacio W 0 := by
    intro t he hm
    obtain ⟨h1, h2⟩ := pabsorb_medida _ _ _ _ hf he
    obtain ⟨W, h3, h4, h5⟩ := rr_medida full t h1 hj
    exact ⟨W, _, h3, h4, by rw [h5, h2]; exact hm⟩
  rcases ho with rfl | ⟨a, rfl⟩
  · exact key 0 hi.1 hi.2
  · cases a with
    | D => exact key 3 hi.1 hi.2
    | F => exact key 2 hi.1 (by have := hi.2; omega)
    | C => exact key 2 hi.1 (by have := hi.2; omega)
    | _ => exact absurd hi (by simp [InvM])

/-- Separar la corrida superior no cambia el espacio. -/
theorem espacio_junta (k : Nat) : ∀ rs : List TReg, espacio (rs ++ List.replicate k (.t0 true)) 0 = espacio rs k := by
  have h0 : espacio (List.replicate k (.t0 true)) 0 = 2 ^ k := by
    induction k with
    | zero => rfl
    | succ k ih =>
      show 2 * espacio (List.replicate k (.t0 true)) 0 = _
      rw [ih, Nat.pow_succ]; omega
  intro rs
  induction rs with
  | nil => exact h0
  | cons x rs ih =>
    cases x <;> simp only [List.cons_append, espacio, ih]

/-- **Desborde absorbido, llenado y desborde siguiente, en la cinta.** Desde una cadena con espacio positivo cuyo
desborde se absorbe, tras llenarse la cinta vuelve a ser una cadena de desborde con al menos el mismo espacio, y
por tanto su desborde tambien cabe (`ovf_espacio`). -/
theorem ciclo_espacio (Z : Tape) (k m n : Nat) (rs : List TReg) (rows full : List PR) (hq : OnlyQ0 rs)
    (hR : 0 < espacio rs k) (hc : casc rs k = some (m, .abs rows)) (hf : pabsorb rows n = some full)
    (hj : SinUnion full) :
    ∃ W, Pn Q0 (m + 1 + n) (tencs rs (dones k (wo (wz (wz Z))))) (tencs W (wo (wz Z))) ∧ OnlyQ0 W ∧
      espacio rs k ≤ espacio W 0 ∧ ∃ m' o', casc W 0 = some (m', o') := by
  have hi := casc_medida k rs hq m _ hc
  obtain ⟨e1, e2⟩ := pabsorb_medida _ _ _ _ hf hi.1
  obtain ⟨W, h3, h4, h5⟩ := rr_medida full 0 e1 hj
  have hle : espacio rs k ≤ espacio W 0 := by rw [h5, e2]; exact hi.2
  obtain ⟨L1, h1, h2⟩ := ovf (wz Z) k rs m _ hc
  have hok := casc_ok rs k m _ hc
  simp only [okOut, Bool.and_eq_true] at hok
  have h6 := refill rows full n (pwfb_spec _ hok.1) (headIs_spec _ _ hok.2) hf _ _ h3 Z
  obtain ⟨m', o', hc', _⟩ := casc_espacio 0 W h4 (by omega)
  exact ⟨W, pn_cat _ _ _ _ _ (pn_cat _ 1 _ _ _ h1 ⟨_, h2, rfl⟩) h6, h4, hle, m', o', hc'⟩

/-! ## Al llenarse, la cadena siempre toca la union

La union `110` solo aparece cuando un bloque absorbe un corte en F, y entonces lo que tiene detras admite al menos
`6 R - 1` llamadas. Si una cadena la conserva intacta, todavia admite `espacio` llamadas mas; luego no esta llena. -/

theorem pabsorb_add : ∀ (rows : List PR) (a b : Nat) (r2 : List PR), pabsorb rows a = some r2 →
    pabsorb r2 b = pabsorb rows (a + b) := by
  intro rows
  induction rows with
  | nil =>
    intro a b r2 h
    simp only [pabsorb] at h
    by_cases ha : a = 0
    · subst ha; simp at h; subst h; rw [Nat.zero_add]
    · simp [ha] at h
  | cons r rows ih =>
    intro a b r2 h
    simp only [pabsorb, Option.map_eq_some_iff] at h
    obtain ⟨rs2, h1, rfl⟩ := h
    simp only [pabsorb]
    rw [ih _ _ _ h1, ← (pr_add r a b).1, (pr_add r a b).2]

theorem sinUnion_r (x : TReg) (rows : List PR) : SinUnion (.r x :: rows) ↔ SinUnion rows := by
  cases x <;> exact Iff.rfl

theorem sinUnion_abs : ∀ (rows : List PR) (n : Nat) (r2 : List PR), pabsorb rows n = some r2 →
    SinUnion rows → SinUnion r2 := by
  intro rows
  induction rows with
  | nil =>
    intro n r2 h _
    simp only [pabsorb] at h
    by_cases hn : n = 0
    · subst hn; simp at h; subst h; trivial
    · simp [hn] at h
  | cons r rows ih =>
    intro n r2 h hj
    simp only [pabsorb, Option.map_eq_some_iff] at h
    obtain ⟨rs2, h1, rfl⟩ := h
    rcases r with x | _
    · rw [sinUnion_r] at hj
      exact (sinUnion_r _ _).2 (ih _ _ h1 hj)
    · exact absurd hj (by simp [SinUnion])

/-- Cualquier llenado de `rows` toca la union o deja lugar para `R` llamadas mas. -/
def Toca (rows : List PR) (R : Nat) : Prop :=
  ∀ n full, pabsorb rows n = some full → SinUnion full ∨ capOK full R

def InvU : Res → Nat → Prop
  | .brk _ rows, _ => SinUnion rows
  | .abs rows, R => Toca rows R

theorem toca_sin (rows : List PR) (R : Nat) (h : SinUnion rows) : Toca rows R :=
  fun n full hf => Or.inl (sinUnion_abs rows n full hf h)

theorem toca_abs (rows r2 : List PR) (a R : Nat) (h : pabsorb rows a = some r2) (ht : Toca rows R) : Toca r2 R := by
  intro n full hf
  exact ht (a + n) full (by rw [← pabsorb_add rows a n r2 h]; exact hf)

theorem toca_r (x : TReg) (rows : List PR) (R R' : Nat) (ht : Toca rows R)
    (hc : ∀ n, (x.upd n).carry R' ≤ R) : Toca (.r x :: rows) R' := by
  intro n full hf
  simp only [pabsorb, Option.map_eq_some_iff] at hf
  obtain ⟨rs2, h1, rfl⟩ := hf
  rcases ht _ _ h1 with h | h
  · exact Or.inl ((sinUnion_r _ _).2 h)
  · right
    show capOK (.r (x.upd n) :: rs2) R'
    rw [cap_cons]; exact cap_mono _ _ _ (hc n) h

theorem uni_t0 (b : Bool) (m0 m : Nat) (o0 o : Res) (R : Nat) (hs : cstep (.t0 b) m0 o0 = some (m, o))
    (hi : InvU o0 R) : InvU o (2 * R) := by
  match o0, hi with
  | .abs rows, hi =>
    simp only [cstep, Option.some.injEq, Prod.mk.injEq] at hs
    obtain ⟨-, rfl⟩ := hs
    refine toca_r _ rows R _ hi fun n => ?_
    simp only [TReg.upd, TReg.carry, bool_mod]; omega
  | .brk .D rows, hi =>
    simp only [cstep, Option.some.injEq, Prod.mk.injEq] at hs
    obtain ⟨-, rfl⟩ := hs
    exact hi
  | .brk .F rows, hi =>
    simp only [cstep, Option.map_eq_some_iff, Prod.mk.injEq] at hs
    obtain ⟨r2, hr2, -, rfl⟩ := hs
    exact (sinUnion_abs _ _ _ hr2 hi : SinUnion r2)
  | .brk .C rows, hi =>
    simp only [cstep, Option.map_eq_some_iff, Prod.mk.injEq] at hs
    obtain ⟨r2, hr2, -, rfl⟩ := hs
    exact (sinUnion_abs _ _ _ hr2 hi : SinUnion r2)
  | .brk .A rows, _ => simp [cstep] at hs
  | .brk .B rows, _ => simp [cstep] at hs
  | .brk .E rows, _ => simp [cstep] at hs

theorem uni_t1 (m0 m : Nat) (o0 o : Res) (R : Nat) (hR : 0 < R / 3) (hs : cstep .t1 m0 o0 = some (m, o))
    (hi : InvU o0 R) (he : InvE o0 R) : InvU o (R / 3) := by
  match o0, hi, he with
  | .abs rows, hi, _ =>
    simp only [cstep, Option.map_eq_some_iff, Prod.mk.injEq] at hs
    obtain ⟨r2, hr2, -, rfl⟩ := hs
    refine toca_r _ r2 R _ (toca_abs _ _ _ _ hr2 hi) fun n => ?_
    simp only [TReg.upd, TReg.carry]; omega
  | .brk .D rows, hi, _ =>
    simp only [cstep] at hs
    split at hs
    · split at hs
      · simp only [Option.some.injEq, Prod.mk.injEq] at hs
        obtain ⟨-, rfl⟩ := hs
        exact hi
      · simp only [Option.some.injEq, Prod.mk.injEq] at hs
        obtain ⟨-, rfl⟩ := hs
        exact hi
      · simp at hs
    · split at hs <;>
      · simp only [Option.some.injEq, Prod.mk.injEq] at hs
        obtain ⟨-, rfl⟩ := hs
        exact hi
  | .brk .F rows, hi, ⟨_, hc⟩ =>
    simp only [cstep] at hs
    split at hs
    · simp only [Option.some.injEq, Prod.mk.injEq] at hs
      obtain ⟨-, rfl⟩ := hs
      intro n full hf
      simp only [pabsorb, Option.map_eq_some_iff] at hf
      obtain ⟨rs2, h1, rfl⟩ := hf
      cases n with
      | succ n => exact Or.inl ((sinUnion_r _ _).2 (sinUnion_abs _ _ _ h1 hi))
      | zero =>
        right
        show capOK (.j :: rs2) _
        rw [cap_cons]
        have h2 := cap_after rows 0 (6 * R - 1) rs2 h1 (by rw [Nat.zero_add]; exact hc)
        refine cap_mono _ _ _ ?_ h2
        obtain ⟨q, hq⟩ : ∃ q, R / 3 = q + 1 := ⟨R / 3 - 1, by omega⟩
        rw [hq]; simp only [PR.carry, Bool.toNat_false]; omega
    · split at hs
      · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
        obtain ⟨r2, hr2, -, rfl⟩ := hs
        exact toca_sin _ _ (sinUnion_abs _ _ _ hr2 hi : SinUnion r2)
      · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
        obtain ⟨r2, hr2, -, rfl⟩ := hs
        exact (sinUnion_abs _ _ _ hr2 hi : SinUnion r2)
  | .brk .C rows, hi, _ =>
    simp only [cstep] at hs
    split at hs
    · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
      obtain ⟨r2, hr2, -, rfl⟩ := hs
      exact toca_sin _ _ (sinUnion_abs _ _ _ hr2 hi : SinUnion r2)
    · split at hs
      · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
        obtain ⟨r2, hr2, -, rfl⟩ := hs
        exact toca_sin _ _ (sinUnion_abs _ _ _ hr2 hi : SinUnion r2)
      · simp only [Option.map_eq_some_iff, Prod.mk.injEq] at hs
        obtain ⟨r2, hr2, -, rfl⟩ := hs
        exact (sinUnion_abs _ _ _ hr2 hi : SinUnion r2)
  | .brk .A rows, _, _ => simp [cstep] at hs
  | .brk .B rows, _, _ => simp [cstep] at hs
  | .brk .E rows, _, _ => simp [cstep] at hs

theorem zeros_sinUnion : ∀ k, SinUnion (List.replicate k t6f)
  | 0 => trivial
  | k + 1 => zeros_sinUnion k

theorem casc_union (k : Nat) : ∀ (rs : List TReg), OnlyQ0 rs → 0 < espacio rs k → ∀ (m : Nat) (o : Res),
    casc rs k = some (m, o) → InvU o (espacio rs k) := by
  intro rs
  induction rs with
  | nil =>
    intro _ _ m o h
    simp only [casc] at h
    split at h
    · simp only [Option.some.injEq, Prod.mk.injEq] at h
      obtain ⟨-, rfl⟩ := h
      exact zeros_sinUnion k
    · simp at h
  | cons x rs ih =>
    intro hq hR m o h
    obtain ⟨hx, hq'⟩ := hq
    have hR0 : 0 < espacio rs k := by
      rcases hx with rfl | ⟨b, rfl⟩
      · have : 0 < espacio rs k / 3 := hR
        omega
      · have : 0 < 2 * espacio rs k := hR
        omega
    simp only [casc] at h
    split at h
    · simp at h
    · rename_i m0 o0 hc
      split at h
      · simp at h
      · rename_i m' o' hs
        split at h
        · simp only [Option.some.injEq, Prod.mk.injEq] at h
          obtain ⟨-, rfl⟩ := h
          have hi := ih hq' hR0 m0 o0 hc
          rcases hx with rfl | ⟨b, rfl⟩
          · obtain ⟨m1, o1, hc1, he⟩ := casc_espacio k rs hq' hR0
            rw [hc] at hc1
            simp only [Option.some.injEq, Prod.mk.injEq] at hc1
            obtain ⟨rfl, rfl⟩ := hc1
            exact uni_t1 m0 _ o0 _ _ hR hs hi he
          · exact uni_t0 b m0 _ o0 _ _ hs hi
        · simp at h

/-- Una cadena llena (no admite otra llamada) ya toco la union. -/
theorem llena_sinUnion (rs : List TReg) (k m n : Nat) (o : Res) (rows full : List PR) (hq : OnlyQ0 rs)
    (hR : 0 < espacio rs k) (hc : casc rs k = some (m, o)) (ho : o = .abs rows ∨ ∃ a, o = .brk a rows)
    (hf : pabsorb rows n = some full) (hll : ¬ capOK full 1) : SinUnion full := by
  have hi := casc_union k rs hq hR m o hc
  rcases ho with rfl | ⟨a, rfl⟩
  · rcases hi n full hf with h | h
    · exact h
    · exact absurd (cap_mono _ _ _ hR h) hll
  · exact sinUnion_abs _ _ _ hf hi

/-- **El espacio no baja de un desborde al siguiente**, sin la hipotesis tecnica: solo se pide que la cadena se haya
llenado, que es justo lo que provoca el desborde siguiente. -/
theorem espacio_monotono (rs : List TReg) (k m n : Nat) (o : Res) (rows full : List PR) (hq : OnlyQ0 rs)
    (hR : 0 < espacio rs k) (hc : casc rs k = some (m, o)) (ho : o = .abs rows ∨ ∃ a, o = .brk a rows)
    (hf : pabsorb rows n = some full) (hll : ¬ capOK full 1) :
    ∃ W p, rr full = some (W, p) ∧ OnlyQ0 W ∧ espacio rs k ≤ espacio W 0 :=
  espacio_no_baja rs k m n o rows full hq hc ho hf (llena_sinUnion rs k m n o rows full hq hR hc ho hf hll)

/-- `ciclo_espacio` sin la hipotesis tecnica. -/
theorem ciclo_lleno (Z : Tape) (k m n : Nat) (rs : List TReg) (rows full : List PR) (hq : OnlyQ0 rs)
    (hR : 0 < espacio rs k) (hc : casc rs k = some (m, .abs rows)) (hf : pabsorb rows n = some full)
    (hll : ¬ capOK full 1) :
    ∃ W, Pn Q0 (m + 1 + n) (tencs rs (dones k (wo (wz (wz Z))))) (tencs W (wo (wz Z))) ∧ OnlyQ0 W ∧
      espacio rs k ≤ espacio W 0 ∧ ∃ m' o', casc W 0 = some (m', o') :=
  ciclo_espacio Z k m n rs rows full hq hR hc hf (llena_sinUnion rs k m n _ rows full hq hR hc (Or.inl rfl) hf hll)

#print axioms casc_espacio
#print axioms ovf_espacio
#print axioms espacio_denso
#print axioms ovf_dos
#print axioms espacio_no_baja
#print axioms espacio_junta
#print axioms ciclo_espacio
#print axioms espacio_monotono
#print axioms ciclo_lleno

end H122751
