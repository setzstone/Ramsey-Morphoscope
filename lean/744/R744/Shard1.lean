module

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_1 : allB 1 (fun k => both (k + 1)) = true := by decide +kernel
end R744

end
