module
import R744.Shard49

public import R744.Defs

@[expose] public section

namespace R744
theorem same_180 : allB 60 (fun k => same (k + 182)) = true := by decide +kernel
end R744

end
