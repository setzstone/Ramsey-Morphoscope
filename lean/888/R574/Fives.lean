module

public import R574.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R574
theorem fives_bool : REPS.all (checkX tau true 1) = true := by decide +kernel

/-- Control: with one class recolored (`tauBad`), the same check finds five points that break the rule. -/
theorem control_fives : REPS.all (checkX tauBad true 1) = false := by decide +kernel
end R574

end
