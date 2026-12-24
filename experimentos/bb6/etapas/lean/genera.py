#!/usr/bin/env python3
"""Escribe AltoH*.lean: eventos estrictos que se detienen, para tres maquinas. Los archivos importan StageReduction.lean de
busy-beaver-explorer (de sus autores); aqui no se copia nada suyo. uso: python3 -I genera.py CARPETA"""
import sys,os
sys.path.insert(0,os.path.join(os.path.dirname(os.path.abspath(__file__)),'..'))
from verifica_altos import CASOS,evento
NS={'0LC0RE_0LC---':'H9169','0LC0RE_1LA---':'H60779','0LC0RA_0LE---':'H61234'}
b=lambda x:'true' if x else 'false'
L=lambda xs:'['+', '.join(map(b,xs))+']'
for suf,ns in NS.items():
    t=f'''import StageReduction

/-!
# 1RB0LE_1LC0RE_0RA0LD_1LA1LF_{suf}: eventos de la forma de etapa que se detienen

`Ev`, `lenc`, `enc`, `encT` y `StageChanges` son de `StageReduction.lean`, `Stage.lean` y `Layers.lean`
(fractal-geometry-explorer/busy-beaver-explorer). Cada cinta de aqui es un evento con tope a la izquierda (`.top`) y blanco
mas alla en los dos lados, y se detiene. Esto NO dice que la maquina se detenga desde la cinta en blanco: solo que
"todo evento vuelve a un evento" es falso si se pide para cualquier evento y no solo para los de la corrida real.
-/

namespace {ns}

open TM
'''
    k=0
    for m,us,z,its,l,n in CASOS:
        if not m.endswith(suf): continue
        k+=1; N=n; i,d=evento(us,z,its,l)
        ul='['+', '.join('.'+u for u in us+['top'])+']'
        t+=f'''
/-- Cinta {k}: `{''.join(map(str,reversed(i)))}[{d[0]}]{''.join(map(str,d[1:]))}`, cabeza en A sobre la celda entre corchetes. -/
def w{k} : FCfg St := ⟨{L(i)}, {L(d)}, .A⟩

theorem w{k}_layout : w{k}.toCfg =
    ⟨cons false (lenc blank {ul}), cons false (enc zd {L(z)} (encT blank [] ({L(l[0])}, {L(l[1])}))), .A⟩ := rfl

theorem w{k}_ev : Ev w{k}.toCfg := ⟨blank, blank, {ul}, {L(z)}, [], ({L(l[0])}, {L(l[1])}), w{k}_layout⟩

/-- Da exactamente {n} pasos y en el siguiente lee la transicion de alto. -/
theorem w{k}_steps : (steps {n} w{k}.toCfg).isSome = true ∧ steps {n+1} w{k}.toCfg = none := by
  constructor
  · show (TM.steps trans {n} w{k}.toCfg).isSome = true
    rw [FCfg.steps_eq, Option.isSome_map]; decide +kernel
  · show TM.steps trans {n+1} w{k}.toCfg = none
    rw [FCfg.steps_eq, Option.map_eq_none_iff]; decide +kernel
'''
    t+=f'''
/-- La version "para todo evento" del lema de los cambios de etapa es falsa en esta maquina. -/
theorem not_every_event_returns : ¬ ∀ c : Config, Ev c → ∃ s c', steps (s + 1) c = some c' ∧ Ev c' := by
  intro H
  have U : ∀ k, ∃ t c, k ≤ t ∧ steps t w{k}.toCfg = some c ∧ Ev c := by
    intro k
    induction k with
    | zero => exact ⟨0, _, Nat.le_refl _, rfl, w{k}_ev⟩
    | succ k ih =>
      obtain ⟨t, c, hk, ht, hc⟩ := ih
      obtain ⟨s, c', hs, hc'⟩ := H c hc
      exact ⟨t + (s + 1), c', by omega, steps_seq trans ht hs, hc'⟩
  obtain ⟨t, c, hk, ht, _⟩ := U {N+1}
  obtain ⟨d, hd⟩ := steps_le trans (a := {N+1}) (b := t - {N+1}) (by rw [Nat.add_sub_cancel' hk]; exact ht)
  have h0 := w{k}_steps.2
  rw [show steps {N+1} w{k}.toCfg = some d from hd] at h0
  cases h0

#print axioms w1_ev
#print axioms w1_steps
#print axioms w{k}_steps
#print axioms not_every_event_returns

end {ns}
'''
    open(os.path.join(sys.argv[1],f'Alto{ns}.lean'),'w').write(t)
