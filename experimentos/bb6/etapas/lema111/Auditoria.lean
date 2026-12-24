import Ventana111M
import RelecturaM
-- enunciados tal como se afirman
example : H55410.text = "1RB0LD_0LC0RE_1LA0RD_0RB0LF_1RC1LA_0RB---" := rfl
example : ∀ c : H55410M.Config, H55410M.P c ↔ (c.st = .B ∧ c.r 0 = false ∧ c.r 1 = true ∧ c.r 2 = true ∧ c.l 0 = true) := fun _ => Iff.rfl
example (h : ∀ n c, H55410M.steps n H55410M.init = some c → ¬ H55410M.P c) : ¬ TM.Halts H55410.trans (TM.blankCfg .A) := H55410M.not_halts_of_no_P h
#print TM.Halts
#print TM.step
#print TM.blankCfg
#print axioms H55410M.not_halts_of_no_P
#print axioms H55410M.not_halts_of_end_changes
