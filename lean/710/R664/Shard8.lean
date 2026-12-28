module
import R664.Shard5

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_8 : ([103, 114, 122, 125, 126, 137, 138, 141, 154, 155] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
