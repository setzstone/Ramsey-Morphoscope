module
import R744.Shard14

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_17 : allB 1 (fun k => both (k + 17)) = true := by decide +kernel
end R744

end
