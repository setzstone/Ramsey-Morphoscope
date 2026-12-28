module

public import R740.Color

@[expose] public section

/-! Any six points with one color would lead to six that the search finds. -/

namespace R740

/-- different points, with every group of four in color `c` -/
structure Mono (c : Bool) (l : List Nat) : Prop where
  nodup : l.Nodup
  pt : ∀ x, x ∈ l → x ≤ 739
  col : ∀ a b d e, a ∈ l → b ∈ l → d ∈ l → e ∈ l → D4 a b d e → colN a b d e = c

theorem Mono.map {c : Bool} {l : List Nat} (h : Mono c l) {a b : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) :
    Mono c (l.map (nrm a b)) := by
  refine ⟨?_, ?_, ?_⟩
  · refine List.pairwise_map.mpr (List.Pairwise.imp_of_mem ?_ h.nodup)
    intro x y hx hy hxy e
    exact hxy (nrm_inj ha hb hab (h.pt x hx) (h.pt y hy) e)
  · intro x hx
    obtain ⟨y, hy, rfl⟩ := List.mem_map.mp hx
    exact nrm_le ha hb (h.pt y hy)
  · intro p' r' y' z' hp hr hy hz hd
    obtain ⟨p, mp, rfl⟩ := List.mem_map.mp hp
    obtain ⟨r, mr, rfl⟩ := List.mem_map.mp hr
    obtain ⟨y, my, rfl⟩ := List.mem_map.mp hy
    obtain ⟨z, mz, rfl⟩ := List.mem_map.mp hz
    have dv : ∀ {x y : Nat}, nrm a b x ≠ nrm a b y → x ≠ y := fun h e => h (congrArg _ e)
    obtain ⟨h1, h2, h3, h4, h5, h6⟩ := hd
    have hd : D4 p r y z := ⟨dv h1, dv h2, dv h3, dv h4, dv h5, dv h6⟩
    rw [col_map ha hb hab hd (h.pt _ mp) (h.pt _ mr) (h.pt _ my) (h.pt _ mz)]
    exact h.col _ _ _ _ mp mr my mz hd

theorem nrm01 {z : Nat} (hz : z ≤ 739) : nrm 0 1 z = z := by
  have := allB_true (n := 740) (p := fun z => Nat.beq (nrm 0 1 z) z) (by decide +kernel) z (by omega)
  exact Nat.eq_of_beq_eq_true this

theorem cls_inf : cls 739 = 255 := by decide +kernel

/-- a list of six different numbers that holds three given ones has three more -/
theorem three_more {l : List Nat} (hl : l.length = 6) (hn : l.Nodup) (p r x : Nat) :
    ∃ y z w, y ∈ l ∧ z ∈ l ∧ w ∈ l ∧ z < y ∧ w < z ∧ (y ≠ p ∧ y ≠ r ∧ y ≠ x) ∧ (z ≠ p ∧ z ≠ r ∧ z ≠ x) ∧ (w ≠ p ∧ w ≠ r ∧ w ≠ x) := by
  have h1 : 3 ≤ (((l.erase p).erase r).erase x).length := by
    have e1 := List.length_erase (a := p) (l := l)
    have e2 := List.length_erase (a := r) (l := l.erase p)
    have e3 := List.length_erase (a := x) (l := (l.erase p).erase r)
    split at e1 <;> split at e2 <;> split at e3 <;> omega
  have hm : ∀ v, v ∈ ((l.erase p).erase r).erase x → v ∈ l ∧ v ≠ p ∧ v ≠ r ∧ v ≠ x := by
    intro v hv
    have n1 := hn.erase p
    have n2 := n1.erase r
    have a1 := (n2.mem_erase_iff).mp hv
    have a2 := (n1.mem_erase_iff).mp a1.2
    have a3 := (hn.mem_erase_iff).mp a2.2
    exact ⟨a3.2, a3.1, a2.1, a1.1⟩
  have hd := ((hn.erase p).erase r).erase x
  generalize ((l.erase p).erase r).erase x = m at h1 hm hd
  match m, h1, hm, hd with
  | [], h1, _, _ => simp at h1
  | [_], h1, _, _ => simp at h1
  | [_, _], h1, _, _ => simp at h1
  | a :: b :: c :: t, _, hm, hd =>
    have ha := hm a (by simp)
    have hb := hm b (by simp)
    have hc := hm c (by simp)
    simp only [List.nodup_cons, List.mem_cons, not_or] at hd
    have hab : a ≠ b := hd.1.1
    have hac : a ≠ c := hd.1.2.1
    have hbc : b ≠ c := hd.2.1.1
    rcases Nat.lt_or_gt_of_ne hab with h1 | h1 <;> rcases Nat.lt_or_gt_of_ne hac with h2 | h2 <;>
      rcases Nat.lt_or_gt_of_ne hbc with h3 | h3 <;> first
      | exact ⟨a, b, c, ha.1, hb.1, hc.1, h1, h3, ha.2, hb.2, hc.2⟩
      | exact ⟨a, c, b, ha.1, hc.1, hb.1, h2, h3, ha.2, hc.2, hb.2⟩
      | exact ⟨b, a, c, hb.1, ha.1, hc.1, h1, h2, hb.2, ha.2, hc.2⟩
      | exact ⟨b, c, a, hb.1, hc.1, ha.1, h3, h2, hb.2, hc.2, ha.2⟩
      | exact ⟨c, a, b, hc.1, ha.1, hb.1, h2, h1, hc.2, ha.2, hb.2⟩
      | exact ⟨c, b, a, hc.1, hb.1, ha.1, h3, h1, hc.2, hb.2, ha.2⟩
      | omega

/-- no six points of one color hold three finite points of class `i` -/
def Clear (i : Nat) : Prop := ∀ (c : Bool) (l : List Nat), Mono c l → l.length = 6 → ∀ a b e, a ∈ l → b ∈ l → e ∈ l →
  a < 739 → b < 739 → e < 739 → a ≠ b → e ≠ a → e ≠ b → cls (nrm a b e) = i → False

theorem at_rep {c : Bool} {l : List Nat} {i : Nat} (hi : i < 247) (hch : chk (sc c) i = true) (ih : ∀ j, j < i → Clear j)
    (hm : Mono c l) (hl : l.length = 6) (h0 : 0 ∈ l) (h1 : 1 ∈ l) (hx : rep i ∈ l) (x2 : 2 ≤ rep i) (xl : rep i < 739) : False := by
  obtain ⟨y, z, w, my, mz, mw, zy, wz, ny, nz, nw⟩ := three_more hl hm.nodup 0 1 (rep i)
  have ly := hm.pt y my
  generalize hxe : rep i = x at *
  have fit : ∀ v, v ∈ l → (v ≠ 0 ∧ v ≠ 1 ∧ v ≠ x) → fits i x (row (sc c) x) v := by
    intro v mv ⟨v0, v1, vx⟩
    have lv := hm.pt v mv
    have col : tt x v = c := by
      have := hm.col 0 1 x v h0 h1 hx mv ⟨by omega, by omega, by omega, by omega, by omega, by omega⟩
      rwa [col_fin (by omega) (by omega), fc, nrm01 (by omega), nrm01 lv] at this
    have low : ∀ a b, a ∈ l → b ∈ l → a < 739 → b < 739 → a ≠ b → v ≠ a → v ≠ b → i ≤ cls (nrm a b v) := by
      intro a b ma mb la lb hab va vb
      by_cases e : v = 739
      · rw [e, nrm_inf, cls_inf]
        omega
      · exact Nat.le_of_not_lt (fun h => ih _ h c l hm hl a b v ma mb mv la lb (by omega) hab va vb rfl)
    refine ⟨by omega, vx, row_bit (by omega) col, ?_, low 0 x h0 hx (by omega) xl (by omega) v0 vx, low 1 x h1 hx (by omega) xl (by omega) v1 vx⟩
    have := low 0 1 h0 h1 (by omega) (by omega) (by omega) v0 v1
    rwa [nrm01 lv] at this
  have ps : ∀ u v, u ∈ l → v ∈ l → v < u → (u ≠ 0 ∧ u ≠ 1 ∧ u ≠ x) → (v ≠ 0 ∧ v ≠ 1 ∧ v ≠ x) →
      pass (row (sc c) u) (row (sc c) (nrm 0 x u)) (row (sc c) (nrm 1 x u)) (ent x v) := by
    intro u v mu mv hvu ⟨u0, u1, ux⟩ ⟨v0, v1, vx⟩
    have lu := hm.pt u mu
    have lv := hm.pt v mv
    have c1 := hm.col 0 1 u v h0 h1 mu mv ⟨by omega, by omega, by omega, by omega, by omega, by omega⟩
    have c2 := hm.col 0 x u v h0 hx mu mv ⟨by omega, by omega, by omega, by omega, by omega, by omega⟩
    have c3 := hm.col 1 x u v h1 hx mu mv ⟨by omega, by omega, by omega, by omega, by omega, by omega⟩
    rw [col_fin (by omega) (by omega), fc] at c1 c2 c3
    rw [nrm01 lu, nrm01 lv] at c1
    exact ⟨row_bit (show v < 740 by omega) c1, row_bit (Nat.lt_succ_of_le (nrm_le (by omega) xl lv)) c2,
      row_bit (Nat.lt_succ_of_le (nrm_le (by omega) xl lv)) c3⟩
  have ts : ∀ a, a ∈ l → a < 739 → y ≠ a → z ≠ a → w ≠ a → tst (sc c) a z y w = true := by
    intro a ma la ya za wa
    have c1 := hm.col a z y w ma mz my mw ⟨by omega, by omega, by omega, by omega, by omega, by omega⟩
    rw [col_fin la (by omega)] at c1
    exact tst_of (Nat.lt_succ_of_le (nrm_le la (by omega) (by omega))) c1
  subst hxe
  exact chk_sound hch (by omega) zy wz (fit y my ny) (fit z mz nz) (fit w mw nw) (ps y z my mz zy ny nz)
    (ps y w my mw (by omega) ny nw) (ps z w mz mw wz nz nw) (ts 0 h0 (by omega) ny.1 nz.1 nw.1)
    (ts 1 h1 (by omega) ny.2.1 nz.2.1 nw.2.1) (ts _ hx xl ny.2.2 nz.2.2 nw.2.2)

theorem cover_cases (H : Tables) {x : Nat} (h2 : 2 ≤ x) (hx : x < 739) :
    cls x < 247 ∧ (rep (cls x) = x ∨ rep (cls x) = nrm 1 x 0 ∨ rep (cls x) = nrm 0 x 1) := by
  have h := H.cover x h2 hx
  unfold cover at h
  cases e : Nat.blt (cls x) 247 with
  | false => rw [e] at h; cases h
  | true =>
    refine ⟨Nat.le_of_ble_eq_true e, ?_⟩
    rw [e] at h
    cases e1 : Nat.beq (rep (cls x)) x with
    | true => exact Or.inl (Nat.eq_of_beq_eq_true e1)
    | false =>
      cases e2 : Nat.beq (rep (cls x)) (nrm 1 x 0) with
      | true => exact Or.inr (Or.inl (Nat.eq_of_beq_eq_true e2))
      | false => rw [e1, e2] at h; exact Or.inr (Or.inr (Nat.eq_of_beq_eq_true h))

theorem mem01 {l : List Nat} {a b : Nat} (ha : a < 739) (hb : b < 739) (hab : a ≠ b) (ma : a ∈ l) (mb : b ∈ l) :
    0 ∈ l.map (nrm a b) ∧ 1 ∈ l.map (nrm a b) := by
  have m1 := List.mem_map_of_mem (f := nrm a b) ma
  have m2 := List.mem_map_of_mem (f := nrm a b) mb
  rcases nrm_ends ha hb hab with ⟨e1, e2⟩ | ⟨e1, e2⟩ <;> rw [e1] at m1 <;> rw [e2] at m2
  · exact ⟨m1, m2⟩
  · exact ⟨m2, m1⟩

theorem all_clear (H : Tables) (hb : ∀ i, i < 247 → both i = true) : ∀ i, Clear i := by
  intro i
  induction i using Nat.strongRecOn with
  | ind i ih =>
    intro c l hm hl a b e ma mb me la lb le hab hea heb hc
    have hch : ∀ i, i < 247 → chk (sc c) i = true := by
      intro i hi
      have h := hb i hi
      unfold both at h
      rw [force_eq] at h
      cases h0 : chk 0 i with
      | false => rw [h0] at h; cases h
      | true =>
        rw [h0] at h
        cases c with
        | true => exact h0
        | false => exact h
    have hm1 := hm.map la lb hab
    have hl1 : (l.map (nrm a b)).length = 6 := by rw [List.length_map]; exact hl
    obtain ⟨h0, h1⟩ := mem01 la lb hab ma mb
    have hx := List.mem_map_of_mem (f := nrm a b) me
    have x2 := nrm_ge la lb hab (Nat.le_of_lt le) hea heb
    have xl := nrm_lt la lb le
    generalize nrm a b e = x at *
    generalize l.map (nrm a b) = l1 at *
    obtain ⟨hi, hr⟩ := cover_cases H x2 xl
    subst hc
    rcases hr with hr | hr | hr
    · exact at_rep hi (hch _ hi) ih hm1 hl1 h0 h1 (by rw [hr]; exact hx) (by omega) (by omega)
    · have hm2 := hm1.map (a := 1) (b := x) (by omega) xl (by omega)
      obtain ⟨g0, g1⟩ := mem01 (a := 1) (by omega) xl (by omega) h1 hx
      have gx := List.mem_map_of_mem (f := nrm 1 x) h0
      refine at_rep hi (hch _ hi) ih hm2 (by rw [List.length_map]; exact hl1) g0 g1 (by rw [hr]; exact gx) ?_ ?_ <;> rw [hr]
      · exact nrm_ge (by omega) xl (by omega) (by omega) (by omega) (by omega)
      · exact nrm_lt (by omega) xl (by omega)
    · have hm2 := hm1.map (a := 0) (b := x) (by omega) xl (by omega)
      obtain ⟨g0, g1⟩ := mem01 (a := 0) (by omega) xl (by omega) h0 hx
      have gx := List.mem_map_of_mem (f := nrm 0 x) h1
      refine at_rep hi (hch _ hi) ih hm2 (by rw [List.length_map]; exact hl1) g0 g1 (by rw [hr]; exact gx) ?_ ?_ <;> rw [hr]
      · exact nrm_ge (by omega) xl (by omega) (by omega) (by omega) (by omega)
      · exact nrm_lt (by omega) xl (by omega)

/-- No six different points out of 0..739 have every group of four in one color. -/
theorem no_six (H : Tables) (hb : ∀ i, i < 247 → both i = true) (c : Bool) (v : Fin 6 → Nat) (hv : ∀ i, v i ≤ 739)
    (hi : ∀ i j, v i = v j → i = j)
    (h : ∀ i j m n : Fin 6, D4 (v i) (v j) (v m) (v n) → colN (v i) (v j) (v m) (v n) = c) : False := by
  have ne : ∀ i j, i ≠ j → v i ≠ v j := fun i j h e => h (hi i j e)
  have hm : Mono c (List.ofFn v) := by
    refine ⟨?_, ?_, ?_⟩
    · refine List.pairwise_iff_getElem.mpr ?_
      intro i j hi hj hij
      rw [List.getElem_ofFn, List.getElem_ofFn]
      exact ne _ _ (fun e => by have := congrArg Fin.val e; simp only at this; omega)
    · intro x hx; obtain ⟨i, rfl⟩ := List.mem_ofFn.mp hx; exact hv i
    · intro a b d e ha hb hd he
      obtain ⟨i, rfl⟩ := List.mem_ofFn.mp ha
      obtain ⟨j, rfl⟩ := List.mem_ofFn.mp hb
      obtain ⟨m, rfl⟩ := List.mem_ofFn.mp hd
      obtain ⟨n, rfl⟩ := List.mem_ofFn.mp he
      exact h i j m n
  have mem : ∀ i, v i ∈ List.ofFn v := fun i => List.mem_ofFn.mpr ⟨i, rfl⟩
  have fin : ∀ i j k : Fin 6, i ≠ j → k ≠ i → k ≠ j → v i < 739 → v j < 739 → v k < 739 → False := fun i j k h1 h2 h3 l1 l2 l3 =>
    all_clear H hb _ c _ hm (List.length_ofFn) _ _ _ (mem i) (mem j) (mem k) l1 l2 l3 (ne _ _ h1) (ne _ _ h2) (ne _ _ h3) rfl
  have lt : ∀ i j, i ≠ j → v i = 739 → v j < 739 := by
    intro i j h e; have := ne i j h; have := hv j; omega
  by_cases e0 : v 0 = 739
  · exact fin 3 4 5 (by decide) (by decide) (by decide) (lt 0 3 (by decide) e0) (lt 0 4 (by decide) e0) (lt 0 5 (by decide) e0)
  · by_cases e1 : v 1 = 739
    · exact fin 3 4 5 (by decide) (by decide) (by decide) (lt 1 3 (by decide) e1) (lt 1 4 (by decide) e1) (lt 1 5 (by decide) e1)
    · by_cases e2 : v 2 = 739
      · exact fin 3 4 5 (by decide) (by decide) (by decide) (lt 2 3 (by decide) e2) (lt 2 4 (by decide) e2) (lt 2 5 (by decide) e2)
      · have h0 := hv 0; have h1 := hv 1; have h2 := hv 2
        exact fin 0 1 2 (by decide) (by decide) (by decide) (by omega) (by omega) (by omega)

end R740

end
