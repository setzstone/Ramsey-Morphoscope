module

public import R740.Defs

@[expose] public section

/-! Arithmetic mod 739, and what sending two finite points to 0 and 1 does. -/

namespace R740

theorem force_eq {β : Type} (n : Nat) (k : Nat → β) : force n k = k n := by cases n <;> rfl

abbrev F := Fin 739

theorem allB_true {p : Nat → Bool} : ∀ {n : Nat}, allB n p = true → ∀ k, k < n → p k = true := by
  intro n; induction n with
  | zero => intro _ k hk; omega
  | succ n ih =>
    intro h k hk
    have h' : (bif p n then allB n p else false) = true := h
    cases hp : p n with
    | false => rw [hp] at h'; cases h'
    | true =>
      rw [hp] at h'
      by_cases e : k = n
      · rw [e]; exact hp
      · exact ih h' k (by omega)

def I (x : F) : F := ⟨inv x.val % 739, Nat.mod_lt _ (by decide)⟩
def S (x : F) : Bool := Nat.beq (bit SQ x.val) 1
def rt (x : F) : F := ⟨Nat.land (Nat.shiftRight RT (10 * x.val)) 1023 % 739, Nat.mod_lt _ (by decide)⟩

theorem forallF {p : F → Bool} (h : allB 739 (fun k => p (Fin.ofNat 739 k)) = true) (x : F) : p x = true := by
  have := allB_true h x.val x.isLt
  rwa [show Fin.ofNat 739 x.val = x from Fin.ext (Nat.mod_eq_of_lt x.isLt)] at this

theorem inv_lt (x : F) : inv x.val < 739 := by
  have := forallF (p := fun x => Nat.blt (inv x.val) 739) (by decide +kernel) x
  simpa using this
theorem I_val (x : F) : (I x).val = inv x.val := Nat.mod_eq_of_lt (inv_lt x)

theorem mul_I (x : F) (hx : x ≠ 0) : x * I x = 1 := by
  have := forallF (p := fun x => decide (x = 0 ∨ x * I x = 1)) (by decide +kernel) x
  simp only [decide_eq_true_eq] at this
  exact this.resolve_left hx
theorem S_zero : S 0 = false := by decide +kernel
theorem S_rt (x : F) (h : S x = true) : rt x * rt x = x := by
  have := forallF (p := fun x => decide (S x = false ∨ rt x * rt x = x)) (by decide +kernel) x
  simp only [decide_eq_true_eq] at this
  exact this.resolve_left (by simp [h])
theorem S_sq (x : F) (h : x ≠ 0) : S (x * x) = true := by
  have := forallF (p := fun x => decide (x = 0 ∨ S (x * x) = true)) (by decide +kernel) x
  simp only [decide_eq_true_eq] at this
  exact this.resolve_left h
theorem S_neg (x : F) (h : x ≠ 0) : S (-x) = !S x := by
  have := forallF (p := fun x => decide (x = 0 ∨ S (-x) = !S x)) (by decide +kernel) x
  simp only [decide_eq_true_eq] at this
  exact this.resolve_left h

theorem one_ne : (1 : F) ≠ 0 := by decide
theorem mul_ne {x y : F} (hx : x ≠ 0) (hy : y ≠ 0) : x * y ≠ 0 := by
  intro h
  have h1 := mul_I x hx; have h2 := mul_I y hy
  apply one_ne; grind
theorem S_ne {x : F} (h : S x = true) : x ≠ 0 := by intro e; rw [e, S_zero] at h; cases h

theorem S_mul (k x : F) (hk : S k = true) : S (k * x) = S x := by
  have pos : ∀ y : F, S y = true → S (k * y) = true := by
    intro y hy
    have h1 := S_rt k hk; have h2 := S_rt y hy
    have e : k * y = (rt k * rt y) * (rt k * rt y) := by grind
    rw [e]; apply S_sq
    apply mul_ne
    · intro h; rw [h] at h1; exact S_ne hk (by grind)
    · intro h; rw [h] at h2; exact S_ne hy (by grind)
  by_cases h0 : x = 0
  · subst h0; have : k * 0 = 0 := by grind
    rw [this]
  · cases hx : S x with
    | true => exact pos x hx
    | false =>
      have h1 : S (-x) = true := by rw [S_neg x h0, hx]; rfl
      have h2 := pos _ h1
      have e : k * -x = -(k * x) := by grind
      rw [e, S_neg _ (mul_ne (S_ne hk) h0)] at h2
      cases h : S (k * x) with
      | false => rfl
      | true => rw [h] at h2; cases h2

theorem I_mul (x y : F) (hx : x ≠ 0) (hy : y ≠ 0) : I (x * y) = I x * I y := by
  have h1 := mul_I x hx; have h2 := mul_I y hy; have h3 := mul_I _ (mul_ne hx hy)
  grind
theorem S_I (x : F) (hx : x ≠ 0) : S (I x) = S x := by
  have h1 := mul_I x hx
  have hI : I x ≠ 0 := by intro h; rw [h] at h1; exact one_ne (by grind)
  have e : I x = (I x * I x) * x := by grind
  rw [e, S_mul _ _ (S_sq _ hI)]

/-- `z` after the map of the group that sends `a`, `b` to 0, 1, or to 1, 0. -/
def nf (a b z : F) : F := if S (b - a) then (z - a) * I (b - a) else (b - z) * I (b - a)

theorem nf_affine (a b : F) (h : a ≠ b) : ∃ k e : F, S k = true ∧ ∀ z, nf a b z = k * (z - e) := by
  have hd : b - a ≠ 0 := by intro h'; exact h (by grind)
  cases hs : S (b - a) with
  | true => exact ⟨I (b - a), a, by rw [S_I _ hd, hs], fun z => by simp only [nf, hs, ite_true]; grind⟩
  | false =>
    refine ⟨-I (b - a), b, ?_, fun z => by simp only [nf, hs]; grind⟩
    have hI : I (b - a) ≠ 0 := by intro h'; have h1 := mul_I _ hd; rw [h'] at h1; exact one_ne (by grind)
    rw [S_neg _ hI, S_I _ hd, hs]; rfl

theorem nf_inv (k e p r z : F) (hk : S k = true) (h : p ≠ r) :
    nf (k * (p - e)) (k * (r - e)) (k * (z - e)) = nf p r z := by
  have hd : r - p ≠ 0 := by intro h'; exact h (by grind)
  have e1 : k * (r - e) - k * (p - e) = k * (r - p) := by grind
  have h1 := mul_I k (S_ne hk)
  unfold nf
  rw [e1, S_mul _ _ hk, I_mul _ _ (S_ne hk) hd]
  have c : ∀ x j : F, k * x * (I k * j) = x * j := by intro x j; grind
  have e2 : k * (z - e) - k * (p - e) = k * (z - p) := by grind
  have e3 : k * (r - e) - k * (z - e) = k * (r - z) := by grind
  rw [e2, e3, c, c]

theorem nf_comm (a b z : F) (h : a ≠ b) : nf a b z = nf b a z := by
  have hd : b - a ≠ 0 := by intro h'; exact h (by grind)
  have e : a - b = -(b - a) := by grind
  have hn : -(b - a) ≠ 0 := by intro h'; exact hd (by grind)
  have h1 := mul_I _ hd; have h2 := mul_I _ hn
  have e2 : I (-(b - a)) = -I (b - a) := by grind
  unfold nf
  rw [e, S_neg _ hd, e2]
  cases S (b - a) <;> simp <;> grind

theorem sub_mod (x y : F) (j : Nat) : ((x.val + 739 - y.val) * j) % 739 = ((x - y).val * j) % 739 := by
  have hx := x.isLt; have hy := y.isLt
  rw [Fin.val_sub, show 739 - y.val + x.val = x.val + 739 - y.val by omega, Nat.mod_mul_mod]

theorem nrm_val (a b z : F) : nrm a.val b.val z.val = (nf a b z).val := by
  have ha := a.isLt; have hb := b.isLt; have hz := z.isLt
  have hd : (b.val + 739 - a.val) % 739 = (b - a).val := by rw [Fin.val_sub]; congr 1; omega
  have hb' : Nat.beq z.val 739 = false := by
    cases h : Nat.beq z.val 739 with
    | false => rfl
    | true => have := Nat.eq_of_beq_eq_true h; omega
  unfold nrm
  rw [hb', force_eq, hd]
  change (bif S (b - a) then _ else _) = _
  unfold nf
  cases S (b - a) with
  | true => simp only [Bool.cond_true, ite_true]; rw [Fin.val_mul, I_val, sub_mod]
  | false => simp only [Bool.cond_false]; rw [ite_eq_right (by decide), Fin.val_mul, I_val, sub_mod]

theorem nrm_inf (a b : Nat) : nrm a b 739 = 739 := rfl

end R740

end
