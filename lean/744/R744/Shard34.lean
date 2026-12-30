module
import R744.Shard31

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_41 : allB 3 (fun k => both (k + 41)) = true := by decide +kernel
end R744

end
