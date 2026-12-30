module

public import R744.Sound
public import R744.Shard0
public import R744.Shard1
public import R744.Shard2
public import R744.Shard3
public import R744.Shard4
public import R744.Shard5
public import R744.Shard6
public import R744.Shard7
public import R744.Shard8
public import R744.Shard9
public import R744.Shard10
public import R744.Shard11
public import R744.Shard12
public import R744.Shard13
public import R744.Shard14
public import R744.Shard15
public import R744.Shard16
public import R744.Shard17
public import R744.Shard18
public import R744.Shard19
public import R744.Shard20
public import R744.Shard21
public import R744.Shard22
public import R744.Shard23
public import R744.Shard24
public import R744.Shard25
public import R744.Shard26
public import R744.Shard27
public import R744.Shard28
public import R744.Shard29
public import R744.Shard30
public import R744.Shard31
public import R744.Shard32
public import R744.Shard33
public import R744.Shard34
public import R744.Shard35
public import R744.Shard36
public import R744.Shard37
public import R744.Shard38
public import R744.Shard39
public import R744.Shard40
public import R744.Shard41
public import R744.Shard42
public import R744.Shard43
public import R744.Shard44
public import R744.Shard45
public import R744.Shard46
public import R744.Shard47
public import R744.Shard48
public import R744.Shard49
public import R744.Shard50
public import R744.Shard51
public import R744.Shard52
public import R744.Shard53
public import R744.Shard54
public import R744.Shard55
public import R744.Shard56
public import R744.Shard57
public import R744.Shard58
public import R744.Shard59
public import R744.Shard60
public import R744.Shard61
public import R744.Shard62
public import R744.Shard63
public import R744.Shard64
public import R744.Shard65
public import R744.Shard66

@[expose] public section

/-! Joins the computed parts. No Mathlib, no `sorry`, no `native_decide`. -/

namespace R744

theorem cut {f : Nat → Bool} {n a i : Nat} (h : allB n (fun k => f (k + a)) = true) (h1 : a ≤ i) (h2 : i < a + n) : f i = true := by
  have := allB_true h (i - a) (by omega)
  rwa [Nat.sub_add_cancel h1] at this

/-- The search finds no six points of one color, in any of the 247 classes. -/
theorem classes : ∀ i, i < 247 → both i = true := by
  intro i hi
  by_cases h0 : i < 1
  · exact cut classes_0 (by omega) (by omega)
  by_cases h1 : i < 2
  · exact cut classes_1 (by omega) (by omega)
  by_cases h2 : i < 3
  · exact cut classes_2 (by omega) (by omega)
  by_cases h3 : i < 4
  · exact cut classes_3 (by omega) (by omega)
  by_cases h4 : i < 5
  · exact cut classes_4 (by omega) (by omega)
  by_cases h5 : i < 6
  · exact cut classes_5 (by omega) (by omega)
  by_cases h6 : i < 7
  · exact cut classes_6 (by omega) (by omega)
  by_cases h7 : i < 8
  · exact cut classes_7 (by omega) (by omega)
  by_cases h8 : i < 9
  · exact cut classes_8 (by omega) (by omega)
  by_cases h9 : i < 10
  · exact cut classes_9 (by omega) (by omega)
  by_cases h10 : i < 11
  · exact cut classes_10 (by omega) (by omega)
  by_cases h11 : i < 12
  · exact cut classes_11 (by omega) (by omega)
  by_cases h12 : i < 13
  · exact cut classes_12 (by omega) (by omega)
  by_cases h13 : i < 14
  · exact cut classes_13 (by omega) (by omega)
  by_cases h14 : i < 15
  · exact cut classes_14 (by omega) (by omega)
  by_cases h15 : i < 16
  · exact cut classes_15 (by omega) (by omega)
  by_cases h16 : i < 17
  · exact cut classes_16 (by omega) (by omega)
  by_cases h17 : i < 18
  · exact cut classes_17 (by omega) (by omega)
  by_cases h18 : i < 19
  · exact cut classes_18 (by omega) (by omega)
  by_cases h19 : i < 20
  · exact cut classes_19 (by omega) (by omega)
  by_cases h20 : i < 21
  · exact cut classes_20 (by omega) (by omega)
  by_cases h21 : i < 22
  · exact cut classes_21 (by omega) (by omega)
  by_cases h22 : i < 23
  · exact cut classes_22 (by omega) (by omega)
  by_cases h23 : i < 24
  · exact cut classes_23 (by omega) (by omega)
  by_cases h24 : i < 25
  · exact cut classes_24 (by omega) (by omega)
  by_cases h25 : i < 26
  · exact cut classes_25 (by omega) (by omega)
  by_cases h26 : i < 27
  · exact cut classes_26 (by omega) (by omega)
  by_cases h27 : i < 29
  · exact cut classes_27 (by omega) (by omega)
  by_cases h29 : i < 31
  · exact cut classes_29 (by omega) (by omega)
  by_cases h31 : i < 33
  · exact cut classes_31 (by omega) (by omega)
  by_cases h33 : i < 35
  · exact cut classes_33 (by omega) (by omega)
  by_cases h35 : i < 37
  · exact cut classes_35 (by omega) (by omega)
  by_cases h37 : i < 39
  · exact cut classes_37 (by omega) (by omega)
  by_cases h39 : i < 41
  · exact cut classes_39 (by omega) (by omega)
  by_cases h41 : i < 44
  · exact cut classes_41 (by omega) (by omega)
  by_cases h44 : i < 47
  · exact cut classes_44 (by omega) (by omega)
  by_cases h47 : i < 50
  · exact cut classes_47 (by omega) (by omega)
  by_cases h50 : i < 53
  · exact cut classes_50 (by omega) (by omega)
  by_cases h53 : i < 57
  · exact cut classes_53 (by omega) (by omega)
  by_cases h57 : i < 61
  · exact cut classes_57 (by omega) (by omega)
  by_cases h61 : i < 66
  · exact cut classes_61 (by omega) (by omega)
  by_cases h66 : i < 72
  · exact cut classes_66 (by omega) (by omega)
  by_cases h72 : i < 79
  · exact cut classes_72 (by omega) (by omega)
  by_cases h79 : i < 89
  · exact cut classes_79 (by omega) (by omega)
  by_cases h89 : i < 103
  · exact cut classes_89 (by omega) (by omega)
  by_cases h103 : i < 126
  · exact cut classes_103 (by omega) (by omega)
  by_cases h126 : i < 166
  · exact cut classes_126 (by omega) (by omega)
  by_cases h166 : i < 217
  · exact cut classes_166 (by omega) (by omega)
  exact cut classes_217 (by omega) (by omega)

theorem all_same : ∀ i, 2 ≤ i → i < 743 → same i = true := by
  intro i h2 hi
  by_cases h0 : i < 62
  · exact cut same_0 (by omega) (by omega)
  by_cases h60 : i < 122
  · exact cut same_60 (by omega) (by omega)
  by_cases h120 : i < 182
  · exact cut same_120 (by omega) (by omega)
  by_cases h180 : i < 242
  · exact cut same_180 (by omega) (by omega)
  by_cases h240 : i < 302
  · exact cut same_240 (by omega) (by omega)
  by_cases h300 : i < 362
  · exact cut same_300 (by omega) (by omega)
  by_cases h360 : i < 422
  · exact cut same_360 (by omega) (by omega)
  by_cases h420 : i < 482
  · exact cut same_420 (by omega) (by omega)
  by_cases h480 : i < 542
  · exact cut same_480 (by omega) (by omega)
  by_cases h540 : i < 602
  · exact cut same_540 (by omega) (by omega)
  by_cases h600 : i < 662
  · exact cut same_600 (by omega) (by omega)
  by_cases h660 : i < 722
  · exact cut same_660 (by omega) (by omega)
  exact cut same_720 (by omega) (by omega)

theorem all_sym : ∀ i, i < 47 → sym i = true := by
  intro i hi
  by_cases h0 : i < 12
  · exact cut sym_0 (by omega) (by omega)
  by_cases h12 : i < 24
  · exact cut sym_12 (by omega) (by omega)
  by_cases h24 : i < 36
  · exact cut sym_24 (by omega) (by omega)
  exact cut sym_36 (by omega) (by omega)

theorem tables : Tables := ⟨all_same, all_sym, fun _ h2 hi => cut cover_all h2 (by omega)⟩

end R744

end
