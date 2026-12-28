module
import R740.Shard52

public import R740.Defs

@[expose] public section

namespace R740
theorem same_360 : allB 60 (fun k => same (k + 362)) = true := by decide +kernel
end R740

end
