module
import R740.Shard62

public import R740.Defs

@[expose] public section

namespace R740
theorem sym_36 : allB 11 (fun k => sym (k + 36)) = true := by decide +kernel
end R740

end
