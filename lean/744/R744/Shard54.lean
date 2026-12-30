module
import R744.Shard51

public import R744.Defs

@[expose] public section

namespace R744
theorem same_300 : allB 60 (fun k => same (k + 302)) = true := by decide +kernel
end R744

end
