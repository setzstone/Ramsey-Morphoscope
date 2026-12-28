module
import R740.Shard10

public import R740.Defs

@[expose] public section

namespace R740
theorem classes_13 : allB 1 (fun k => both (k + 13)) = true := by decide +kernel
end R740

end
