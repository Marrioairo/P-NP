import AC
/-!
Lee de la entrada, una solucion por linea:  r;s;movimientos
  r, s: enteros separados por espacios
  movimientos separados por comas: "mul i j s", "inv i", "conj i g"
La lectura del texto NO esta verificada; `AC.verify` si.
-/
open AC

def parseWord (s : String) : Option Word :=
  (s.splitOn " " |>.filter (· ≠ "")).mapM (·.toInt?)

def parseMove (s : String) : Option Move :=
  match s.splitOn " " with
  | ["mul", "0", "1", "1"] => some (.mul true false)
  | ["mul", "0", "1", "-1"] => some (.mul true true)
  | ["mul", "1", "0", "1"] => some (.mul false false)
  | ["mul", "1", "0", "-1"] => some (.mul false true)
  | ["inv", "0"] => some (.inv true)
  | ["inv", "1"] => some (.inv false)
  | ["conj", "0", g] => g.toInt?.map (.conj true)
  | ["conj", "1", g] => g.toInt?.map (.conj false)
  | _ => none

def check (line : String) : Bool :=
  match line.splitOn ";" with
  | [r, s, ms] =>
    match parseWord r, parseWord s,
        (ms.splitOn "," |>.filter (· ≠ "")).mapM parseMove with
    | some r, some s, some ms => verify (r, s) ms
    | _, _, _ => false
  | _ => false

def main : IO UInt32 := do
  let lines := (← (← IO.getStdin).readToEnd).splitOn "\n" |>.filter (· ≠ "")
  let ok := (lines.filter check).length
  IO.println s!"validas={ok} invalidas={lines.length - ok}"
  return if ok == lines.length then 0 else 1
