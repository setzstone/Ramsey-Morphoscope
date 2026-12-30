module
import R744.Shard52

public import R744.Defs

@[expose] public section

namespace R744
theorem same_360 : allB 60 (fun k => same (k + 362)) = true := by decide +kernel
end R744

end
