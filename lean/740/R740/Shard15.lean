module
import R740.Shard12

public import R740.Defs

@[expose] public section

namespace R740
theorem classes_15 : allB 1 (fun k => both (k + 15)) = true := by decide +kernel
end R740

end
