module

/-
The step from ordered groups of four to a symmetric coloring (`finColor4` and its three swap lemmas) is Matt Van Horn's, from the Lean 4
proof of R_4(6, 6) >= 685 (github.com/mvanhorn/hypergraph-ramsey-lean4, doi:10.5281/zenodo.24918814), used under the Apache License 2.0.
Changed on December 28, 2026: the point count, the namespace, and the statement for five and seven points.
-/

public import R574.Main

public section

private def finColor4 (a b c d : Fin 888) : Bool :=
  if a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d then
    R574.color4 (R574.vOfFin a) (R574.vOfFin b) (R574.vOfFin c) (R574.vOfFin d)
  else false

private theorem none_mono (c : Bool) (k : Nat) (hreps : ∀ r, r ∈ R574.REPS → R574.checkX R574.tau c k r = true)
    (v : Fin (4 + k) → Fin 888) (hv : ∀ i j, v i = v j → i = j)
    (h : ∀ i j m n : Fin (4 + k), i ≠ j → i ≠ m → i ≠ n → j ≠ m → j ≠ n → m ≠ n → finColor4 (v i) (v j) (v m) (v n) = c) :
    False := by
  refine R574.no_one_color c k hreps (fun i => R574.vOfFin (v i)) (fun i j e => hv _ _ (R574.vOfFin_inj _ _ e)) ?_
  intro i j m n ⟨h1, h2, h3, h4, h5, h6⟩
  have dv : ∀ {i j : Fin (4 + k)}, R574.vOfFin (v i) ≠ R574.vOfFin (v j) → v i ≠ v j := fun h e => h (congrArg R574.vOfFin e)
  have di : ∀ {i j : Fin (4 + k)}, R574.vOfFin (v i) ≠ R574.vOfFin (v j) → i ≠ j := fun h e => h (congrArg (fun t => R574.vOfFin (v t)) e)
  have := h i j m n (di h1) (di h2) (di h3) (di h4) (di h5) (di h6)
  rwa [finColor4, ite_eq_left ⟨dv h1, dv h2, dv h3, dv h4, dv h5, dv h6⟩] at this

theorem HypergraphRamsey.R4_5_7_ge_889 :
    ∃ color4 : Fin 888 → Fin 888 → Fin 888 → Fin 888 → Bool,
      (∀ a b c d, color4 b a c d = color4 a b c d) ∧
      (∀ a b c d, color4 a c b d = color4 a b c d) ∧
      (∀ a b c d, color4 a b d c = color4 a b c d) ∧
      (∀ v : Fin 5 → Fin 888, (∀ i j, v i = v j → i = j) →
        ¬ ∀ i j m n : Fin 5, i ≠ j → i ≠ m → i ≠ n → j ≠ m → j ≠ n → m ≠ n → color4 (v i) (v j) (v m) (v n) = true) ∧
      (∀ v : Fin 7 → Fin 888, (∀ i j, v i = v j → i = j) →
        ¬ ∀ i j m n : Fin 7, i ≠ j → i ≠ m → i ≠ n → j ≠ m → j ≠ n → m ≠ n → color4 (v i) (v j) (v m) (v n) = false) := by
  have hinj := R574.vOfFin_inj
  have toD4 : ∀ {a b c d : Fin 888},
      a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d →
      R574.Distinct4 (R574.vOfFin a) (R574.vOfFin b) (R574.vOfFin c) (R574.vOfFin d) := by
    intro a b c d ⟨h1, h2, h3, h4, h5, h6⟩
    exact ⟨fun e => h1 (hinj _ _ e), fun e => h2 (hinj _ _ e), fun e => h3 (hinj _ _ e),
           fun e => h4 (hinj _ _ e), fun e => h5 (hinj _ _ e), fun e => h6 (hinj _ _ e)⟩
  refine ⟨finColor4, ?_, ?_, ?_, ?_, ?_⟩
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : b ≠ a ∧ b ≠ c ∧ b ≠ d ∧ a ≠ c ∧ a ≠ d ∧ c ≠ d :=
        ⟨h.1.symm, h.2.2.2.1, h.2.2.2.2.1, h.2.1, h.2.2.1, h.2.2.2.2.2⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R574.color4_swap12 (toD4 h)
    · have h' : ¬ (b ≠ a ∧ b ≠ c ∧ b ≠ d ∧ a ≠ c ∧ a ≠ d ∧ c ≠ d) := fun h' =>
        h ⟨h'.1.symm, h'.2.2.2.1, h'.2.2.2.2.1, h'.2.1, h'.2.2.1, h'.2.2.2.2.2⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : a ≠ c ∧ a ≠ b ∧ a ≠ d ∧ c ≠ b ∧ c ≠ d ∧ b ≠ d :=
        ⟨h.2.1, h.1, h.2.2.1, h.2.2.2.1.symm, h.2.2.2.2.2, h.2.2.2.2.1⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R574.color4_swap23 (toD4 h)
    · have h' : ¬ (a ≠ c ∧ a ≠ b ∧ a ≠ d ∧ c ≠ b ∧ c ≠ d ∧ b ≠ d) := fun h' =>
        h ⟨h'.2.1, h'.1, h'.2.2.1, h'.2.2.2.1.symm, h'.2.2.2.2.2, h'.2.2.2.2.1⟩
      rw [ite_eq_right h', ite_eq_right h]
  · intro a b c d
    unfold finColor4
    by_cases h : a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
    · have h' : a ≠ b ∧ a ≠ d ∧ a ≠ c ∧ b ≠ d ∧ b ≠ c ∧ d ≠ c :=
        ⟨h.1, h.2.2.1, h.2.1, h.2.2.2.2.1, h.2.2.2.1, h.2.2.2.2.2.symm⟩
      rw [ite_eq_left h', ite_eq_left h]
      exact R574.color4_swap34 (toD4 h)
    · have h' : ¬ (a ≠ b ∧ a ≠ d ∧ a ≠ c ∧ b ≠ d ∧ b ≠ c ∧ d ≠ c) := fun h' =>
        h ⟨h'.1, h'.2.2.1, h'.2.1, h'.2.2.2.2.1, h'.2.2.2.1, h'.2.2.2.2.2.symm⟩
      rw [ite_eq_right h', ite_eq_right h]
  · exact fun v hv h => none_mono true 1 R574.fives v hv h
  · exact fun v hv h => none_mono false 3 R574.sevens v hv h

end
