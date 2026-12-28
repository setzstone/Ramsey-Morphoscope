module
import R574.Shard14

public import R574.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R574
theorem shard_17 : ([79, 80, 81, 82] : List Nat).all (checkX tau false 3) = true := by decide +kernel
end R574

end
