module
import R664.Shard3

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_6 : ([70, 75, 78, 79, 80, 83, 84, 85, 86, 87] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
