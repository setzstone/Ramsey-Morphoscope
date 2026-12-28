module
import R740.Shard47

public import R740.Defs

@[expose] public section

namespace R740
theorem same_60 : allB 60 (fun k => same (k + 62)) = true := by decide +kernel
end R740

end
