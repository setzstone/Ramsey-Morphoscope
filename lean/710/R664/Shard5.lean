module
import R664.Shard2

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_5 : ([54, 55, 58, 61, 62, 65, 66, 67, 68, 69] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
