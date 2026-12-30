module

public import R744.Defs

@[expose] public section

namespace R744
theorem classes_2 : allB 1 (fun k => both (k + 2)) = true := by decide +kernel
end R744

end
