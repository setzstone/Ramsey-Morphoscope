module
import R740.Shard49

public import R740.Defs

@[expose] public section

namespace R740
theorem same_180 : allB 60 (fun k => same (k + 182)) = true := by decide +kernel
end R740

end
