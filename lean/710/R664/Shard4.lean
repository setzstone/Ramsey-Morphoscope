module
import R664.Shard1

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_4 : ([42, 45, 46, 47, 48, 49, 50, 51, 52, 53] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
