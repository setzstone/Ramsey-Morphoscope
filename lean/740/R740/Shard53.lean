module
import R740.Shard50

public import R740.Defs

@[expose] public section

namespace R740
theorem same_240 : allB 60 (fun k => same (k + 242)) = true := by decide +kernel
end R740

end
