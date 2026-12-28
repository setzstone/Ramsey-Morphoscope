module
import R740.Shard7

public import R740.Defs

@[expose] public section

namespace R740
theorem classes_10 : allB 1 (fun k => both (k + 10)) = true := by decide +kernel
end R740

end
