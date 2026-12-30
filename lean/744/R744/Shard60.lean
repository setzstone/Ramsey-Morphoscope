module
import R744.Shard57

public import R744.Defs

@[expose] public section

namespace R744
theorem same_660 : allB 60 (fun k => same (k + 662)) = true := by decide +kernel
end R744

end
