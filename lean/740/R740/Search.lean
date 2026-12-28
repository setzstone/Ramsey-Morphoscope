module

public import R740.Field

@[expose] public section

/-! What a `true` from the search means. -/

namespace R740

abbrev E := Nat × Nat × Nat

/-- the entries `ws` stand in the list, in that order -/
def Sub : List E → L → Prop
  | [], _ => True
  | _ :: _, .nil => False
  | w :: ws, .cons z a b t => (w = (z, a, b) ∧ Sub ws t) ∨ Sub (w :: ws) t

theorem sub_nil (l : L) : Sub [] l := by cases l <;> simp only [Sub]

theorem sub_cons {ws : List E} {z a b : Nat} {t : L} (h : Sub ws t) : Sub ws (.cons z a b t) := by
  cases ws with
  | nil => exact sub_nil _
  | cons w ws => exact Or.inr h

def pass (m0 m1 m2 : Nat) (w : E) : Prop := bit m0 w.1 = 1 ∧ bit m1 w.2.1 = 1 ∧ bit m2 w.2.2 = 1

theorem land_one (x : Nat) : Nat.land x 1 = x % 2 := Nat.and_one_is_mod x

theorem pass_beq {m0 m1 m2 z a b : Nat} (h : pass m0 m1 m2 (z, a, b)) :
    Nat.beq (Nat.land (Nat.land (Nat.shiftRight m0 z) (Nat.shiftRight m1 a)) (bit m2 b)) 1 = true := by
  obtain ⟨h0, h1, h2⟩ := h
  simp only [bit] at h0 h1 h2 ⊢
  rw [h2]
  have e : Nat.land (Nat.land (Nat.shiftRight m0 z) (Nat.shiftRight m1 a)) 1
      = Nat.land (Nat.shiftRight m0 z) (Nat.land (Nat.shiftRight m1 a) 1) := Nat.and_assoc ..
  rw [e, h1, h0]; rfl

theorem filt_sub {m0 m1 m2 : Nat} : ∀ {l : L} {ws : List E}, Sub ws l → (∀ w, w ∈ ws → pass m0 m1 m2 w) →
    Sub ws (filt m0 m1 m2 l) := by
  intro l; induction l with
  | nil => intro ws h _; cases ws with | nil => exact sub_nil _ | cons w ws => exact h.elim
  | cons z a b t ih =>
    intro ws h hp
    cases ws with
    | nil => exact sub_nil _
    | cons w ws =>
      change Sub (w :: ws) (bif _ then L.cons z a b (filt m0 m1 m2 t) else filt m0 m1 m2 t)
      cases h with
      | inl h =>
        obtain ⟨e, h⟩ := h
        rw [pass_beq (e ▸ hp w (List.mem_cons_self))]
        exact Or.inl ⟨e, ih h (fun v hv => hp v (List.mem_cons_of_mem _ hv))⟩
      | inr h =>
        have := ih h hp
        cases (Nat.beq (Nat.land (Nat.land (Nat.shiftRight m0 z) (Nat.shiftRight m1 a)) (bit m2 b)) 1) with
        | true => exact Or.inr this
        | false => exact this

theorem lvl_cons {s : Nat} {f : Nat → L → Bool} {z a b : Nat} {t : L} : lvl s f (.cons z a b t) =
    bif f z (filt (row s z) (row s a) (row s b) t) then lvl s f t else false := by
  change (force (row s z) fun m0 => force (row s a) fun m1 => force (row s b) fun m2 =>
    bif f z (filt m0 m1 m2 t) then lvl s f t else false) = _
  simp only [force_eq]

theorem lvl_sub {s : Nat} {f : Nat → L → Bool} : ∀ {l : L} {y a b : Nat} {ws : List E}, lvl s f l = true →
    Sub ((y, a, b) :: ws) l → ∃ t, Sub ws t ∧ f y (filt (row s y) (row s a) (row s b) t) = true := by
  intro l; induction l with
  | nil => intro y a b ws _ h; exact h.elim
  | cons z a' b' t ih =>
    intro y a b ws hl h
    have hl' := hl
    rw [lvl_cons] at hl'
    cases hf : f z (filt (row s z) (row s a') (row s b') t) with
    | false => rw [hf] at hl'; cases hl'
    | true =>
      rw [hf] at hl'
      cases h with
      | inl h =>
        obtain ⟨e, h⟩ := h
        cases e
        exact ⟨t, h, hf⟩
      | inr h => exact ih hl' h

theorem last_sub {s x y z : Nat} : ∀ {l : L} {w a b : Nat}, last s x y z l = true → Sub [(w, a, b)] l →
    tst s 0 z y w = true → tst s 1 z y w = true → tst s x z y w = true → False := by
  intro l; induction l with
  | nil => intro w a b _ h; exact h.elim
  | cons v a' b' t ih =>
    intro w a b hl h h0 h1 h2
    have hl' : (bif tst s 0 z y v then (bif tst s 1 z y v then (bif tst s x z y v then false else last s x y z t)
      else last s x y z t) else last s x y z t) = true := hl
    cases h with
    | inl h =>
      cases h.1
      rw [h0, h1, h2] at hl'; cases hl'
    | inr h =>
      refine ih ?_ h h0 h1 h2
      cases e0 : tst s 0 z y v <;> cases e1 : tst s 1 z y v <;> cases e2 : tst s x z y v <;> rw [e0, e1, e2] at hl' <;>
        first | exact hl' | cases hl'

/-- a point the search may add at class `i` -/
def fits (i x m n : Nat) : Prop :=
  2 ≤ n ∧ n ≠ x ∧ bit m n = 1 ∧ i ≤ cls n ∧ i ≤ cls (nrm 0 x n) ∧ i ≤ cls (nrm 1 x n)

noncomputable def ent (x n : Nat) : E := (n, nrm 0 x n, nrm 1 x n)

theorem start_succ {i x m n : Nat} : start i x m (n + 1) =
    bif Nat.ble 2 n then bif Nat.beq n x then start i x m n else bif Nat.beq (bit m n) 1 then
      bif Nat.ble i (cls n) then bif Nat.ble i (cls (nrm 0 x n)) then bif Nat.ble i (cls (nrm 1 x n)) then
        .cons n (nrm 0 x n) (nrm 1 x n) (start i x m n) else start i x m n else start i x m n else start i x m n
    else start i x m n else start i x m n := by
  change (bif Nat.ble 2 n then bif Nat.beq n x then start i x m n else bif Nat.beq (bit m n) 1 then
      force (nrm 0 x n) fun a => force (nrm 1 x n) fun b =>
      bif Nat.ble i (cls n) then bif Nat.ble i (cls a) then bif Nat.ble i (cls b) then .cons n a b (start i x m n)
        else start i x m n else start i x m n else start i x m n
    else start i x m n else start i x m n) = _
  simp only [force_eq]

theorem beq_false {a b : Nat} (h : a ≠ b) : Nat.beq a b = false := by
  cases e : Nat.beq a b with
  | false => rfl
  | true => exact (h (Nat.eq_of_beq_eq_true e)).elim

theorem start_keep {i x m n : Nat} {ws : List E} (h : Sub ws (start i x m n)) : Sub ws (start i x m (n + 1)) := by
  rw [start_succ]
  cases Nat.ble 2 n <;> cases Nat.beq n x <;> cases Nat.beq (bit m n) 1 <;> cases Nat.ble i (cls n) <;>
    cases Nat.ble i (cls (nrm 0 x n)) <;> cases Nat.ble i (cls (nrm 1 x n)) <;> first | exact h | exact sub_cons h

theorem start_le {i x m n k : Nat} {ws : List E} (hk : n ≤ k) (h : Sub ws (start i x m n)) : Sub ws (start i x m k) := by
  induction hk with
  | refl => exact h
  | step _ ih => exact start_keep ih

theorem start_add {i x m n k : Nat} {ws : List E} (hk : n < k) (hf : fits i x m n) (h : Sub ws (start i x m n)) :
    Sub (ent x n :: ws) (start i x m k) := by
  refine start_le (n := n + 1) hk ?_
  obtain ⟨h1, h2, h3, h4, h5, h6⟩ := hf
  rw [start_succ, Nat.ble_eq_true_of_le h1, beq_false h2, h3, Nat.ble_eq_true_of_le h4, Nat.ble_eq_true_of_le h5,
    Nat.ble_eq_true_of_le h6]
  exact Or.inl ⟨rfl, h⟩

/-- `chk` finds every three points that fit and match each other all the way through. -/
theorem chk_sound {s i : Nat} (h : chk s i = true) {y z w : Nat} (hy : y < 740) (hz : z < y) (hw : w < z)
    (fy : fits i (rep i) (row s (rep i)) y) (fz : fits i (rep i) (row s (rep i)) z) (fw : fits i (rep i) (row s (rep i)) w)
    (yz : pass (row s y) (row s (nrm 0 (rep i) y)) (row s (nrm 1 (rep i) y)) (ent (rep i) z))
    (yw : pass (row s y) (row s (nrm 0 (rep i) y)) (row s (nrm 1 (rep i) y)) (ent (rep i) w))
    (zw : pass (row s z) (row s (nrm 0 (rep i) z)) (row s (nrm 1 (rep i) z)) (ent (rep i) w))
    (t0 : tst s 0 z y w = true) (t1 : tst s 1 z y w = true) (t2 : tst s (rep i) z y w = true) : False := by
  unfold chk at h
  simp only [force_eq] at h
  have hs : Sub [ent (rep i) y, ent (rep i) z, ent (rep i) w] (start i (rep i) (row s (rep i)) 740) :=
    start_add hy fy (start_add hz fz (start_add hw fw (sub_nil _)))
  obtain ⟨t, ht, h⟩ := lvl_sub h hs
  have ht := filt_sub (m0 := row s y) (m1 := row s (nrm 0 (rep i) y)) (m2 := row s (nrm 1 (rep i) y)) ht
    (by intro v hv; rcases List.mem_cons.mp hv with e | hv
        · exact e ▸ yz
        · rcases List.mem_cons.mp hv with e | hv
          · exact e ▸ yw
          · cases hv)
  obtain ⟨t', ht', h⟩ := lvl_sub h ht
  have ht' := filt_sub (m0 := row s z) (m1 := row s (nrm 0 (rep i) z)) (m2 := row s (nrm 1 (rep i) z)) ht'
    (by intro v hv; rcases List.mem_cons.mp hv with e | hv
        · exact e ▸ zw
        · cases hv)
  exact last_sub h ht' t0 t1 t2

end R740

end
