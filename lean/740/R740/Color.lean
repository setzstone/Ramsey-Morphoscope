module

public import R740.Search

@[expose] public section

/-! The coloring, and why it depends neither on the order of the four points nor on the map that moves them. -/

set_option exponentiation.threshold 12000

namespace R740

/-- the color that the table gives to the group 0, 1, `u`, `v` -/
def tt (u v : Nat) : Bool := Nat.beq (bit (row 0 u) v) 1

/-- the color of four different points out of 0..739, where 739 stands for infinity -/
noncomputable def colN (a b c d : Nat) : Bool :=
  if a = 739 ∨ b = 739 then tt (nrm c d a) (nrm c d b) else tt (nrm a b c) (nrm a b d)

structure Tables : Prop where
  same : ∀ u, 2 ≤ u → u < 739 → same u = true
  sym : ∀ k, k < 47 → sym k = true
  cover : ∀ x, 2 ≤ x → x < 739 → cover x = true

theorem bit_eq (m n : Nat) : bit m n = (m.testBit n).toNat := by
  rw [bit, land_one, Nat.toNat_testBit, ← Nat.shiftRight_eq_div_pow]; rfl

theorem ALL_eq : ALL = 2 ^ 740 - 1 := by decide +kernel

theorem land_mask (m k n : Nat) (h : n < k) : (Nat.land m (2 ^ k - 1)).testBit n = m.testBit n := by
  change (m &&& (2 ^ k - 1)).testBit n = _
  rw [Nat.testBit_and, Nat.testBit_two_pow_sub_one]; simp [h]

theorem shift_bit (m k n : Nat) : (Nat.shiftRight m k).testBit n = m.testBit (k + n) := Nat.testBit_shiftRight ..

theorem row_zero_bit (u v : Nat) (h : v < 740) : (row 0 u).testBit v = TT.testBit (740 * u + v) := by
  change (0 ^^^ _).testBit v = _
  rw [Nat.zero_xor, ALL_eq, land_mask _ _ _ h, shift_bit]

theorem tt_eq (u v : Nat) : tt u v = (row 0 u).testBit v := by
  rw [tt, bit_eq]; cases (row 0 u).testBit v <;> rfl

def sc (c : Bool) : Nat := bif c then 0 else ALL

theorem row_all_bit (u v : Nat) (h : v < 740) : (row ALL u).testBit v = !(row 0 u).testBit v := by
  change (ALL ^^^ _).testBit v = !(0 ^^^ _).testBit v
  rw [Nat.zero_xor, Nat.testBit_xor]
  have : ALL.testBit v = true := by rw [ALL_eq, Nat.testBit_two_pow_sub_one]; simp [h]
  rw [this, Bool.true_xor]

theorem row_bit {c : Bool} {u v : Nat} (h : v < 740) (e : tt u v = c) : bit (row (sc c) u) v = 1 := by
  rw [tt_eq] at e
  rw [bit_eq]
  cases c with
  | true => change ((row 0 u).testBit v).toNat = 1; rw [e]; rfl
  | false => change ((row ALL u).testBit v).toNat = 1; rw [row_all_bit _ _ h, e]; rfl

theorem tst_of {c : Bool} {a b x y : Nat} (h : nrm a b y < 740) (e : tt (nrm a b x) (nrm a b y) = c) :
    tst (sc c) a b x y = true := by rw [tst, row_bit h e]; rfl

theorem tt_symm (H : Tables) {u v : Nat} (hu : u < 740) (hv : v < 740) (h : u ≠ v) : tt u v = tt v u := by
  have h1 := H.sym (v / 16) (by omega)
  unfold sym at h1
  rw [force_eq] at h1
  have h2 := allB_true h1 u hu
  rw [force_eq] at h2
  have h3 := allB_true h2 (v % 16) (by omega)
  have ev : 16 * (v / 16) + v % 16 = v := Nat.div_add_mod v 16
  rw [ev, beq_false (Ne.symm h)] at h3
  have h4 := Nat.eq_of_beq_eq_true h3
  rw [bit_eq, bit_eq, land_mask _ _ _ (by omega), shift_bit] at h4
  rw [tt_eq, tt_eq, row_zero_bit v u hu, show 740 * v + u = 11840 * (v / 16) + (740 * (v % 16) + u) by omega]
  revert h4
  generalize (row 0 u).testBit v = p; generalize TT.testBit _ = r
  cases p <;> cases r <;> simp

theorem tt_same (H : Tables) {u v : Nat} (h2 : 2 ≤ u) (hu : u < 739) (hv2 : 2 ≤ v) (hv : v < 740) (h : v ≠ u) :
    tt u v = tt (nrm 0 u 1) (nrm 0 u v) ∧ tt u v = tt (nrm 1 u 0) (nrm 1 u v) := by
  have h1 := H.same u h2 hu
  unfold R740.same at h1
  simp only [force_eq] at h1
  have h3 := allB_true h1 v hv
  rw [Nat.ble_eq_true_of_le hv2, beq_false h] at h3
  change (bif _ then _ else false) = true at h3
  cases e : Nat.beq (bit (row 0 u) v) (bit (row 0 (nrm 0 u 1)) (nrm 0 u v)) with
  | false => rw [e] at h3; cases h3
  | true =>
    rw [e] at h3
    have e1 := Nat.eq_of_beq_eq_true e
    have e2 := Nat.eq_of_beq_eq_true h3
    exact ⟨by rw [tt, tt, e1], by rw [tt, tt, e2]⟩

/-! ### The maps on points -/

theorem nrm_fin {a b z : Nat} (ha : a < 739) (hb : b < 739) (hz : z < 739) :
    nrm a b z = (nf ⟨a, ha⟩ ⟨b, hb⟩ ⟨z, hz⟩).val := nrm_val ⟨a, ha⟩ ⟨b, hb⟩ ⟨z, hz⟩

theorem nrm_lt {a b z : Nat} (ha : a < 739) (hb : b < 739) (hz : z < 739) : nrm a b z < 739 := by
  rw [nrm_fin ha hb hz]; exact Fin.isLt _

theorem nrm_le {a b z : Nat} (ha : a < 739) (hb : b < 739) (hz : z ≤ 739) : nrm a b z ≤ 739 := by
  by_cases h : z = 739
  · subst h; exact Nat.le_refl _
  · exact Nat.le_of_lt (nrm_lt ha hb (by omega))

theorem nrm_inj {a b y z : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (hy : y ≤ 739) (hz : z ≤ 739)
    (h : nrm a b y = nrm a b z) : y = z := by
  by_cases ey : y = 739
  · by_cases ez : z = 739
    · omega
    · have h1 := nrm_lt ha hb (show z < 739 by omega)
      have h2 := nrm_inf a b
      rw [ey] at h; omega
  · by_cases ez : z = 739
    · have h1 := nrm_lt ha hb (show y < 739 by omega)
      have h2 := nrm_inf a b
      rw [ez] at h; omega
    · rw [nrm_fin ha hb (show y < 739 by omega), nrm_fin ha hb (show z < 739 by omega)] at h
      have h := Fin.ext h
      obtain ⟨k, e, hk, hn⟩ := nf_affine ⟨a, ha⟩ ⟨b, hb⟩ (fun e => hab (congrArg Fin.val e))
      rw [hn, hn] at h
      have h1 := mul_I k (S_ne hk)
      have : (⟨y, by omega⟩ : F) = ⟨z, by omega⟩ := by grind
      exact congrArg Fin.val this

theorem nrm_swap {a b z : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (hz : z ≤ 739) : nrm a b z = nrm b a z := by
  by_cases ez : z = 739
  · rw [ez, nrm_inf, nrm_inf]
  · rw [nrm_fin ha hb (show z < 739 by omega), nrm_fin hb ha (show z < 739 by omega),
      nf_comm _ _ _ (fun e => hab (congrArg Fin.val e))]

theorem nrm_map {a b p r z : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (hp : p < 739) (hr : r < 739) (hpr : p ≠ r)
    (hz : z ≤ 739) : nrm (nrm a b p) (nrm a b r) (nrm a b z) = nrm p r z := by
  by_cases ez : z = 739
  · rw [ez, nrm_inf a b, nrm_inf, nrm_inf]
  · have hz' : z < 739 := by omega
    rw [nrm_fin ha hb hp, nrm_fin ha hb hr, nrm_fin ha hb hz', nrm_fin hp hr hz']
    obtain ⟨k, e, hk, hn⟩ := nf_affine ⟨a, ha⟩ ⟨b, hb⟩ (fun e => hab (congrArg Fin.val e))
    rw [nrm_val, hn, hn, hn, nf_inv _ _ _ _ _ hk (fun e => hpr (congrArg Fin.val e))]

theorem nrm_ends {a b : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) :
    (nrm a b a = 0 ∧ nrm a b b = 1) ∨ (nrm a b a = 1 ∧ nrm a b b = 0) := by
  rw [nrm_fin ha hb ha, nrm_fin ha hb hb]
  have hd : (⟨b, hb⟩ : F) - ⟨a, ha⟩ ≠ 0 := by
    intro h; apply hab; have : (⟨a, ha⟩ : F) = ⟨b, hb⟩ := by grind
    exact congrArg Fin.val this
  have h1 := mul_I _ hd
  unfold nf
  cases S ((⟨b, hb⟩ : F) - ⟨a, ha⟩) with
  | true =>
    left; simp only [ite_true]
    refine ⟨congrArg Fin.val (show _ = (0 : F) from ?_), congrArg Fin.val (show _ = (1 : F) from h1)⟩
    grind
  | false =>
    right; rw [ite_eq_right (by decide), ite_eq_right (by decide)]
    refine ⟨congrArg Fin.val (show _ = (1 : F) from h1), congrArg Fin.val (show _ = (0 : F) from ?_)⟩
    grind

theorem nrm_ge {a b z : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (hz : z ≤ 739) (hza : z ≠ a) (hzb : z ≠ b) :
    2 ≤ nrm a b z := by
  have h1 : nrm a b z ≠ nrm a b a := fun h => hza (nrm_inj ha hb hab hz (by omega) h)
  have h2 : nrm a b z ≠ nrm a b b := fun h => hzb (nrm_inj ha hb hab hz (by omega) h)
  rcases nrm_ends ha hb hab with h | h <;> omega

/-! ### The color depends only on the four points -/

/-- the color when `a`, `b` are finite -/
noncomputable def fc (a b c d : Nat) : Bool := tt (nrm a b c) (nrm a b d)

theorem f12 {a b c d : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (hc : c ≤ 739) (hd : d ≤ 739) :
    fc a b c d = fc b a c d := by rw [fc, fc, nrm_swap ha hb hab hc, nrm_swap ha hb hab hd]

theorem f34 (H : Tables) {a b c d : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (hc : c ≤ 739) (hd : d ≤ 739)
    (hcd : c ≠ d) : fc a b c d = fc a b d c :=
  tt_symm H (Nat.lt_succ_of_le (nrm_le ha hb hc)) (Nat.lt_succ_of_le (nrm_le ha hb hd))
    (fun h => hcd (nrm_inj ha hb hab hc hd h))

theorem f23 (H : Tables) {a b c d : Nat} (ha : a < 739) (hb : b < 739) (hc : c < 739) (hd : d ≤ 739) (hab : a ≠ b)
    (hac : a ≠ c) (hbc : b ≠ c) (hda : d ≠ a) (hdb : d ≠ b) (hdc : d ≠ c) : fc a b c d = fc a c b d := by
  have h := tt_same H (nrm_ge ha hb hab (Nat.le_of_lt hc) hac.symm hbc.symm) (nrm_lt ha hb hc)
    (nrm_ge ha hb hab hd hda hdb) (Nat.lt_succ_of_le (nrm_le ha hb hd)) (fun h => hdc (nrm_inj ha hb hab hd (Nat.le_of_lt hc) h))
  have m1 := nrm_map ha hb hab ha hc hac (Nat.le_of_lt hb)
  have m2 := nrm_map ha hb hab ha hc hac hd
  unfold fc
  rw [← m1, ← m2]
  rcases nrm_ends ha hb hab with ⟨e1, e2⟩ | ⟨e1, e2⟩ <;> rw [e1, e2]
  · exact h.1
  · exact h.2

def D4 (a b c d : Nat) : Prop := a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d
def Pt (a : Nat) : Prop := a ≤ 739

theorem col_fin {a b c d : Nat} (ha : a < 739) (hb : b < 739) : colN a b c d = fc a b c d := by
  unfold colN; rw [ite_eq_right (by omega)]; rfl
theorem col_inf {a b c d : Nat} (h : a = 739 ∨ b = 739) : colN a b c d = fc c d a b := by
  unfold colN; rw [ite_eq_left h]; rfl

theorem col12 (H : Tables) {a b c d : Nat} (h : D4 a b c d) (ha : a ≤ 739) (hb : b ≤ 739) (hc : c ≤ 739) (hd : d ≤ 739) :
    colN b a c d = colN a b c d := by
  obtain ⟨h1, h2, h3, h4, h5, h6⟩ := h
  by_cases e : a = 739 ∨ b = 739
  · rw [col_inf e, col_inf (Or.symm e)]
    exact (f34 H (by omega) (by omega) h6 ha hb h1).symm
  · rw [col_fin (by omega) (by omega), col_fin (by omega) (by omega)]
    exact (f12 (by omega) (by omega) h1 hc hd).symm

theorem col34 (H : Tables) {a b c d : Nat} (h : D4 a b c d) (ha : a ≤ 739) (hb : b ≤ 739) (hc : c ≤ 739) (hd : d ≤ 739) :
    colN a b d c = colN a b c d := by
  obtain ⟨h1, h2, h3, h4, h5, h6⟩ := h
  by_cases e : a = 739 ∨ b = 739
  · rw [col_inf e, col_inf e]
    exact (f12 (by omega) (by omega) h6 ha hb).symm
  · rw [col_fin (by omega) (by omega), col_fin (by omega) (by omega)]
    exact (f34 H (by omega) (by omega) h1 hc hd h6).symm

theorem col23 (H : Tables) {a b c d : Nat} (h : D4 a b c d) (ha : a ≤ 739) (hb : b ≤ 739) (hc : c ≤ 739) (hd : d ≤ 739) :
    colN a c b d = colN a b c d := by
  obtain ⟨h1, h2, h3, h4, h5, h6⟩ := h
  by_cases ea : a = 739
  · rw [col_inf (Or.inl ea), col_inf (Or.inl ea)]
    have b' : b < 739 := by omega
    have c' : c < 739 := by omega
    have d' : d < 739 := by omega
    rw [f34 H c' d' h6 ha hb h1, f12 c' d' h6 hb ha, f23 H d' c' b' ha h6.symm h5.symm h4.symm h3 h2 h1,
      f12 d' b' h5.symm hc ha, f34 H b' d' h5 hc ha h2.symm]
  · by_cases eb : b = 739
    · have a' : a < 739 := by omega
      have c' : c < 739 := by omega
      have d' : d < 739 := by omega
      rw [col_inf (Or.inr eb), col_fin a' c', f23 H c' d' a' hb h6 h2.symm h3.symm h4 h5 h1.symm, f12 c' a' h2.symm hd hb,
        f34 H a' c' h2 hd hb h5.symm]
    · by_cases ec : c = 739
      · have a' : a < 739 := by omega
        have b' : b < 739 := by omega
        have d' : d < 739 := by omega
        rw [col_inf (Or.inr ec), col_fin a' b', f34 H a' b' h1 hc hd h6, f12 a' b' h1 hd hc,
          f23 H b' a' d' hc h1.symm h5 h3 h4.symm h2.symm h6]
      · rw [col_fin (by omega) (by omega), col_fin (by omega) (by omega)]
        exact (f23 H (by omega) (by omega) (by omega) hd h1 h2 h4 h3.symm h5.symm h6.symm).symm

theorem col_map {a b p r y z : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (h : D4 p r y z) (hp : p ≤ 739) (hr : r ≤ 739)
    (hy : y ≤ 739) (hz : z ≤ 739) : colN (nrm a b p) (nrm a b r) (nrm a b y) (nrm a b z) = colN p r y z := by
  obtain ⟨h1, h2, h3, h4, h5, h6⟩ := h
  have inf : ∀ x, x ≤ 739 → (nrm a b x = 739 ↔ x = 739) := by
    intro x hx
    constructor
    · intro h; by_cases e : x = 739
      · exact e
      · have := nrm_lt ha hb (show x < 739 by omega); omega
    · intro h; subst h; rfl
  by_cases e : p = 739 ∨ r = 739
  · have e' : nrm a b p = 739 ∨ nrm a b r = 739 := e.imp (inf p hp).mpr (inf r hr).mpr
    rw [col_inf e, col_inf e', fc, fc, nrm_map ha hb hab (by omega) (by omega) h6 hp, nrm_map ha hb hab (by omega) (by omega) h6 hr]
  · rw [col_fin (a := p) (by omega) (by omega), col_fin (nrm_lt ha hb (by omega)) (nrm_lt ha hb (by omega)), fc, fc,
      nrm_map ha hb hab (by omega) (by omega) h1 hy, nrm_map ha hb hab (by omega) (by omega) h1 hz]

end R740

end
