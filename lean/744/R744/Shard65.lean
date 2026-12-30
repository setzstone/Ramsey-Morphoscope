module
import R744.Shard62

public import R744.Defs

@[expose] public section

namespace R744
theorem sym_36 : allB 11 (fun k => sym (k + 36)) = true := by decide +kernel
end R744

end
