module
import R740.Shard0

public import R740.Defs

@[expose] public section

namespace R740
theorem classes_3 : allB 1 (fun k => both (k + 3)) = true := by decide +kernel
end R740

end
