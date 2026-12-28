module
import R664.Shard4

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_7 : ([88, 89, 90, 91, 92, 95, 96, 98, 99, 102] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
