module
import R744.Shard12

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_15 : allB 1 (fun k => both (k + 15)) = true := by decide +kernel
end R744

end
