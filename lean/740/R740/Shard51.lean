module
import R740.Shard48

public import R740.Defs

@[expose] public section

namespace R740
theorem same_120 : allB 60 (fun k => same (k + 122)) = true := by decide +kernel
end R740

end
