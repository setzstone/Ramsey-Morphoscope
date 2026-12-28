module
import R574.Shard32

public import R574.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R574
theorem shard_35 : ([303, 311, 312, 331] : List Nat).all (checkX tau false 3) = true := by decide +kernel
end R574

end
