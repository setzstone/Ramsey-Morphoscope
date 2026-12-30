module
import R744.Shard5

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_8 : allB 1 (fun k => both (k + 8)) = true := by decide +kernel
end R744

end
