module
import R740.Shard5

public import R740.Defs

@[expose] public section

namespace R740
theorem classes_8 : allB 1 (fun k => both (k + 8)) = true := by decide +kernel
end R740

end
