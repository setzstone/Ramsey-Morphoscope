module
import R744.Shard13

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_16 : allB 1 (fun k => both (k + 16)) = true := by decide +kernel
end R744

end
