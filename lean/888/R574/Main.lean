module

public import R574.Sound
public import R574.Fives
public import R574.Shard0
public import R574.Shard1
public import R574.Shard2
public import R574.Shard3
public import R574.Shard4
public import R574.Shard5
public import R574.Shard6
public import R574.Shard7
public import R574.Shard8
public import R574.Shard9
public import R574.Shard10
public import R574.Shard11
public import R574.Shard12
public import R574.Shard13
public import R574.Shard14
public import R574.Shard15
public import R574.Shard16
public import R574.Shard17
public import R574.Shard18
public import R574.Shard19
public import R574.Shard20
public import R574.Shard21
public import R574.Shard22
public import R574.Shard23
public import R574.Shard24
public import R574.Shard25
public import R574.Shard26
public import R574.Shard27
public import R574.Shard28
public import R574.Shard29
public import R574.Shard30
public import R574.Shard31
public import R574.Shard32
public import R574.Shard33
public import R574.Shard34
public import R574.Shard35
public import R574.Shard36

@[expose] public section

/-!
Joins the shards, and names the 888 points of `V` by the numbers 0..887.
No Mathlib, no `sorry`, no `native_decide`.
-/

namespace R574

def shardLists : List (List Nat) :=
  [[2, 3, 4, 5],
   [6, 7, 8, 9],
   [10, 11, 12, 13],
   [14, 15, 16, 17],
   [18, 19, 20, 21],
   [22, 23, 24, 25],
   [26, 27, 28, 29],
   [30, 31, 32, 33],
   [34, 35, 36, 39],
   [40, 41, 42, 43],
   [44, 45, 46, 47],
   [48, 49, 50, 51],
   [52, 53, 54, 55],
   [56, 57, 58, 59],
   [60, 61, 62, 63],
   [64, 65, 66, 67],
   [68, 69, 73, 78],
   [79, 80, 81, 82],
   [83, 84, 85, 86],
   [87, 88, 89, 93],
   [94, 99, 100, 101],
   [102, 103, 104, 105],
   [106, 107, 108, 109],
   [110, 113, 114, 117],
   [118, 123, 126, 127],
   [128, 132, 137, 142],
   [143, 144, 147, 153],
   [161, 162, 163, 164],
   [167, 173, 174, 175],
   [178, 179, 180, 183],
   [184, 185, 192, 193],
   [196, 206, 211, 212],
   [213, 214, 221, 229],
   [245, 246, 251, 258],
   [262, 276, 277, 280],
   [303, 311, 312, 331],
   [339, 342, 343, 394]]

theorem reps_eq_flatten : REPS = shardLists.flatten := by decide +kernel

theorem list_all_append {p : Nat → Bool} {l1 l2 : List Nat}
    (h1 : l1.all p = true) (h2 : l2.all p = true) : (l1 ++ l2).all p = true := by
  rw [List.all_append, h1, h2]; rfl

/-- No class has five points with every group of four in color 1. -/
theorem fives : ∀ r, r ∈ REPS → checkX tau true 1 r = true :=
  List.all_eq_true.mp fives_bool

theorem sevens_bool : REPS.all (checkX tau false 3) = true := by
  rw [reps_eq_flatten]
  simp only [shardLists, List.flatten_cons, List.flatten_nil, List.append_nil]
  exact (list_all_append shard_0 (list_all_append shard_1 (list_all_append shard_2 (list_all_append shard_3 (list_all_append shard_4 (list_all_append shard_5 (list_all_append shard_6 (list_all_append shard_7 (list_all_append shard_8 (list_all_append shard_9 (list_all_append shard_10 (list_all_append shard_11 (list_all_append shard_12 (list_all_append shard_13 (list_all_append shard_14 (list_all_append shard_15 (list_all_append shard_16 (list_all_append shard_17 (list_all_append shard_18 (list_all_append shard_19 (list_all_append shard_20 (list_all_append shard_21 (list_all_append shard_22 (list_all_append shard_23 (list_all_append shard_24 (list_all_append shard_25 (list_all_append shard_26 (list_all_append shard_27 (list_all_append shard_28 (list_all_append shard_29 (list_all_append shard_30 (list_all_append shard_31 (list_all_append shard_32 (list_all_append shard_33 (list_all_append shard_34 (list_all_append shard_35 shard_36))))))))))))))))))))))))))))))))))))

/-- No class has seven points with every group of four in color 0. -/
theorem sevens : ∀ r, r ∈ REPS → checkX tau false 3 r = true :=
  List.all_eq_true.mp sevens_bool

/-- The points 0..887 as members of `V`; the last one is infinity. -/
def vOfFin (i : Fin 888) : V :=
  if h : i.val < Q then some ⟨i.val, h⟩ else none

theorem vOfFin_inj : ∀ i j : Fin 888, vOfFin i = vOfFin j → i = j := by
  intro i j hij
  simp only [vOfFin] at hij
  split at hij <;> split at hij
  · injection hij with h1; exact Fin.ext (congrArg (fun x : Fq => x.val) h1)
  · cases hij
  · cases hij
  · apply Fin.ext; have hi := i.isLt; have hj := j.isLt; simp only [Q] at *; omega

end R574

end
