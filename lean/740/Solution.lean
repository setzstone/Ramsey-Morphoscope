module

/-
The step from ordered groups of four to a symmetric coloring (`finColor4` and the way its three swap lemmas are proved) is Matt Van Horn's,
from the Lean 4 proof of R_4(6, 6) >= 685 (github.com/mvanhorn/hypergraph-ramsey-lean4, doi:10.5281/zenodo.24918814), used under the
Apache License 2.0. Changed on December 28, 2026: the point count, the namespace, and the statement for six points.
-/

public import R740.Main

public section

private noncomputable def finColor4 (a b c d : Fin 740) : Bool :=
  if a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d then R740.colN a.val b.val c.val d.val else false

theorem HypergraphRamsey.R4_6_6_ge_741 :
    ∃ color4 : Fin 740 → Fin 740 → Fin 740 → Fin 740 → Bool,
      (∀ a b c d, color4 b a c d = color4 a b c d) ∧
      (∀ a b c d, color4 a c b d = color4 a b c d) ∧
      (∀ a b c d, color4 a b d c = color4 a b c d) ∧
      (∀ (c : Bool) (v : Fin 6 → Fin 740), (∀ i j, v i = v j → i = j) →
        ¬ ∀ i j m n : Fin 6, i ≠ j → i ≠ m → i ≠ n → j ≠ m → j ≠ n → m ≠ n → color4 (v i) (v j) (v m) (v n) = c) := by
  have le : ∀ a : Fin 740, a.val ≤ 739 := fun a => by omega
  have toD4 : ∀ {a b c d : Fin 740}, a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d → R740.D4 a.val b.val c.val d.val := by
    intro a b c d ⟨h1, h2, h3, h4, h5, h6⟩
    exact ⟨fun e => h1 (Fin.ext e), fun e => h2 (Fin.ext e), fun e => h3 (Fin.ext e),
           fun e => h4 (Fin.ext e), fun e => h5 (Fin.ext e), fun e => h6 (Fin.ext e)⟩
  refine ⟨finColor4, ?_, ?_, ?_, ?_⟩
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : b ≠ a ∧ b ≠ c ∧ b ≠ d ∧ a ≠ c ∧ a ≠ d ∧ c ≠ d :=
        ⟨h.1.symm, h.2.2.2.1, h.2.2.2.2.1, h.2.1, h.2.2.1, h.2.2.2.2.2⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R740.col12 R740.tables (toD4 h) (le _) (le _) (le _) (le _)
    · have h' : ¬ (b ≠ a ∧ b ≠ c ∧ b ≠ d ∧ a ≠ c ∧ a ≠ d ∧ c ≠ d) := fun h' =>
        h ⟨h'.1.symm, h'.2.2.2.1, h'.2.2.2.2.1, h'.2.1, h'.2.2.1, h'.2.2.2.2.2⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : a ≠ c ∧ a ≠ b ∧ a ≠ d ∧ c ≠ b ∧ c ≠ d ∧ b ≠ d :=
        ⟨h.2.1, h.1, h.2.2.1, h.2.2.2.1.symm, h.2.2.2.2.2, h.2.2.2.2.1⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R740.col23 R740.tables (toD4 h) (le _) (le _) (le _) (le _)
    · have h' : ¬ (a ≠ c ∧ a ≠ b ∧ a ≠ d ∧ c ≠ b ∧ c ≠ d ∧ b ≠ d) := fun h' =>
        h ⟨h'.2.1, h'.1, h'.2.2.1, h'.2.2.2.1.symm, h'.2.2.2.2.2, h'.2.2.2.2.1⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : a ≠ b ∧ a ≠ d ∧ a ≠ c ∧ b ≠ d ∧ b ≠ c ∧ d ≠ c :=
        ⟨h.1, h.2.2.1, h.2.1, h.2.2.2.2.1, h.2.2.2.1, h.2.2.2.2.2.symm⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R740.col34 R740.tables (toD4 h) (le _) (le _) (le _) (le _)
    · have h' : ¬ (a ≠ b ∧ a ≠ d ∧ a ≠ c ∧ b ≠ d ∧ b ≠ c ∧ d ≠ c) := fun h' =>
        h ⟨h'.1, h'.2.2.1, h'.2.1, h'.2.2.2.2.1, h'.2.2.2.1, h'.2.2.2.2.2.symm⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro c v hv h
    refine R740.no_six R740.tables R740.classes c (fun i => (v i).val) (fun i => le _) (fun i j e => hv _ _ (Fin.ext e)) ?_
    intro i j m n ⟨h1, h2, h3, h4, h5, h6⟩
    have dv : ∀ {i j : Fin 6}, (v i).val ≠ (v j).val → v i ≠ v j := fun h e => h (congrArg Fin.val e)
    have di : ∀ {i j : Fin 6}, (v i).val ≠ (v j).val → i ≠ j := fun h e => h (congrArg (fun t => (v t).val) e)
    have := h i j m n (di h1) (di h2) (di h3) (di h4) (di h5) (di h6)
    rwa [finColor4, ite_eq_left ⟨dv h1, dv h2, dv h3, dv h4, dv h5, dv h6⟩] at this

end
