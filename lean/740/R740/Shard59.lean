module
import R740.Shard56

public import R740.Defs

@[expose] public section

namespace R740
theorem same_600 : allB 60 (fun k => same (k + 602)) = true := by decide +kernel
end R740

end
