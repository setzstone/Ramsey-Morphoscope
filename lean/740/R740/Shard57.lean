module
import R740.Shard54

public import R740.Defs

@[expose] public section

namespace R740
theorem same_480 : allB 60 (fun k => same (k + 482)) = true := by decide +kernel
end R740

end
