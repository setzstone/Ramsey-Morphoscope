module
import R744.Shard63

public import R744.Defs

@[expose] public section

namespace R744
theorem cover_all : allB 741 (fun k => cover (k + 2)) = true := by decide +kernel
end R744

end
