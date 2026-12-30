module
import R744.Shard58

public import R744.Defs

@[expose] public section

namespace R744
theorem same_720 : allB 21 (fun k => same (k + 722)) = true := by decide +kernel
end R744

end
