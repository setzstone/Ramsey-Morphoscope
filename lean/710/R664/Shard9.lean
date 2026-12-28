module
import R664.Shard6

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_9 : ([159, 160, 161, 162, 165, 166, 167, 168, 169, 170] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
