module

/-
Adapted from Matt Van Horn's Lean 4 proof of R_4(6, 6) >= 685 (github.com/mvanhorn/hypergraph-ramsey-lean4,
doi:10.5281/zenodo.24918814), used under the Apache License 2.0. Changed on December 26, 2026: the prime is 709 instead
of 683, the color table, inverse table and class list are those of answer_710.txt, the namespace is R664,
and the R_5(6, 6) half of the original is left out. The field algebra and the soundness argument are Van Horn's.
-/

public section

/-!
# The statement alone: `R_4(6, 6) >= 711`

The theorem below asserts a Boolean coloring of the ordered 4-tuples of `Fin 710` that does not change when
neighboring arguments are swapped, so it depends only on the unordered group of four, with no 6 pairwise
distinct points whose fifteen groups of four all have one color. `Solution.lean` proves the same statement.
-/

/-- There exists an `S_4`-symmetric red/blue 2-coloring of the 4-subsets of
    `Fin 710` containing no monochromatic `K_6^(4)`, proving `R_4(6, 6) >= 711`. -/
theorem HypergraphRamsey.R4_6_6_ge_711 :
    ∃ color4 : Fin 710 → Fin 710 → Fin 710 → Fin 710 → Bool,
      (∀ a b c d, color4 b a c d = color4 a b c d) ∧
      (∀ a b c d, color4 a c b d = color4 a b c d) ∧
      (∀ a b c d, color4 a b d c = color4 a b c d) ∧
      (∀ v1 v2 v3 v4 v5 v6 : Fin 710,
        v1 ≠ v2 → v1 ≠ v3 → v1 ≠ v4 → v1 ≠ v5 → v1 ≠ v6 →
        v2 ≠ v3 → v2 ≠ v4 → v2 ≠ v5 → v2 ≠ v6 →
        v3 ≠ v4 → v3 ≠ v5 → v3 ≠ v6 →
        v4 ≠ v5 → v4 ≠ v6 →
        v5 ≠ v6 →
        ¬ (∃ c : Bool,
            color4 v1 v2 v3 v4 = c ∧ color4 v1 v2 v3 v5 = c ∧ color4 v1 v2 v3 v6 = c ∧
            color4 v1 v2 v4 v5 = c ∧ color4 v1 v2 v4 v6 = c ∧ color4 v1 v2 v5 v6 = c ∧
            color4 v1 v3 v4 v5 = c ∧ color4 v1 v3 v4 v6 = c ∧ color4 v1 v3 v5 v6 = c ∧
            color4 v1 v4 v5 v6 = c ∧ color4 v2 v3 v4 v5 = c ∧ color4 v2 v3 v4 v6 = c ∧
            color4 v2 v3 v5 v6 = c ∧ color4 v2 v4 v5 v6 = c ∧ color4 v3 v4 v5 v6 = c)) := by
  sorry

end
