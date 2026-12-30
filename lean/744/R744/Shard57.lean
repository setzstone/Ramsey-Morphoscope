module
import R744.Shard54

public import R744.Defs

@[expose] public section

namespace R744
theorem same_480 : allB 60 (fun k => same (k + 482)) = true := by decide +kernel
end R744

end
