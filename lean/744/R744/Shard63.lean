module
import R744.Shard60

public import R744.Defs

@[expose] public section

namespace R744
theorem sym_12 : allB 12 (fun k => sym (k + 12)) = true := by decide +kernel
end R744

end
