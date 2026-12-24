/-!
# BB(6) 151878: la regla de avance rapido es la maquina, para todo x, y

Maquina: 1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE.

`B x y` es la cinta 0^inf 1^(2x) F> 1^y 0^inf. Se demuestra:

* `regla_correcta`: si `regla x y = some (x', y')`, la maquina va de `B x y` a
  `B x' y'` en al menos un paso;
* `regla_alto`: si `regla x y = none`, la maquina se detiene desde `B x y`;
* `se_detiene_iff`: desde la cinta vacia, la maquina se detiene si y solo si la
  regla, iterada desde (1, 0), llega a `none`.

Idea: `B x y` es `G 0 (2x) y`, con `G p q r` = 1^p 0 1^q F> 1^r. Una vuelta lleva
`G p (q+2) (r+2)` a `G (p+4) q r`; lo demas son los finales de esa cuenta.

La regla viene del otro equipo (busy-beaver-explorer, `Tent.lean`); la
demostracion es propia. No dice si la maquina se detiene.
-/

namespace M151878

/-! ## La maquina -/

inductive Estado | A | B | C | D | E | F

/-- Media cinta infinita; la posicion 0 es la mas cercana a la cabeza. -/
abbrev Media := Nat → Bool

def vacia : Media := fun _ => false

def pon (b : Bool) (s : Media) : Media
  | 0 => b
  | n + 1 => s n

def quita (s : Media) : Media := fun n => s (n + 1)

/-- La cabeza lee `der 0`. -/
structure Conf where
  est : Estado
  izq : Media
  der : Media

inductive Dir | L | R

open Estado Dir

/-- 1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE; `none` es el alto. -/
def tabla : Estado → Bool → Option (Bool × Dir × Estado)
  | A, false => some (true, R, B)
  | A, true => some (true, R, F)
  | B, false => some (false, L, C)
  | B, true => some (false, R, F)
  | C, false => some (true, R, D)
  | C, true => some (true, L, C)
  | D, false => none
  | D, true => some (false, L, E)
  | E, false => some (false, R, C)
  | E, true => some (true, L, F)
  | F, false => some (true, R, A)
  | F, true => some (false, L, E)

/-- La tabla escrita en la notacion estandar, para comprobar que es la maquina. -/
def texto : String :=
  let letra : Estado → String
    | A => "A" | B => "B" | C => "C" | D => "D" | E => "E" | F => "F"
  let accion : Option (Bool × Dir × Estado) → String
    | none => "---"
    | some (w, d, e) =>
      (if w then "1" else "0") ++ (match d with | L => "L" | R => "R") ++ letra e
  "_".intercalate ([A, B, C, D, E, F].map fun e => accion (tabla e false) ++ accion (tabla e true))

#guard texto = "1RB1RF_0LC0RF_1RD1LC_---0LE_0RC1LF_1RA0LE"

def paso (c : Conf) : Option Conf :=
  match tabla c.est (c.der 0) with
  | none => none
  | some (w, R, e) => some ⟨e, pon w c.izq, quita c.der⟩
  | some (w, L, e) => some ⟨e, quita c.izq, pon (c.izq 0) (pon w (quita c.der))⟩

/-- `n` pasos; `none` si se detiene antes de completarlos. -/
def pasos : Nat → Conf → Option Conf
  | 0, c => some c
  | n + 1, c => (paso c).bind (pasos n)

def SeDetiene (c : Conf) : Prop := ∃ n, pasos n c = none

theorem pasos_suma (m n : Nat) (c : Conf) :
    pasos (m + n) c = (pasos m c).bind (pasos n) := by
  induction m generalizing c with
  | zero => simp [pasos]
  | succ m ih =>
    rw [Nat.add_right_comm]
    simp only [pasos]
    cases paso c with
    | none => rfl
    | some d => exact ih d

/-- Llega en cero o mas pasos. -/
def Llega (a b : Conf) : Prop := ∃ n, pasos n a = some b
/-- Llega en uno o mas pasos. -/
def Mas (a b : Conf) : Prop := ∃ n, pasos (n + 1) a = some b

theorem Llega.trans {a b c : Conf} : Llega a b → Llega b c → Llega a c
  | ⟨m, hm⟩, ⟨n, hn⟩ => ⟨m + n, by rw [pasos_suma, hm]; exact hn⟩

theorem Llega.mas {a b c : Conf} : Llega a b → Mas b c → Mas a c
  | ⟨m, hm⟩, ⟨n, hn⟩ => ⟨m + n, by rw [Nat.add_assoc, pasos_suma, hm]; exact hn⟩

theorem Mas.llega {a b : Conf} : Mas a b → Llega a b
  | ⟨n, h⟩ => ⟨n + 1, h⟩

theorem Llega.detiene {a b : Conf} : Llega a b → SeDetiene b → SeDetiene a
  | ⟨m, hm⟩, ⟨n, hn⟩ => ⟨m + n, by rw [pasos_suma, hm]; exact hn⟩

/-! ## Cintas -/

/-- 1^n delante de `s`. -/
def u : Nat → Media → Media
  | 0, s => s
  | n + 1, s => pon true (u n s)

/-- (0 1)^n delante de `s`. -/
def z : Nat → Media → Media
  | 0, s => s
  | n + 1, s => pon false (pon true (z n s))

theorem vacia_eq : pon false vacia = vacia := by
  funext n; cases n <;> rfl

theorem u_uno (n : Nat) (s : Media) : u n (pon true s) = pon true (u n s) := by
  induction n with
  | zero => rfl
  | succ n ih => simp only [u, ih]

theorem z_fin (n : Nat) (s : Media) : z n (pon false (pon true s)) = z (n + 1) s := by
  induction n with
  | zero => rfl
  | succ n ih => rw [z, ih]; rfl

/-! ## Barridos -/

/-- F va a la izquierda sobre 1^(2k) hasta la celda siguiente `b`. -/
theorem barre_FE (k : Nat) (b : Bool) (P s : Media) :
    Llega ⟨F, u (2 * k) (pon b P), pon true s⟩ ⟨E, P, pon b (z k (pon false s))⟩ := by
  induction k generalizing s with
  | zero => exact ⟨1, rfl⟩
  | succ k ih =>
    have h : Llega ⟨F, u (2 * (k + 1)) (pon b P), pon true s⟩
        ⟨F, u (2 * k) (pon b P), pon true (pon true (pon false s))⟩ := ⟨2, rfl⟩
    have := h.trans (ih _)
    rwa [z_fin] at this

/-- E va a la izquierda sobre 1^(2m) hasta el vacio. -/
theorem barre_EF (m : Nat) (t : Media) :
    Llega ⟨E, u (2 * m) vacia, pon true t⟩ ⟨F, vacia, z (m + 1) t⟩ := by
  induction m generalizing t with
  | zero => exact ⟨1, rfl⟩
  | succ m ih =>
    have h : Llega ⟨E, u (2 * (m + 1)) vacia, pon true t⟩
        ⟨E, u (2 * m) vacia, pon true (pon false (pon true t))⟩ := ⟨2, rfl⟩
    have := h.trans (ih _)
    rwa [z_fin] at this

/-- C va a la izquierda sobre 1^n. -/
theorem barre_C (n : Nat) (b : Bool) (P s : Media) :
    Llega ⟨C, u n (pon b P), pon true s⟩ ⟨C, P, pon b (u (n + 1) s)⟩ := by
  induction n generalizing s with
  | zero => exact ⟨1, rfl⟩
  | succ n ih =>
    have h : Llega ⟨C, u (n + 1) (pon b P), pon true s⟩
        ⟨C, u n (pon b P), pon true (pon true s)⟩ := ⟨1, rfl⟩
    have := h.trans (ih _)
    rwa [u_uno] at this

/-- F y A van a la derecha y vuelven 1 todos los ceros de (0 1)^k. -/
theorem rellena (k : Nat) (P t : Media) :
    Llega ⟨F, P, z k t⟩ ⟨F, u (2 * k) P, t⟩ := by
  induction k generalizing P with
  | zero => exact ⟨0, rfl⟩
  | succ k ih =>
    have h : Llega ⟨F, P, z (k + 1) t⟩ ⟨F, pon true (pon true P), z k t⟩ := ⟨2, rfl⟩
    have := h.trans (ih _)
    rwa [u_uno, u_uno] at this

/-! ## Las formas -/

/-- 1^p 0 1^q F> 1^r -/
def G (p q r : Nat) : Conf := ⟨F, u q (pon false (u p vacia)), u r vacia⟩
/-- 1^p 0 1^q B> 0 -/
def T (p q : Nat) : Conf := ⟨B, u q (pon false (u p vacia)), vacia⟩
/-- 1^(2x) F> 1^y -/
def cfgB (x y : Nat) : Conf := ⟨F, u (2 * x) vacia, u y vacia⟩

theorem cfgB_eq (x y : Nat) : cfgB x y = G 0 (2 * x) y := by
  simp only [cfgB, G, u, vacia_eq]

/-- Primera mitad de una vuelta: barrer a la izquierda y rebotar en el 0. -/
theorem rebote (p k : Nat) (s : Media) :
    Llega ⟨F, u (2 * (k + 1)) (pon false (u p vacia)), pon true s⟩
      ⟨A, u (p + 3) vacia, z k (pon false s)⟩ :=
  (barre_FE (k + 1) false (u p vacia) s).trans ⟨7, rfl⟩

/-- Una vuelta. -/
theorem vuelta (p k r : Nat) : Llega (G p (2 * (k + 1)) (r + 2)) (G (p + 4) (2 * k) r) := by
  refine (rebote p k (u (r + 1) vacia)).trans ?_
  cases k with
  | zero => exact ⟨2, rfl⟩
  | succ j =>
    have h : Llega ⟨A, u (p + 3) vacia, z (j + 1) (pon false (u (r + 1) vacia))⟩
        ⟨F, pon false (u (p + 4) vacia), z j (pon false (pon true (u r vacia)))⟩ := ⟨2, rfl⟩
    refine h.trans ?_
    rw [z_fin]
    exact rellena _ _ _

/-- `j` vueltas. -/
theorem vueltas (j p k r : Nat) :
    Llega (G p (2 * (k + j)) (r + 2 * j)) (G (p + 4 * j) (2 * k) r) := by
  induction j generalizing p with
  | zero => exact ⟨0, rfl⟩
  | succ j ih =>
    have h := (vuelta p (k + j) (r + 2 * j)).trans (ih (p + 4))
    rwa [show p + 4 + 4 * j = p + 4 * (j + 1) by omega] at h

/-- Se acaban los unos de la derecha, r = 0. -/
theorem fin_cero (p q : Nat) : Llega (G p q 0) (T p (q + 2)) := ⟨2, rfl⟩

/-- Se acaban los unos de la derecha, r = 1. -/
theorem fin_uno (p k : Nat) : Llega (G p (2 * (k + 2)) 1) (T (p + 4) (2 * k + 2)) := by
  refine (rebote p (k + 1) vacia).trans ?_
  have h : Llega ⟨A, u (p + 3) vacia, z (k + 1) (pon false vacia)⟩
      ⟨F, pon false (u (p + 4) vacia), z k (pon false vacia)⟩ := ⟨2, rfl⟩
  exact (h.trans (rellena _ _ _)).trans ⟨2, rfl⟩

/-- r = 1 y q = 2: no queda ningun 0 en medio. -/
theorem fin_uno_dos (p : Nat) : Llega (G p 2 1) (T 0 (p + 4)) := by
  refine (rebote p 0 vacia).trans ⟨1, ?_⟩
  simp only [T, u, vacia_eq]
  rfl

/-- Regreso desde el extremo derecho. -/
theorem regreso (m s : Nat) : Mas (T (2 * m) (s + 2)) (cfgB (m + 2) s) := by
  have h1 : Llega (T (2 * m) (s + 2))
      ⟨C, u (s + 1) (pon false (u (2 * m) vacia)), pon true (pon false vacia)⟩ := ⟨1, rfl⟩
  have h2 := h1.trans (barre_C (s + 1) false (u (2 * m) vacia) (pon false vacia))
  rw [vacia_eq] at h2
  have h3 : Llega ⟨C, u (2 * m) vacia, pon false (u (s + 1 + 1) vacia)⟩
      ⟨E, u (2 * m) vacia, pon true (pon false (u (s + 1) vacia))⟩ := ⟨2, rfl⟩
  have h4 := ((h2.trans h3).trans (barre_EF m _)).trans (rellena (m + 1) _ _)
  exact h4.mas ⟨1, rfl⟩

/-- q = 0, r = 1: el alto. -/
theorem medio_alto (p : Nat) : SeDetiene (G p 0 1) := ⟨4, rfl⟩

/-- q = 0, r = 2. -/
theorem medio_dos (p : Nat) : Mas (G p 0 2) ⟨F, u (p + 2) vacia, vacia⟩ := by
  have h : Mas (G p 0 2) ⟨F, u (p + 2) vacia, pon false vacia⟩ := ⟨6, rfl⟩
  rwa [vacia_eq] at h

/-- q = 0, r >= 3. -/
theorem medio_tres (p r : Nat) : Mas (G p 0 (r + 3)) ⟨F, u (p + 4) vacia, u r vacia⟩ :=
  ⟨8, rfl⟩

/-! ## La regla -/

/-- La misma de `test_regla.py` y `src/main.rs`, con d = 2x - y; `none` es el alto. -/
def regla (x y : Nat) : Option (Nat × Nat) :=
  if y = 2 * x + 1 then none                                     -- d = -1
  else if y = 2 * x + 2 then some (2 * x + 1, 0)                 -- d = -2
  else if 2 * x < y then some (2 * x + 2, y - 2 * x - 3)         -- d <= -3
  else if y % 2 = 0 then some (y + 2, 2 * x - y)                 -- d >= 0, y par
  else if y + 1 = 2 * x then some (2, 4 * x - 2)                 -- d = 1
  else some (y + 3, 2 * x - y - 3)                               -- d >= 3, y impar

/-- Tras x vueltas, cuando y >= 2x. -/
theorem hasta_medio (x r : Nat) : Llega (cfgB x (r + 2 * x)) (G (4 * x) 0 r) := by
  have h := vueltas x 0 0 r
  rw [Nat.zero_add, Nat.zero_add] at h
  rw [cfgB_eq]; exact h

/-- Tras j vueltas, cuando sobran unos a la izquierda. -/
theorem hasta_borde (j k r : Nat) :
    Llega (cfgB (k + j) (r + 2 * j)) (G (4 * j) (2 * k) r) := by
  have h := vueltas j 0 k r
  rw [Nat.zero_add] at h
  rw [cfgB_eq]; exact h

theorem regla_alto (x y : Nat) (h : regla x y = none) : SeDetiene (cfgB x y) := by
  have hy : y = 1 + 2 * x := by
    unfold regla at h
    repeat' split at h
    all_goals first | omega | simp at h
  subst hy
  exact (hasta_medio x 1).detiene (medio_alto _)

theorem regla_correcta (x y x' y' : Nat) (h : regla x y = some (x', y')) :
    Mas (cfgB x y) (cfgB x' y') := by
  unfold regla at h
  split at h
  · simp at h
  split at h
  · rename_i _ hy
    simp only [Option.some.injEq, Prod.mk.injEq] at h
    obtain ⟨rfl, rfl⟩ := h
    have h := (hasta_medio x 2).mas (medio_dos (4 * x))
    rw [show 2 + 2 * x = y by omega] at h
    rw [show 4 * x + 2 = 2 * (2 * x + 1) by omega] at h
    exact h
  split at h
  · simp only [Option.some.injEq, Prod.mk.injEq] at h
    obtain ⟨rfl, rfl⟩ := h
    have h := (hasta_medio x (y - 2 * x - 3 + 3)).mas (medio_tres (4 * x) (y - 2 * x - 3))
    rw [show y - 2 * x - 3 + 3 + 2 * x = y by omega] at h
    rw [show 4 * x + 4 = 2 * (2 * x + 2) by omega] at h
    exact h
  split at h
  · simp only [Option.some.injEq, Prod.mk.injEq] at h
    obtain ⟨rfl, rfl⟩ := h
    obtain ⟨j, rfl⟩ : ∃ j, y = 2 * j := ⟨y / 2, by omega⟩
    obtain ⟨k, rfl⟩ : ∃ k, x = k + j := ⟨x - j, by omega⟩
    have h := (hasta_borde j k 0).trans (fin_cero _ _)
    rw [show 4 * j = 2 * (2 * j) by omega] at h
    have h := h.mas (regreso _ _)
    rw [Nat.zero_add] at h
    rwa [show 2 * (k + j) - 2 * j = 2 * k by omega]
  split at h
  · simp only [Option.some.injEq, Prod.mk.injEq] at h
    obtain ⟨rfl, rfl⟩ := h
    obtain ⟨j, rfl⟩ : ∃ j, x = 1 + j := ⟨x - 1, by omega⟩
    have h := ((hasta_borde j 1 1).trans (fin_uno_dos _)).mas (regreso 0 (4 * j + 2))
    rw [show 1 + 2 * j = y by omega] at h
    rwa [show 4 * (1 + j) - 2 = 4 * j + 2 by omega]
  · simp only [Option.some.injEq, Prod.mk.injEq] at h
    obtain ⟨rfl, rfl⟩ := h
    obtain ⟨j, rfl⟩ : ∃ j, y = 1 + 2 * j := ⟨y / 2, by omega⟩
    obtain ⟨k, rfl⟩ : ∃ k, x = k + 2 + j := ⟨x - j - 2, by omega⟩
    have h := (hasta_borde j (k + 2) 1).trans (fin_uno _ _)
    rw [show 4 * j + 4 = 2 * (2 * j + 2) by omega] at h
    have h := h.mas (regreso _ _)
    rw [show 1 + 2 * j + 3 = 2 * j + 2 + 2 by omega]
    rwa [show 2 * (k + 2 + j) - (1 + 2 * j) - 3 = 2 * k by omega]

/-! ## Desde la cinta vacia -/

def inicio : Conf := ⟨A, vacia, vacia⟩

/-- `k` aplicaciones de la regla; `none` si alguna es el alto. -/
def iter : Nat → Nat × Nat → Option (Nat × Nat)
  | 0, p => some p
  | k + 1, p => (regla p.1 p.2).bind (iter k)

theorem pasos_none_mono {n m : Nat} {c : Conf} (h : pasos n c = none) (hm : n ≤ m) :
    pasos m c = none := by
  obtain ⟨d, rfl⟩ := Nat.exists_eq_add_of_le hm
  rw [pasos_suma, h]; rfl

theorem detiene_iff (p : Nat × Nat) :
    SeDetiene (cfgB p.1 p.2) ↔ ∃ k, iter k p = none := by
  constructor
  · rintro ⟨n, hn⟩
    induction n using Nat.strongRecOn generalizing p with
    | ind n ih =>
      cases hr : regla p.1 p.2 with
      | none => exact ⟨1, by simp [iter, hr]⟩
      | some q =>
        obtain ⟨m, hm⟩ := regla_correcta _ _ q.1 q.2 hr
        have hlt : m + 1 ≤ n := by
          rcases Nat.lt_or_ge n (m + 1) with hc | hc
          · rw [pasos_none_mono hn (Nat.le_of_lt hc)] at hm; simp at hm
          · exact hc
        have hq : pasos (n - (m + 1)) (cfgB q.1 q.2) = none := by
          rw [← Nat.add_sub_of_le hlt, pasos_suma, hm] at hn; exact hn
        obtain ⟨k, hk⟩ := ih (n - (m + 1)) (by omega) q hq
        exact ⟨k + 1, by simp [iter, hr, hk]⟩
  · rintro ⟨k, hk⟩
    induction k generalizing p with
    | zero => simp [iter] at hk
    | succ k ih =>
      cases hr : regla p.1 p.2 with
      | none => exact regla_alto _ _ hr
      | some q =>
        refine (regla_correcta _ _ q.1 q.2 hr).llega.detiene (ih q ?_)
        simpa [iter, hr] using hk

/-- Desde la cinta vacia se llega a `B 1 0`. -/
theorem inicio_B : Llega inicio (cfgB 1 0) := by
  have h : Llega inicio ⟨F, u 2 vacia, pon false (pon false vacia)⟩ := ⟨8, rfl⟩
  rwa [vacia_eq, vacia_eq] at h

/-- **La maquina se detiene desde la cinta vacia si y solo si la regla llega al alto.** -/
theorem se_detiene_iff : SeDetiene inicio ↔ ∃ k, iter k (1, 0) = none := by
  refine Iff.trans ⟨?_, inicio_B.detiene⟩ (detiene_iff (1, 0))
  rintro ⟨n, hn⟩
  obtain ⟨m, hm⟩ := inicio_B
  refine ⟨n, ?_⟩
  have h := pasos_none_mono hn (Nat.le_add_left n m)
  rw [pasos_suma, hm] at h; exact h

end M151878

#print axioms M151878.regla_correcta
#print axioms M151878.regla_alto
#print axioms M151878.se_detiene_iff
