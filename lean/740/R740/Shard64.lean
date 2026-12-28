module
import R740.Shard61

public import R740.Defs

@[expose] public section

namespace R740
theorem sym_24 : allB 12 (fun k => sym (k + 24)) = true := by decide +kernel
end R740

end
