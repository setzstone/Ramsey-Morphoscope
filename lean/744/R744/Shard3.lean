module
import R744.Shard0

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_3 : allB 1 (fun k => both (k + 3)) = true := by decide +kernel
end R744

end
