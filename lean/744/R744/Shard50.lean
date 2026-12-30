module
import R744.Shard47

public import R744.Defs

@[expose] public section

namespace R744
theorem same_60 : allB 60 (fun k => same (k + 62)) = true := by decide +kernel
end R744

end
