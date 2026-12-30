module
import R744.Shard50

public import R744.Defs

@[expose] public section

namespace R744
theorem same_240 : allB 60 (fun k => same (k + 242)) = true := by decide +kernel
end R744

end
