import Std

/- A grouped training row at one candidate insertion point. The original
   charge is computed with that position deleted. Earlier matches win. -/
structure Row where
  earlier : Bool
  feature : Nat
  deleted : Int
  replacement : Int

def choose (r : Row) (threshold : Nat) : Int :=
  if r.earlier then r.deleted
  else if r.feature ≤ threshold then r.replacement else r.deleted

def gain (r : Row) (threshold : Nat) : Int :=
  if !r.earlier && decide (r.feature ≤ threshold)
    then r.deleted - r.replacement else 0

theorem cachedPrice (rows : List Row) (threshold : Nat) :
    (rows.map Row.deleted).sum - (rows.map (fun r => gain r threshold)).sum =
    (rows.map (fun r => choose r threshold)).sum := by
  induction rows with
  | nil => simp
  | cons r rs ih =>
    have single : r.deleted - gain r threshold = choose r threshold := by
      cases he : r.earlier <;> by_cases h : r.feature ≤ threshold <;>
        simp [gain, choose, he, h] <;> omega
    simp only [List.map_cons, List.sum_cons]
    omega

/- The specialized policy drops the final test on the population
   count of a masked 16-bit word. All earlier decisions are unchanged. -/
theorem dropLast (a b c d : Nat) (bound : d ≤ 16) :
    (if a ≤ 4 then 27 else if a ≤ 6 then 54 else if b ≤ 9 then 57
     else if c ≤ 0 then 57 else if d ≤ 18 then 45 else 57) =
    (if a ≤ 4 then 27 else if a ≤ 6 then 54 else if b ≤ 9 then 57
     else if c ≤ 0 then 57 else 45) := by
  simp [show d ≤ 18 by omega]
