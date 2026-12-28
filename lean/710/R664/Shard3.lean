module
import R664.Shard0

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_3 : ([32, 33, 34, 35, 36, 37, 38, 39, 40, 41] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
