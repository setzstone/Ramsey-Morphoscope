module

public import R574.Field

@[expose] public section

/-!
Why the finite check is enough. If some set of `4 + k` points had every group of four in color `c`, a projective map would carry three
of its points to infinity, 0 and 1 and a fourth to a class representative, and `checkX` would have found it.
-/

namespace R574

/-! ### The search misses nothing -/

/-- `L` can be added to `S` one point at a time, as `search` does it. -/
def Compat (t : Nat → Bool) (c : Bool) : List Nat → List Nat → Prop
  | _, [] => True
  | S, y :: L => (∀ z, z ∈ L → okPairs t c y z S = true) ∧ Compat t c (y :: S) L

theorem search_sound (t : Nat → Bool) (c : Bool) :
    ∀ (k : Nat) (S C L : List Nat), search t c k S C = true → List.Sublist L C → L.length = k → Compat t c S L → False := by
  intro k
  induction k with
  | zero => intro S C L h _ _ _; simp [search] at h
  | succ k ih =>
    intro S C
    induction C with
    | nil =>
      intro L _ hs hl _
      cases hs
      simp at hl
    | cons a r ihC =>
      intro L h hs hl hc
      simp only [search, goAll, Bool.and_eq_true] at h
      cases hs with
      | cons _ hs' => exact ihC L (by simp only [search]; exact h.2) hs' hl hc
      | cons_cons _ hs' =>
        rename_i L'
        have hl' : L'.length = k := by simpa using hl
        refine ih (a :: S) _ L' h.1 ?_ hl' hc.2
        have h1 := hs'.filter (fun z => okPairs t c a z S)
        have h2 : L'.filter (fun z => okPairs t c a z S) = L' := List.filter_eq_self.mpr hc.1
        rw [h2] at h1
        exact h1

theorem sublist_of_sorted : ∀ (C L : List Nat), C.Pairwise (· < ·) → L.Pairwise (· < ·) → (∀ x, x ∈ L → x ∈ C) → List.Sublist L C := by
  intro C
  induction C with
  | nil =>
    intro L _ _ h
    cases L with
    | nil => exact List.Sublist.slnil
    | cons a l => exact absurd (h a (List.Mem.head l)) (by simp)
  | cons a r ih =>
    intro L hC hL h
    rw [List.pairwise_cons] at hC
    cases L with
    | nil => exact List.nil_sublist _
    | cons y l =>
      rw [List.pairwise_cons] at hL
      by_cases hya : y = a
      · subst hya
        refine List.Sublist.cons_cons y (ih l hC.2 hL.2 ?_)
        intro x hx
        have h1 := hL.1 x hx
        rcases List.mem_cons.mp (h x (List.mem_cons_of_mem _ hx)) with h2 | h2
        · omega
        · exact h2
      · have hyr : y ∈ r := by
          rcases List.mem_cons.mp (h y (List.Mem.head l)) with h2 | h2
          · exact absurd h2 hya
          · exact h2
        have hay := hC.1 y hyr
        refine List.Sublist.cons a (ih (y :: l) hC.2 (List.pairwise_cons.mpr hL) ?_)
        intro x hx
        rcases List.mem_cons.mp (h x hx) with h2 | h2
        · rcases List.mem_cons.mp hx with h3 | h3
          · omega
          · have h4 := hL.1 x h3; omega
        · exact h2

theorem insert_sorted (a : Nat) : ∀ (L : List Nat), L.Pairwise (· < ·) → a ∉ L →
    ∃ M : List Nat, M.length = L.length + 1 ∧ (∀ x, x ∈ M ↔ x = a ∨ x ∈ L) ∧ M.Pairwise (· < ·) := by
  intro L
  induction L with
  | nil => intro _ _; exact ⟨[a], rfl, by simp, by simp⟩
  | cons b r ih =>
    intro hL ha
    have hL' := List.pairwise_cons.mp hL
    have hab : a ≠ b := fun e => ha (by rw [e]; exact List.Mem.head r)
    by_cases hlt : a < b
    · refine ⟨a :: b :: r, by simp, by simp, ?_⟩
      refine List.pairwise_cons.mpr ⟨?_, hL⟩
      intro x hx
      rcases List.mem_cons.mp hx with h | h
      · omega
      · have := hL'.1 x h; omega
    · rcases ih hL'.2 (fun h => ha (List.mem_cons_of_mem b h)) with ⟨M, h1, h2, h3⟩
      refine ⟨b :: M, by simp [h1], ?_, List.pairwise_cons.mpr ⟨?_, h3⟩⟩
      · intro x
        rw [List.mem_cons, h2 x, List.mem_cons]
        constructor
        · rintro (h | h | h)
          · exact Or.inr (Or.inl h)
          · exact Or.inl h
          · exact Or.inr (Or.inr h)
        · rintro (h | h | h)
          · exact Or.inr (Or.inl h)
          · exact Or.inl h
          · exact Or.inr (Or.inr h)
      · intro x hx
        rcases (h2 x).mp hx with h | h
        · omega
        · exact hL'.1 x h

theorem exists_sorted : ∀ (L : List Nat), L.Nodup →
    ∃ M : List Nat, M.length = L.length ∧ (∀ x, x ∈ M ↔ x ∈ L) ∧ M.Pairwise (· < ·) := by
  intro L
  induction L with
  | nil => intro _; exact ⟨[], rfl, by simp, by simp⟩
  | cons a r ih =>
    intro h
    have h' := List.nodup_cons.mp h
    rcases ih h'.2 with ⟨M, h1, h2, h3⟩
    rcases insert_sorted a M h3 (fun hm => h'.1 ((h2 a).mp hm)) with ⟨M', k1, k2, k3⟩
    refine ⟨M', by simp [k1, h1], ?_, k3⟩
    intro x
    rw [k2 x, h2 x, List.mem_cons]

/-! ### One-color sets of plain numbers -/

/-- Every group of four from `P` has color `c`. -/
def MonoN (c : Bool) (P : Nat → Prop) : Prop :=
  ∀ a b d e, P a → P b → P d → P e → a ≠ b → a ≠ d → a ≠ e → b ≠ d → b ≠ e → d ≠ e → tau (crN a b d e) = c

theorem okOne_of_mono {c : Bool} {P : Nat → Prop} (h : MonoN c P) {y z a : Nat} (hy : P y) (hz : P z) (ha : P a)
    (hyz : y ≠ z) (hay : a ≠ y) (haz : a ≠ z) :
    ∀ S : List Nat, (∀ b, b ∈ S → P b ∧ a ≠ b ∧ b ≠ y ∧ b ≠ z) → okOne tau c y z a S = true := by
  intro S
  induction S with
  | nil => intro _; rfl
  | cons b r ih =>
    intro hS
    rcases hS b (List.Mem.head r) with ⟨h1, h2, h3, h4⟩
    simp only [okOne, Bool.and_eq_true, beq_iff_eq]
    exact ⟨h a b y z ha h1 hy hz h2 hay haz h3 h4 hyz, ih (fun b' hb' => hS b' (List.mem_cons_of_mem b hb'))⟩

theorem okPairs_of_mono {c : Bool} {P : Nat → Prop} (h : MonoN c P) {y z : Nat} (hy : P y) (hz : P z) (hyz : y ≠ z) :
    ∀ S : List Nat, S.Nodup → (∀ b, b ∈ S → P b ∧ b ≠ y ∧ b ≠ z) → okPairs tau c y z S = true := by
  intro S
  induction S with
  | nil => intro _ _; rfl
  | cons a r ih =>
    intro hn hS
    have hn' := List.nodup_cons.mp hn
    rcases hS a (List.Mem.head r) with ⟨h1, h2, h3⟩
    simp only [okPairs, Bool.and_eq_true]
    refine ⟨okOne_of_mono h hy hz h1 hyz h2 h3 r ?_, ih hn'.2 (fun b hb => hS b (List.mem_cons_of_mem a hb))⟩
    intro b hb
    rcases hS b (List.mem_cons_of_mem a hb) with ⟨k1, k2, k3⟩
    exact ⟨k1, fun e => hn'.1 (by rw [e]; exact hb), k2, k3⟩

theorem compat_of_mono {c : Bool} {P : Nat → Prop} (h : MonoN c P) :
    ∀ (L S : List Nat), L.Nodup → S.Nodup → (∀ a, a ∈ L → P a) → (∀ a, a ∈ S → P a) → (∀ a, a ∈ L → a ∉ S) → Compat tau c S L := by
  intro L
  induction L with
  | nil => intro S _ _ _ _ _; trivial
  | cons y r ih =>
    intro S hL hS hLP hSP hd
    have hL' := List.nodup_cons.mp hL
    have hyS := hd y (List.Mem.head r)
    refine ⟨?_, ih (y :: S) hL'.2 (List.nodup_cons.mpr ⟨hyS, hS⟩) (fun a ha => hLP a (List.mem_cons_of_mem y ha)) ?_ ?_⟩
    · intro z hz
      refine okPairs_of_mono h (hLP y (List.Mem.head r)) (hLP z (List.mem_cons_of_mem y hz)) (fun e => hL'.1 (by rw [e]; exact hz)) S hS ?_
      intro b hb
      exact ⟨hSP b hb, fun e => hyS (by rw [← e]; exact hb), fun e => hd z (List.mem_cons_of_mem y hz) (by rw [← e]; exact hb)⟩
    · intro a ha
      rcases List.mem_cons.mp ha with e | ha'
      · rw [e]; exact hLP y (List.Mem.head r)
      · exact hSP a ha'
    · intro a ha hm
      rcases List.mem_cons.mp hm with e | hm'
      · exact hL'.1 (by rw [← e]; exact ha)
      · exact hd a (List.mem_cons_of_mem y ha) hm'

theorem checkX_sound {c : Bool} {P : Nat → Prop} (h : MonoN c P) (hQ : P Q) (h0 : P 0) (h1 : P 1) {x : Nat} (hx : P x)
    (hx2 : 2 ≤ x) (hxQ : x < Q) (L : List Nat) (hL : L.Nodup) (hLP : ∀ a, a ∈ L → P a ∧ 2 ≤ a ∧ a < Q ∧ a ≠ x)
    (hchk : checkX tau c L.length x = true) : False := by
  have hQ2 : 2 < Q := by decide
  have e01 : (0 : Nat) ≠ 1 := by decide
  rcases exists_sorted L hL with ⟨M, m1, m2, m3⟩
  have hMP : ∀ a, a ∈ M → P a ∧ 2 ≤ a ∧ a < Q ∧ a ≠ x := fun a ha => hLP a ((m2 a).mp ha)
  have hMn : M.Nodup := m3.imp (fun h => Nat.ne_of_lt h)
  have hcx : tau (crN Q 0 1 x) = c :=
    h Q 0 1 x hQ h0 h1 hx (by omega) (by omega) (by omega) e01 (by omega) (by omega)
  simp only [checkX, hcx, beq_self_eq_true, ite_true] at hchk
  have hS : ([x, 1, 0, Q] : List Nat).Nodup := by
    simp only [List.nodup_cons, List.mem_cons, List.not_mem_nil, or_false, not_or, List.nodup_nil, and_true, not_false_eq_true]
    refine ⟨⟨?_, ?_, ?_⟩, ⟨?_, ?_⟩, ?_⟩ <;> omega
  have hSP : ∀ a, a ∈ ([x, 1, 0, Q] : List Nat) → P a := by
    intro a ha
    simp only [List.mem_cons, List.not_mem_nil, or_false] at ha
    rcases ha with e | e | e | e <;> rw [e] <;> assumption
  refine search_sound tau c L.length [x, 1, 0, Q] _ M hchk ?_ m1 (compat_of_mono h M _ hMn hS (fun a ha => (hMP a ha).1) hSP ?_)
  · refine sublist_of_sorted _ M (List.Pairwise.filter _ List.pairwise_lt_range) m3 ?_
    intro y hy
    rcases hMP y hy with ⟨p1, p2, p3, p4⟩
    refine List.mem_filter.mpr ⟨List.mem_range.mpr p3, ?_⟩
    have hy1 : tau (crN Q 0 1 y) = c := h Q 0 1 y hQ h0 h1 p1 (by omega) (by omega) (by omega) e01 (by omega) (by omega)
    have hy2 : okPairs tau c x y [1, 0, Q] = true := by
      refine okPairs_of_mono h hx p1 (Ne.symm p4) [1, 0, Q] (List.nodup_cons.mp hS).2 ?_
      intro b hb
      refine ⟨hSP b (List.mem_cons_of_mem x hb), ?_, ?_⟩ <;>
        (simp only [List.mem_cons, List.not_mem_nil, or_false] at hb; rcases hb with e | e | e <;> omega)
    simp only [hy1, hy2, Bool.and_eq_true, Nat.ble_eq, Bool.not_eq_true', beq_eq_false_iff_ne, beq_self_eq_true, and_true]
    exact ⟨p2, p4⟩
  · intro a ha hm
    rcases hMP a ha with ⟨_, p2, p3, p4⟩
    simp only [List.mem_cons, List.not_mem_nil, or_false] at hm
    rcases hm with e | e | e | e <;> omega

/-! ### Back to points of the projective line -/

def enc : V → Nat
  | none => Q
  | some x => x.val

theorem enc_inj {u v : V} (h : enc u = enc v) : u = v := by
  cases u with
  | none => cases v with
    | none => rfl
    | some y => have := y.isLt; simp only [enc] at h; omega
  | some x => cases v with
    | none => have := x.isLt; simp only [enc] at h; omega
    | some y => exact congrArg some (Fin.ext h)

theorem dN_some (a b : Fq) : dN a.val b.val = (fsub a b).val := by
  have h1 : (a.val == Q) = false := by have := a.isLt; exact beq_eq_false_iff_ne.mpr (by omega)
  have h2 : (b.val == Q) = false := by have := b.isLt; exact beq_eq_false_iff_ne.mpr (by omega)
  simp only [dN, h1, h2, Bool.or_false, Bool.false_eq_true, ite_false, fsub_eq_subN]

theorem dN_inf_left (b : Nat) : dN Q b = 1 := by simp [dN]
theorem dN_inf_right (a : Nat) : dN a Q = 1 := by simp [dN]

theorem color4_eq {a b c d : V} (hd : Distinct4 a b c d) : color4 a b c d = tau (crN (enc a) (enc b) (enc c) (enc d)) := by
  rcases hd with ⟨hab, hac, had, hbc, hbd, hcd⟩
  have m1 : ∀ x : Fq, (x.val * 1) % Q = x.val := fun x => by rw [Nat.mul_one, Nat.mod_eq_of_lt x.isLt]
  have m2 : ∀ x : Fq, (1 * x.val) % Q = x.val := fun x => by rw [Nat.one_mul, Nat.mod_eq_of_lt x.isLt]
  cases a with
  | none => cases b with
    | none => exact False.elim (hab rfl)
    | some vb => cases c with
      | none => exact False.elim (hac rfl)
      | some vc => cases d with
        | none => exact False.elim (had rfl)
        | some vd => simp only [color4, cr, enc, crN, dN_some, dN_inf_right, fdiv_eq_divN, m1, m2]
  | some va => cases b with
    | none => cases c with
      | none => exact False.elim (hbc rfl)
      | some vc => cases d with
        | none => exact False.elim (hbd rfl)
        | some vd => simp only [color4, cr, enc, crN, dN_some, dN_inf_right, fdiv_eq_divN, m1, m2]
    | some vb => cases c with
      | none => cases d with
        | none => exact False.elim (hcd rfl)
        | some vd => simp only [color4, cr, enc, crN, dN_some, dN_inf_left, fdiv_eq_divN, m1]
      | some vc => cases d with
        | none => simp only [color4, cr, enc, crN, dN_some, dN_inf_left, fdiv_eq_divN, m2]
        | some vd => simp only [color4, cr, enc, crN, dN_some, fdiv_eq_divN, fmul]

/-! ### Every fourth point can be carried to a class representative without disturbing {infinity, 0, 1} -/

def Three (u : V) : Prop := u = none ∨ u = some f0 ∨ u = some f1

/-- `h` carries {infinity, 0, 1} onto itself. -/
def Onto3 (h : PGLMap) : Prop := ∀ t, Three t → ∃ s, Three s ∧ h.fn s = t

theorem onto3_comp {g h : PGLMap} (hg : Onto3 g) (hh : Onto3 h) : Onto3 (g.comp h) := by
  intro t ht
  rcases hg t ht with ⟨s, hs, e⟩
  rcases hh s hs with ⟨r, hr, e'⟩
  exact ⟨r, hr, by simp only [PGLMap.comp, e', e]⟩

theorem onto3_id : Onto3 PGLMap.id := fun t ht => ⟨t, ht, rfl⟩

theorem onto3_recip : Onto3 PGLMap.mkRecip := by
  have hf1 : finv f1 = f1 := by decide
  intro t ht
  rcases ht with e | e | e
  · exact ⟨some f0, Or.inr (Or.inl rfl), by simp [PGLMap.mkRecip, recip, e]⟩
  · exact ⟨none, Or.inl rfl, by simp [PGLMap.mkRecip, recip, e]⟩
  · exact ⟨some f1, Or.inr (Or.inr rfl), by simp [PGLMap.mkRecip, recip, e, fone_ne_zero, hf1]⟩

theorem recip_some {x : Fq} (hx : x ≠ f0) : PGLMap.mkRecip.fn (some x) = some (finv x) := by
  simp [PGLMap.mkRecip, recip, hx]

theorem fneg_one_ne_zero : fneg f1 ≠ f0 := by decide

def oneMinus : PGLMap := (PGLMap.mkTrans f1).comp (PGLMap.mkScale (fneg f1) fneg_one_ne_zero)

theorem oneMinus_some (u : Fq) : oneMinus.fn (some u) = some (fsub f1 u) := by
  simp only [oneMinus, PGLMap.comp, PGLMap.mkTrans, PGLMap.mkScale, trans, scale]
  rw [fneg_mul, fone_mul, fadd_comm, ← fsub_eq_add_neg]

theorem onto3_oneMinus : Onto3 oneMinus := by
  intro t ht
  rcases ht with e | e | e
  · exact ⟨none, Or.inl rfl, by rw [e]; rfl⟩
  · exact ⟨some f1, Or.inr (Or.inr rfl), by rw [oneMinus_some, fsub_self, e]⟩
  · exact ⟨some f0, Or.inr (Or.inl rfl), by rw [oneMinus_some, fsub_zero, e]⟩

def inReps (k : Nat) : Bool := REPS.contains k

def s3Covered (k : Nat) : Bool :=
  if k < 2 then true
  else
    let k1 := invN k
    let k2 := subN 1 k
    let k3 := invN k2
    let k4 := subN 1 k1
    let k5 := invN k4
    inReps k || inReps k1 || inReps k2 || inReps k3 || inReps k4 || inReps k5

theorem all_s3_covered : ∀ k, k < Q → s3Covered k = true :=
  checkAll_true (n := Q) (p := s3Covered) (by decide +kernel)

theorem to_rep (x : Fq) (h0 : x ≠ f0) (h1 : x ≠ f1) :
    ∃ h : PGLMap, Onto3 h ∧ ∃ r : Fq, h.fn (some x) = some r ∧ r.val ∈ REPS := by
  have hx2 : ¬ x.val < 2 := by
    have e0 : x.val ≠ 0 := fun e => h0 (Fin.ext e)
    have e1 : x.val ≠ 1 := fun e => h1 (Fin.ext e)
    omega
  have hcov := all_s3_covered x.val x.isLt
  simp only [s3Covered, hx2, ite_false, Bool.or_eq_true, inReps, List.contains_eq_mem, decide_eq_true_eq] at hcov
  have vi : ∀ u : Fq, (finv u).val = invN u.val := fun u => by simp only [finv]; exact Nat.mod_eq_of_lt (invN_lt u)
  have vs : ∀ u : Fq, (fsub f1 u).val = subN 1 u.val := fun u => fsub_eq_subN f1 u
  have hi1 : finv x ≠ f1 := fun e => h1 (by
    have := finv_inv x h0; rw [e] at this; exact this.symm.trans (by decide))
  have s0 : ∀ u : Fq, u ≠ f1 → fsub f1 u ≠ f0 := fun u hu => fsub_ne_zero f1 u (Ne.symm hu)
  rcases hcov with (((((h | h) | h) | h) | h) | h)
  · exact ⟨PGLMap.id, onto3_id, x, rfl, h⟩
  · exact ⟨PGLMap.mkRecip, onto3_recip, finv x, recip_some h0, by rw [vi]; exact h⟩
  · exact ⟨oneMinus, onto3_oneMinus, fsub f1 x, oneMinus_some x, by rw [vs]; exact h⟩
  · refine ⟨PGLMap.mkRecip.comp oneMinus, onto3_comp onto3_recip onto3_oneMinus, finv (fsub f1 x), ?_, by rw [vi, vs]; exact h⟩
    show PGLMap.mkRecip.fn (oneMinus.fn (some x)) = _
    rw [oneMinus_some, recip_some (s0 x h1)]
  · refine ⟨oneMinus.comp PGLMap.mkRecip, onto3_comp onto3_oneMinus onto3_recip, fsub f1 (finv x), ?_, by rw [vs, vi]; exact h⟩
    show oneMinus.fn (PGLMap.mkRecip.fn (some x)) = _
    rw [recip_some h0, oneMinus_some]
  · refine ⟨PGLMap.mkRecip.comp (oneMinus.comp PGLMap.mkRecip), onto3_comp onto3_recip (onto3_comp onto3_oneMinus onto3_recip),
      finv (fsub f1 (finv x)), ?_, by rw [vi, vs, vi]; exact h⟩
    show PGLMap.mkRecip.fn (oneMinus.fn (PGLMap.mkRecip.fn (some x))) = _
    rw [recip_some h0, oneMinus_some, recip_some (s0 _ hi1)]

/-- If `checkX` passes for every class representative, no `4 + k` different points have every group of four in color `c`. -/
theorem no_one_color (c : Bool) (k : Nat) (hreps : ∀ r, r ∈ REPS → checkX tau c k r = true)
    (v : Fin (4 + k) → V) (hv : ∀ i j, v i = v j → i = j)
    (hmono : ∀ i j m n, Distinct4 (v i) (v j) (v m) (v n) → color4 (v i) (v j) (v m) (v n) = c) : False := by
  let i0 : Fin (4 + k) := ⟨0, by omega⟩
  let i1 : Fin (4 + k) := ⟨1, by omega⟩
  let i2 : Fin (4 + k) := ⟨2, by omega⟩
  let i3 : Fin (4 + k) := ⟨3, by omega⟩
  have ne : ∀ {i j : Fin (4 + k)}, i.val ≠ j.val → v i ≠ v j := fun h e => h (congrArg Fin.val (hv _ _ e))
  rcases pgl_normalize (v i0) (v i1) (v i2) (ne (show (0 : Nat) ≠ 1 by decide)) (ne (show (0 : Nat) ≠ 2 by decide)) (ne (show (1 : Nat) ≠ 2 by decide)) with ⟨g, g0, g1, g2⟩
  have hthree : ∀ s, Three s → ∃ i : Fin (4 + k), i.val < 3 ∧ g.fn (v i) = s := by
    intro s hs
    rcases hs with e | e | e
    · exact ⟨i0, (show (0 : Nat) < 3 by decide), by rw [g0, e]⟩
    · exact ⟨i1, (show (1 : Nat) < 3 by decide), by rw [g1, e]⟩
    · exact ⟨i2, (show (2 : Nat) < 3 by decide), by rw [g2, e]⟩
  have hnot3 : ∀ j : Fin (4 + k), 3 ≤ j.val → ¬ Three (g.fn (v j)) := by
    intro j hj ht
    rcases hthree _ ht with ⟨i, hi, e⟩
    have := congrArg Fin.val (hv _ _ (g.inj _ _ e)); omega
  have h3 := hnot3 i3 (Nat.le_refl 3)
  cases hx : g.fn (v i3) with
  | none => exact h3 (Or.inl hx)
  | some x =>
    have hx0 : x ≠ f0 := fun e => h3 (Or.inr (Or.inl (by rw [hx, e])))
    have hx1 : x ≠ f1 := fun e => h3 (Or.inr (Or.inr (by rw [hx, e])))
    rcases to_rep x hx0 hx1 with ⟨h, honto, r, hr, hrep⟩
    let u : Fin (4 + k) → V := fun i => h.fn (g.fn (v i))
    have hu : ∀ i j, u i = u j → i = j := fun i j e => hv _ _ (g.inj _ _ (h.inj _ _ e))
    have hu3 : u i3 = some r := by show h.fn (g.fn (v i3)) = _; rw [hx, hr]
    have hget : ∀ t, Three t → ∃ i : Fin (4 + k), i.val < 3 ∧ u i = t := by
      intro t ht
      rcases honto t ht with ⟨s, hs, e⟩
      rcases hthree s hs with ⟨i, hi, e'⟩
      exact ⟨i, hi, by show h.fn (g.fn (v i)) = t; rw [e', e]⟩
    have hun3 : ∀ j : Fin (4 + k), 3 ≤ j.val → ¬ Three (u j) := by
      intro j hj ht
      rcases hget _ ht with ⟨i, hi, e⟩
      have := congrArg Fin.val (hu _ _ e); omega
    have hbig : ∀ j : Fin (4 + k), 3 ≤ j.val → 2 ≤ enc (u j) ∧ enc (u j) < Q := by
      intro j hj
      have hn := hun3 j hj
      cases hc : u j with
      | none => exact absurd (Or.inl hc) hn
      | some y =>
        have e0 : y.val ≠ 0 := fun e => hn (Or.inr (Or.inl (by rw [hc]; exact congrArg some (Fin.ext e))))
        have e1 : y.val ≠ 1 := fun e => hn (Or.inr (Or.inr (by rw [hc]; exact congrArg some (Fin.ext e))))
        exact ⟨by simp only [enc]; omega, y.isLt⟩
    let P : Nat → Prop := fun a => ∃ i, enc (u i) = a
    have hP : MonoN c P := by
      rintro _ _ _ _ ⟨i, rfl⟩ ⟨j, rfl⟩ ⟨m, rfl⟩ ⟨n, rfl⟩ a1 a2 a3 a4 a5 a6
      have dv : ∀ {i j : Fin (4 + k)}, enc (u i) ≠ enc (u j) → v i ≠ v j := fun h' e => h' (by
        have := hv _ _ e; rw [this])
      have hd : Distinct4 (v i) (v j) (v m) (v n) := ⟨dv a1, dv a2, dv a3, dv a4, dv a5, dv a6⟩
      have hdg : Distinct4 (g.fn (v i)) (g.fn (v j)) (g.fn (v m)) (g.fn (v n)) :=
        ⟨fun e => hd.1 (g.inj _ _ e), fun e => hd.2.1 (g.inj _ _ e), fun e => hd.2.2.1 (g.inj _ _ e),
         fun e => hd.2.2.2.1 (g.inj _ _ e), fun e => hd.2.2.2.2.1 (g.inj _ _ e), fun e => hd.2.2.2.2.2 (g.inj _ _ e)⟩
      have hdu : Distinct4 (u i) (u j) (u m) (u n) :=
        ⟨fun e => hdg.1 (h.inj _ _ e), fun e => hdg.2.1 (h.inj _ _ e), fun e => hdg.2.2.1 (h.inj _ _ e),
         fun e => hdg.2.2.2.1 (h.inj _ _ e), fun e => hdg.2.2.2.2.1 (h.inj _ _ e), fun e => hdg.2.2.2.2.2 (h.inj _ _ e)⟩
      rw [← color4_eq hdu, ← hmono i j m n hd]
      simp only [color4]
      show tau (cr (h.fn (g.fn (v i))) (h.fn (g.fn (v j))) (h.fn (g.fn (v m))) (h.fn (g.fn (v n)))).val = _
      rw [h.pres_cr _ _ _ _ hdg, g.pres_cr _ _ _ _ hd]
    have pQ : P Q := by rcases hget none (Or.inl rfl) with ⟨i, _, e⟩; exact ⟨i, by rw [e]; rfl⟩
    have p0 : P 0 := by rcases hget (some f0) (Or.inr (Or.inl rfl)) with ⟨i, _, e⟩; exact ⟨i, by rw [e]; rfl⟩
    have p1 : P 1 := by rcases hget (some f1) (Or.inr (Or.inr rfl)) with ⟨i, _, e⟩; exact ⟨i, by rw [e]; rfl⟩
    have hr3 := hbig i3 (Nat.le_refl 3)
    have er : enc (u i3) = r.val := by rw [hu3]; rfl
    rw [er] at hr3
    let f : Fin k → Nat := fun j => enc (u ⟨4 + j.val, by omega⟩)
    have hlen : (List.ofFn f).length = k := List.length_ofFn
    refine checkX_sound hP pQ p0 p1 (x := r.val) ⟨i3, er⟩ hr3.1 hr3.2 (List.ofFn f) ?_ ?_ (by rw [hlen]; exact hreps _ hrep)
    · rw [List.nodup_iff_pairwise_ne, List.pairwise_iff_getElem]
      intro i j hi hj hij e
      simp only [List.getElem_ofFn, f] at e
      have := congrArg Fin.val (hu _ _ (enc_inj e))
      simp only at this; omega
    · intro a ha
      rcases List.mem_ofFn.mp ha with ⟨j, rfl⟩
      have hb := hbig ⟨4 + j.val, by omega⟩ (by simp only; omega)
      refine ⟨⟨_, rfl⟩, hb.1, hb.2, ?_⟩
      intro e
      have := congrArg Fin.val (hu _ _ (enc_inj (e.trans er.symm)))
      simp only [i3] at this; omega

end R574

end
