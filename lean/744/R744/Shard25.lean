module
import R744.Shard22

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_25 : allB 1 (fun k => both (k + 25)) = true := by decide +kernel
end R744

end
