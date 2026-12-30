module
import R744.Shard53

public import R744.Defs

@[expose] public section

namespace R744
theorem same_420 : allB 60 (fun k => same (k + 422)) = true := by decide +kernel
end R744

end
