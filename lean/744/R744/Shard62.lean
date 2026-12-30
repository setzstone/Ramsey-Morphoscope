module
import R744.Shard59

public import R744.Defs

@[expose] public section

namespace R744
theorem sym_0 : allB 12 (fun k => sym (k + 0)) = true := by decide +kernel
end R744

end
