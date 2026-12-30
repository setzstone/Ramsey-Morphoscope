module

public section

/-!
# The statement alone: `R_4(6, 6) >= 745`

The theorem below asserts a coloring of the ordered groups of four points out of 744 with two colors, `true` and `false`. It does not
change when neighboring arguments are swapped, so the color depends only on which four points they are. No 6 different points have every
group of four in one color. `Solution.lean` proves the same statement.
-/

theorem HypergraphRamsey.R4_6_6_ge_745 :
    ∃ color4 : Fin 744 → Fin 744 → Fin 744 → Fin 744 → Bool,
      (∀ a b c d, color4 b a c d = color4 a b c d) ∧
      (∀ a b c d, color4 a c b d = color4 a b c d) ∧
      (∀ a b c d, color4 a b d c = color4 a b c d) ∧
      (∀ (c : Bool) (v : Fin 6 → Fin 744), (∀ i j, v i = v j → i = j) →
        ¬ ∀ i j m n : Fin 6, i ≠ j → i ≠ m → i ≠ n → j ≠ m → j ≠ n → m ≠ n → color4 (v i) (v j) (v m) (v n) = c) := by
  sorry

end
