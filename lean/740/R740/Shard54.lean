module
import R740.Shard51

public import R740.Defs

@[expose] public section

namespace R740
theorem same_300 : allB 60 (fun k => same (k + 302)) = true := by decide +kernel
end R740

end
