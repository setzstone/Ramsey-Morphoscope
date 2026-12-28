module

public section

/-!
# The statement alone: `R_4(5, 7) >= 889`

The theorem below asserts a coloring of the ordered groups of four points out of 888 with two colors, `true` and `false`. It does not
change when neighboring arguments are swapped, so the color depends only on which four points they are. No 5 different points have every
group of four `true`, and no 7 different points have every group of four `false`. `Solution.lean` proves the same statement.
-/

theorem HypergraphRamsey.R4_5_7_ge_889 :
    ∃ color4 : Fin 888 → Fin 888 → Fin 888 → Fin 888 → Bool,
      (∀ a b c d, color4 b a c d = color4 a b c d) ∧
      (∀ a b c d, color4 a c b d = color4 a b c d) ∧
      (∀ a b c d, color4 a b d c = color4 a b c d) ∧
      (∀ v : Fin 5 → Fin 888, (∀ i j, v i = v j → i = j) →
        ¬ ∀ i j m n : Fin 5, i ≠ j → i ≠ m → i ≠ n → j ≠ m → j ≠ n → m ≠ n → color4 (v i) (v j) (v m) (v n) = true) ∧
      (∀ v : Fin 7 → Fin 888, (∀ i j, v i = v j → i = j) →
        ¬ ∀ i j m n : Fin 7, i ≠ j → i ≠ m → i ≠ n → j ≠ m → j ≠ n → m ≠ n → color4 (v i) (v j) (v m) (v n) = false) := by
  sorry

end
