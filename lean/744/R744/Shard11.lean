module
import R744.Shard8

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_11 : allB 1 (fun k => both (k + 11)) = true := by decide +kernel
end R744

end
