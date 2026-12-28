module
import R664.Shard8

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_11 : ([218, 219, 225, 228, 231, 232, 238, 241, 270] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
