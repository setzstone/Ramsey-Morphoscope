module
import R744.Shard20

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_23 : allB 1 (fun k => both (k + 23)) = true := by decide +kernel
end R744

end
