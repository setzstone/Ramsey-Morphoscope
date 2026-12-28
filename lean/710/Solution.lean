module

/-
Adapted from Matt Van Horn's Lean 4 proof of R_4(6, 6) >= 685 (github.com/mvanhorn/hypergraph-ramsey-lean4,
doi:10.5281/zenodo.24918814), used under the Apache License 2.0. Changed on December 26, 2026: the prime is 709 instead
of 683, the color table, inverse table and class list are those of answer_710.txt, the namespace is R664,
and the R_5(6, 6) half of the original is left out. The field algebra and the soundness argument are Van Horn's.
-/

public import R664.Main

public section

private def finColor4 (a b c d : Fin 710) : Bool :=
  if a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d then
    R664.color4 (R664.vOfFin a) (R664.vOfFin b) (R664.vOfFin c) (R664.vOfFin d)
  else false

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
  have hinj := R664.vOfFin_bijective.1
  have toD4 : ∀ {a b c d : Fin 710},
      a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d →
      R664.Distinct4 (R664.vOfFin a) (R664.vOfFin b) (R664.vOfFin c) (R664.vOfFin d) := by
    intro a b c d ⟨h1, h2, h3, h4, h5, h6⟩
    exact ⟨fun e => h1 (hinj _ _ e), fun e => h2 (hinj _ _ e), fun e => h3 (hinj _ _ e),
           fun e => h4 (hinj _ _ e), fun e => h5 (hinj _ _ e), fun e => h6 (hinj _ _ e)⟩
  refine ⟨finColor4, ?_, ?_, ?_, ?_⟩
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : b ≠ a ∧ b ≠ c ∧ b ≠ d ∧ a ≠ c ∧ a ≠ d ∧ c ≠ d :=
        ⟨h.1.symm, h.2.2.2.1, h.2.2.2.2.1, h.2.1, h.2.2.1, h.2.2.2.2.2⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R664.color4_swap12 (toD4 h)
    · have h' : ¬ (b ≠ a ∧ b ≠ c ∧ b ≠ d ∧ a ≠ c ∧ a ≠ d ∧ c ≠ d) := fun h' =>
        h ⟨h'.1.symm, h'.2.2.2.1, h'.2.2.2.2.1, h'.2.1, h'.2.2.1, h'.2.2.2.2.2⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : a ≠ c ∧ a ≠ b ∧ a ≠ d ∧ c ≠ b ∧ c ≠ d ∧ b ≠ d :=
        ⟨h.2.1, h.1, h.2.2.1, h.2.2.2.1.symm, h.2.2.2.2.2, h.2.2.2.2.1⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R664.color4_swap23 (toD4 h)
    · have h' : ¬ (a ≠ c ∧ a ≠ b ∧ a ≠ d ∧ c ≠ b ∧ c ≠ d ∧ b ≠ d) := fun h' =>
        h ⟨h'.2.1, h'.1, h'.2.2.1, h'.2.2.2.1.symm, h'.2.2.2.2.2, h'.2.2.2.2.1⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : a ≠ b ∧ a ≠ d ∧ a ≠ c ∧ b ≠ d ∧ b ≠ c ∧ d ≠ c :=
        ⟨h.1, h.2.2.1, h.2.1, h.2.2.2.2.1, h.2.2.2.1, h.2.2.2.2.2.symm⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R664.color4_swap34 (toD4 h)
    · have h' : ¬ (a ≠ b ∧ a ≠ d ∧ a ≠ c ∧ b ≠ d ∧ b ≠ c ∧ d ≠ c) := fun h' =>
        h ⟨h'.1, h'.2.2.1, h'.2.1, h'.2.2.2.2.1, h'.2.2.2.1, h'.2.2.2.2.2.symm⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro v1 v2 v3 v4 v5 v6 h12 h13 h14 h15 h16 h23 h24 h25 h26 h34 h35 h36 h45 h46 h56 hmono
    rcases hmono with ⟨c, e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15⟩
    simp only [finColor4, h12, h13, h14, h15, h16, h23, h24, h25, h26, h34, h35, h36, h45, h46, h56,
               ne_eq, not_false_eq_true, and_self, ↓reduceIte] at e1 e2 e3 e4 e5 e6 e7 e8 e9 e10 e11 e12 e13 e14 e15
    exact R664.R4_6_6_lower_bound
      (R664.vOfFin v1) (R664.vOfFin v2) (R664.vOfFin v3)
      (R664.vOfFin v4) (R664.vOfFin v5) (R664.vOfFin v6)
      ⟨fun e => h12 (hinj _ _ e), fun e => h13 (hinj _ _ e), fun e => h14 (hinj _ _ e),
       fun e => h15 (hinj _ _ e), fun e => h16 (hinj _ _ e), fun e => h23 (hinj _ _ e),
       fun e => h24 (hinj _ _ e), fun e => h25 (hinj _ _ e), fun e => h26 (hinj _ _ e),
       fun e => h34 (hinj _ _ e), fun e => h35 (hinj _ _ e), fun e => h36 (hinj _ _ e),
       fun e => h45 (hinj _ _ e), fun e => h46 (hinj _ _ e), fun e => h56 (hinj _ _ e)⟩
      ⟨c, e1, e2, e3, e4, e5, e6, e7, e8, e9, e10, e11, e12, e13, e14, e15⟩

end
