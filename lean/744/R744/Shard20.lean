module
import R744.Shard17

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_20 : allB 1 (fun k => both (k + 20)) = true := by decide +kernel
end R744

end
