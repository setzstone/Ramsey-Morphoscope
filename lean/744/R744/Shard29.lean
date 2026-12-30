module
import R744.Shard26

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_31 : allB 2 (fun k => both (k + 31)) = true := by decide +kernel
end R744

end
