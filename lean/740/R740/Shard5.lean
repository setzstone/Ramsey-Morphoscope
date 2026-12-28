module
import R740.Shard2

public import R740.Defs

@[expose] public section

namespace R740
theorem classes_5 : allB 1 (fun k => both (k + 5)) = true := by decide +kernel
end R740

end
