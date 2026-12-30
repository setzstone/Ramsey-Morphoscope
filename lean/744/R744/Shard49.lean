module
import R744.Shard46

public import R744.Defs

@[expose] public section

namespace R744
theorem same_0 : allB 60 (fun k => same (k + 2)) = true := by decide +kernel
end R744

end
