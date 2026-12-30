module
import R744.Shard18

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_21 : allB 1 (fun k => both (k + 21)) = true := by decide +kernel
end R744

end
