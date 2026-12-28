module
import R740.Shard1

public import R740.Defs

@[expose] public section

namespace R740
theorem classes_4 : allB 1 (fun k => both (k + 4)) = true := by decide +kernel
end R740

end
