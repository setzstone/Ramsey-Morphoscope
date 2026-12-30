module
import R744.Shard7

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_10 : allB 1 (fun k => both (k + 10)) = true := by decide +kernel
end R744

end
