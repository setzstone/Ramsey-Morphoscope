module
import R740.Shard46

public import R740.Defs

@[expose] public section

namespace R740
theorem same_0 : allB 60 (fun k => same (k + 2)) = true := by decide +kernel
end R740

end
