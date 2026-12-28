module

/-
Adapted from Matt Van Horn's Lean 4 proof of R_4(6, 6) >= 685 (github.com/mvanhorn/hypergraph-ramsey-lean4,
doi:10.5281/zenodo.24918814), used under the Apache License 2.0. Changed on December 26, 2026: the prime is 709 instead
of 683, the color table, inverse table and class list are those of answer_710.txt, the namespace is R664,
and the R_5(6, 6) half of the original is left out. The field algebra and the soundness argument are Van Horn's.
-/

public import R664.Sound
public import R664.Shard0
public import R664.Shard1
public import R664.Shard2
public import R664.Shard3
public import R664.Shard4
public import R664.Shard5
public import R664.Shard6
public import R664.Shard7
public import R664.Shard8
public import R664.Shard9
public import R664.Shard10
public import R664.Shard11

@[expose] public section

/-!
Complete pure-kernel Lean 4 formal proof that R_4(6, 6) >= 711.
Witness: PGL(2, 709)-invariant 2-coloring `color4` of the 4-subsets of V = P^1(F_709) (|V| = 710).
Zero Mathlib, zero `sorry`, zero `native_decide`, zero `Lean.ofReduceBool`.
-/

namespace R664

def shardLists : List (List Nat) :=
  [[2, 3, 4, 5, 6, 7, 8, 9, 10, 11],
   [12, 13, 14, 15, 16, 17, 18, 19, 20, 21],
   [22, 23, 24, 25, 26, 27, 28, 29, 30, 31],
   [32, 33, 34, 35, 36, 37, 38, 39, 40, 41],
   [42, 45, 46, 47, 48, 49, 50, 51, 52, 53],
   [54, 55, 58, 61, 62, 65, 66, 67, 68, 69],
   [70, 75, 78, 79, 80, 83, 84, 85, 86, 87],
   [88, 89, 90, 91, 92, 95, 96, 98, 99, 102],
   [103, 114, 122, 125, 126, 137, 138, 141, 154, 155],
   [159, 160, 161, 162, 165, 166, 167, 168, 169, 170],
   [174, 179, 180, 204, 209, 210, 214, 215, 216, 217],
   [218, 219, 225, 228, 231, 232, 238, 241, 270]]

theorem reps_eq_flatten : REPS = shardLists.flatten := by decide +kernel

theorem list_all_append {p : Nat → Bool} {l1 l2 : List Nat}
    (h1 : l1.all p = true) (h2 : l2.all p = true) : (l1 ++ l2).all p = true := by
  induction l1 with
  | nil => exact h2
  | cons a t ih =>
    simp only [List.cons_append, List.all_cons, Bool.and_eq_true] at h1 ⊢
    exact ⟨h1.1, ih h1.2⟩

theorem all_reps_bool : REPS.all (checkX tau) = true := by
  rw [reps_eq_flatten]
  simp only [shardLists, List.flatten_cons, List.flatten_nil, List.append_nil]
  exact (list_all_append shard_0 (list_all_append shard_1 (list_all_append shard_2 (list_all_append shard_3 (list_all_append shard_4 (list_all_append shard_5 (list_all_append shard_6 (list_all_append shard_7 (list_all_append shard_8 (list_all_append shard_9 (list_all_append shard_10 shard_11)))))))))))

theorem all_reps_ok : ∀ r, r ∈ REPS → checkX tau r = true := by
  intro r hr
  exact List.all_eq_true.mp all_reps_bool r hr

/-- Explicit bijection proving |V| = |Option (Fin 709)| = 710. -/
def vOfFin (i : Fin 710) : V :=
  if h : i.val < Q then some ⟨i.val, h⟩ else none

theorem vOfFin_bijective :
    (∀ i j : Fin 710, vOfFin i = vOfFin j → i = j) ∧ (∀ v : V, ∃ i : Fin 710, vOfFin i = v) := by
  constructor
  · intro i j hij
    simp only [vOfFin] at hij
    split at hij <;> split at hij
    · injection hij with h1; exact Fin.ext (congrArg (fun x : Fq => x.val) h1)
    · cases hij
    · cases hij
    · apply Fin.ext; have hi := i.isLt; have hj := j.isLt; simp only [Q] at *; omega
  · intro v
    cases v with
    | none =>
      refine ⟨⟨709, by decide⟩, ?_⟩
      simp [vOfFin, Q]
    | some x =>
      refine ⟨⟨x.val, by have := x.isLt; simp only [Q] at *; omega⟩, ?_⟩
      simp [vOfFin, x.isLt]

/-- Main theorem: the explicit 2-coloring `color4` of 4-subsets of the 710-vertex set
    `V = P^1(F_709)` (proved undirected via `color4_swap12`, `color4_swap23`, `color4_swap34`)
    contains NO monochromatic 6-clique. Hence R_4(6, 6) >= 711. -/
theorem R4_6_6_lower_bound :
    ∀ v1 v2 v3 v4 v5 v6 : V,
      PairwiseDistinct6 v1 v2 v3 v4 v5 v6 →
      ¬ AllSameColor6 color4 v1 v2 v3 v4 v5 v6 :=
  no_mono6_of_all_reps all_reps_ok

/-- Positive control: verify a single rep passes on valid `tau`. -/
theorem control_positive : checkX tau 2 = true := by decide +kernel

/-- Negative control (one class of cross-ratios recolored in `tauBad`): verify `checkX tauBad` catches a monochromatic K_6. -/
theorem control_negative_planted_bug : REPS.all (checkX tauBad) = false := by decide +kernel


end R664

end
