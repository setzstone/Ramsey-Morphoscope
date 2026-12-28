module
import R740.Shard60

public import R740.Defs

@[expose] public section

namespace R740
theorem sym_12 : allB 12 (fun k => sym (k + 12)) = true := by decide +kernel
end R740

end
