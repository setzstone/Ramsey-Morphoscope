module
import R744.Shard10

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_13 : allB 1 (fun k => both (k + 13)) = true := by decide +kernel
end R744

end
