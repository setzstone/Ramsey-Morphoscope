module
import R744.Shard48

public import R744.Defs

@[expose] public section

namespace R744
theorem same_120 : allB 60 (fun k => same (k + 122)) = true := by decide +kernel
end R744

end
