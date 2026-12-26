import Init

namespace ShortCircuit

/- Each operand supplies flags or traps. The count includes every
   attempted operand, so it identifies the evaluated prefix even on
   failure. Stop is false for AND and true for OR. -/
def direct {α : Type} (test : α → Bool) (stop : Bool) :
    List (Option α) → Nat × Option Bool
  | [] => (0, some (!stop))
  | none :: _ => (1, none)
  | some flags :: rest =>
    if test flags == stop then (1, some stop)
    else let tail := direct test stop rest
         (tail.1 + 1, tail.2)

/- Jump to the shared conversion with live flags. No skipped operand
   can affect the final flags or contribute an effect. -/
def shared {α : Type} (test : α → Bool) (stop : Bool) :
    List (Option α) → Nat × Option α
  | [] => (0, none)
  | none :: _ => (1, none)
  | some flags :: rest =>
    if test flags == stop || rest.isEmpty then (1, some flags)
    else let tail := shared test stop rest
         (tail.1 + 1, tail.2)

theorem evaluatedPrefix {α : Type} (test : α → Bool) (stop : Bool)
    (head : Option α) (rest : List (Option α)) :
    let r := shared test stop (head :: rest)
    (r.1, r.2.map test) = direct test stop (head :: rest) := by
  induction rest generalizing head with
  | nil =>
    cases head with
    | none => rfl
    | some f => cases stop <;> cases h : test f <;> simp [shared, direct, h]
  | cons x xs ih =>
    cases head with
    | none => rfl
    | some f =>
      have step := ih x
      by_cases h : test f = stop
      · simp [direct, shared, h]
      · simp [direct, shared, h, ← step]

/- A mixed chain targets a constant instead of the last comparison. -/
theorem literal (left stop : Bool) (rhs : Option Bool) :
    (if left == stop then some stop else rhs) =
    (if stop then (if left then some true else rhs)
     else (if left then rhs else some false)) := by
  cases left <;> cases stop <;> rfl

/- The image bound ensures every forward link fits a signed rel32. -/
theorem target (field dest : Int) (forward : field + 4 ≤ dest)
    (bounded : dest - field ≤ 2^24) :
    field + 4 + (BitVec.ofInt 32 (dest - field - 4)).toInt = dest := by
  rw [BitVec.toInt_ofInt_eq_self (by decide) (by omega) (by omega)]
  omega

end ShortCircuit
