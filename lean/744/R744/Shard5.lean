module
import R744.Shard2

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_5 : allB 1 (fun k => both (k + 5)) = true := by decide +kernel
end R744

end
