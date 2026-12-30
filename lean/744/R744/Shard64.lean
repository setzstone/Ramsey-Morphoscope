module
import R744.Shard61

public import R744.Defs

@[expose] public section

namespace R744
theorem sym_24 : allB 12 (fun k => sym (k + 24)) = true := by decide +kernel
end R744

end
