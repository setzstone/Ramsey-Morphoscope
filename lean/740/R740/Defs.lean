module

public import R740.Data

@[expose] public section

namespace R740

inductive L | nil | cons (z a b : Nat) (t : L)

def bit (m n : Nat) : Nat := Nat.land (Nat.shiftRight m n) 1
noncomputable def force {β : Type} (n : Nat) (k : Nat → β) : β := Nat.rec (k 0) (fun m _ => k (Nat.succ m)) n
def inv (d : Nat) : Nat := Nat.land (Nat.shiftRight INV (10 * d)) 1023

noncomputable def nrm (a b z : Nat) : Nat :=
  bif Nat.beq z 739 then 739 else
  force ((b + 739 - a) % 739) fun d =>
  bif Nat.beq (bit SQ d) 1 then ((z + 739 - a) * inv d) % 739 else ((b + 739 - z) * inv d) % 739

def row (s u : Nat) : Nat := Nat.xor s (Nat.land (Nat.shiftRight TT (740 * u)) ALL)
def cls (x : Nat) : Nat := Nat.land (Nat.shiftRight CL (8 * x)) 255
def rep (i : Nat) : Nat := Nat.land (Nat.shiftRight RP (10 * i)) 1023

noncomputable def filt (m0 m1 m2 : Nat) (l : L) : L :=
  L.rec .nil (fun z a b _ ih =>
    bif Nat.beq (Nat.land (Nat.land (Nat.shiftRight m0 z) (Nat.shiftRight m1 a)) (bit m2 b)) 1 then .cons z a b ih else ih) l

noncomputable def tst (s a b c d : Nat) : Bool := Nat.beq (bit (row s (nrm a b c)) (nrm a b d)) 1

noncomputable def last (s x y z : Nat) (l : L) : Bool :=
  L.rec true (fun w _ _ _ ih =>
    bif tst s 0 z y w then (bif tst s 1 z y w then (bif tst s x z y w then false else ih) else ih) else ih) l

noncomputable def lvl (s : Nat) (f : Nat → L → Bool) (l : L) : Bool :=
  L.rec true (fun y a b t ih =>
    force (row s y) fun m0 => force (row s a) fun m1 => force (row s b) fun m2 =>
    bif f y (filt m0 m1 m2 t) then ih else false) l

noncomputable def start (i x m : Nat) (n : Nat) : L :=
  Nat.rec .nil (fun n ih =>
    bif Nat.ble 2 n then bif Nat.beq n x then ih else bif Nat.beq (bit m n) 1 then
      force (nrm 0 x n) fun a => force (nrm 1 x n) fun b =>
      bif Nat.ble i (cls n) then bif Nat.ble i (cls a) then bif Nat.ble i (cls b) then .cons n a b ih else ih else ih else ih
    else ih else ih) n

noncomputable def chk (s i : Nat) : Bool :=
  force (rep i) fun x => force (row s x) fun m =>
  lvl s (fun y l => lvl s (fun z l' => last s x y z l') l) (start i x m 740)

/-- both colors -/
noncomputable def both (i : Nat) : Bool := force i fun i => bif chk 0 i then chk ALL i else false

noncomputable def allB (n : Nat) (p : Nat → Bool) : Bool := Nat.rec true (fun k ih => bif p k then ih else false) n

/-- the table gives a group of four the same color when the first pair, 0 and 1, is replaced by 0 and `u` or by 1 and `u` -/
noncomputable def same (u : Nat) : Bool :=
  force (row 0 u) fun m => force (row 0 (nrm 0 u 1)) fun m0 => force (row 0 (nrm 1 u 0)) fun m1 =>
  allB 740 fun v => bif Nat.ble 2 v then bif Nat.beq v u then true else
    bif Nat.beq (bit m v) (bit m0 (nrm 0 u v)) then Nat.beq (bit m v) (bit m1 (nrm 1 u v)) else false else true

/-- the table is symmetric in rows 16 k to 16 k + 15 -/
noncomputable def sym (k : Nat) : Bool :=
  force (Nat.land (Nat.shiftRight TT (11840 * k)) (2 ^ 11840 - 1)) fun B => allB 740 fun u =>
  force (row 0 u) fun m => allB 16 fun j => bif Nat.beq (16 * k + j) u then true else Nat.beq (bit m (16 * k + j)) (bit B (740 * j + u))

/-- every point other than 0 and 1 belongs to a class, and one of three maps takes it to the point that stands for the class -/
noncomputable def cover (x : Nat) : Bool :=
  bif Nat.blt (cls x) 247 then bif Nat.beq (rep (cls x)) x then true else bif Nat.beq (rep (cls x)) (nrm 1 x 0) then true
    else Nat.beq (rep (cls x)) (nrm 0 x 1) else false

end R740

end
