module
import R740.Shard63

public import R740.Defs

@[expose] public section

namespace R740
theorem cover_all : allB 737 (fun k => cover (k + 2)) = true := by decide +kernel
end R740

end
