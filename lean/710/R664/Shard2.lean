module

public import R664.Defs

@[expose] public section

set_option maxRecDepth 2000000
set_option maxHeartbeats 8000000

namespace R664
theorem shard_2 : ([22, 23, 24, 25, 26, 27, 28, 29, 30, 31] : List Nat).all (checkX tau) = true := by decide +kernel
end R664

end
