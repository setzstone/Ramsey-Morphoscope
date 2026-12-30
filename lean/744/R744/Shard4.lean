module
import R744.Shard1

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_4 : allB 1 (fun k => both (k + 4)) = true := by decide +kernel
end R744

end
