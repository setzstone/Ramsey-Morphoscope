module
import R664.Shard7

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_10 : ([174, 179, 180, 204, 209, 210, 214, 215, 216, 217] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
