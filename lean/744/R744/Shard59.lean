module
import R744.Shard56

public import R744.Defs

@[expose] public section

namespace R744
theorem same_600 : allB 60 (fun k => same (k + 602)) = true := by decide +kernel
end R744

end
