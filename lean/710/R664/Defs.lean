module

/-
Adapted from Matt Van Horn's Lean 4 proof of R_4(6, 6) >= 685 (github.com/mvanhorn/hypergraph-ramsey-lean4,
doi:10.5281/zenodo.24918814), used under the Apache License 2.0. Changed on December 26, 2026: the prime is 709 instead
of 683, the color table, inverse table and class list are those of answer_710.txt, the namespace is R664,
and the R_5(6, 6) half of the original is left out. The field algebra and the soundness argument are Van Horn's.
-/

@[expose] public section

/-!
Core definitions for the formal proof of R_4(6, 6) >= 711 via PGL(2, 709) on P^1(F_709).
Zero external dependencies; pure Lean 4 core kernel.
-/

namespace R664

def Q : Nat := 709
def TAU_MASK : Nat := 505882434546269444867772537170945754332997107374764260407695132608062878954613210659858303576545183234407058413419814149626660080641512576383183198676672328153464927163059121182980806509847735712479523294523007024
def TAU_MASK_BAD : Nat := 1852477225342653062721465947188258692713884096897496768439255043793658310454665901120956936863607826748514771832557149566448006282957216032126009270043207210737961789814801319852081560042092591927630119760852787252
def INV_PACKED : Nat := 13887200406673523225939879275966122849841901445992618496312793280802927286785440305728957527029939966430786533281652504284218824046214441503588844469016932755568645821140604905957580811297143127645185270616814890447466362529683681829738567099509265112465223321880635488228080723082951137990703247252840778536344960653710809286095164062561888265942033544083805316309632552380489990421095847231898675576322929704643105931721684334002529081264490501082808250094734856912678758583111211679542462500764672136760236965140871269610435033143440556427221830892708005902238708390688978193367810459427901280270383589747898782385307241107052888076387237858021927287784630149756570163073604736145920998678784943477998911461352056823105426451318502550057467652987981015451342892147921103424429282911462662474876413145644585584214584578091833529841057467241695078474785113571871637182075478336449925921016598218879040337853254601344490776566867114031073028041444507025867123294121191736750726057421411778436329753234895776383699297550797010307935820362978762070714322107216454365311861378192788215846661422814105109353413984367341759652223762110462817949433074119437301446627636830011113488573284830831380283440125095889620393652503708999813108382938547724193047209881146072371431109072878613504243196303774832372463663433692722450639119126216270308668133969283627542704859072098586697245841879650953265006130448598415100345614758452369280632899331665138244265390495201871306299162783971745176759201618467405098228860392531319635904932282357141556273631844720971266771972163270780250055882899890072768035601269139536978328928477993204599865779423098014345283408082664434280015682150104963470092833059505295221772525316621350023671271524305632744124652112982605216436144001496768438225183401152862399266446314620661559358826594851843320885683581091388418870773937119335757319774695292569840905965327355678755115553004357208761762333085235172662977234805695188703680295150380618970025328644483270648530323988506061800610847157566058198808863593597343150702974212431569232017958442503753079225854647716867591278966714032337605951868051212672854196749312

abbrev Fq := Fin Q
abbrev V := Option Fq

def f0 : Fq := ⟨0, by decide⟩
def f1 : Fq := ⟨1, by decide⟩

@[inline] def tau (k : Nat) : Bool := ((TAU_MASK >>> k) &&& 1) == 1
@[inline] def tauBad (k : Nat) : Bool := ((TAU_MASK_BAD >>> k) &&& 1) == 1
@[inline] def invN (k : Nat) : Nat := (INV_PACKED >>> (10 * k)) &&& 1023
@[inline] def subN (a b : Nat) : Nat := if a >= b then a - b else a + Q - b
@[inline] def divN (a b : Nat) : Nat := (a * invN b) % Q

def fadd (a b : Fq) : Fq := ⟨(a.val + b.val) % Q, Nat.mod_lt _ (by decide)⟩
def fneg (a : Fq) : Fq := ⟨(Q - a.val) % Q, Nat.mod_lt _ (by decide)⟩
def fsub (a b : Fq) : Fq := ⟨(a.val + Q - b.val) % Q, Nat.mod_lt _ (by decide)⟩
def fmul (a b : Fq) : Fq := ⟨(a.val * b.val) % Q, Nat.mod_lt _ (by decide)⟩
def finv (a : Fq) : Fq := ⟨invN a.val % Q, Nat.mod_lt _ (by decide)⟩
def fdiv (a b : Fq) : Fq := fmul a (finv b)

/-- Cross-ratio of 4 points on P^1(F_Q) = Option (Fin Q), returning value in 0..Q-1.
    For distinct (a, b, c, d), cr(a, b, c, d) = ((d - b)(c - a)) / ((d - a)(c - b)) with standard
    projective limits when one point is none (infinity). -/
def cr (a b c d : V) : Fq :=
  match a, b, c, d with
  | none, some vb, some vc, some vd => fdiv (fsub vd vb) (fsub vc vb)
  | some va, none, some vc, some vd => fdiv (fsub vc va) (fsub vd va)
  | some va, some vb, none, some vd => fdiv (fsub vd vb) (fsub vd va)
  | some va, some vb, some vc, none => fdiv (fsub vc va) (fsub vc vb)
  | some va, some vb, some vc, some vd =>
      fdiv (fmul (fsub vd vb) (fsub vc va)) (fmul (fsub vd va) (fsub vc vb))
  | _, _, _, _ => f0

/-- The explicit 2-coloring of 4-tuples of vertices in V = P^1(F_Q). -/
def color4 (a b c d : V) : Bool := tau (cr a b c d).val

def Distinct4 (a b c d : V) : Prop :=
  a ≠ b ∧ a ≠ c ∧ a ≠ d ∧ b ≠ c ∧ b ≠ d ∧ c ≠ d

def PairwiseDistinct6 (v1 v2 v3 v4 v5 v6 : V) : Prop :=
  v1 ≠ v2 ∧ v1 ≠ v3 ∧ v1 ≠ v4 ∧ v1 ≠ v5 ∧ v1 ≠ v6 ∧
  v2 ≠ v3 ∧ v2 ≠ v4 ∧ v2 ≠ v5 ∧ v2 ≠ v6 ∧
  v3 ≠ v4 ∧ v3 ≠ v5 ∧ v3 ≠ v6 ∧
  v4 ≠ v5 ∧ v4 ≠ v6 ∧
  v5 ≠ v6

/-- All 15 4-element subsets of {v1, v2, v3, v4, v5, v6} receive the same color c. -/
def AllSameColor6 (col : V → V → V → V → Bool) (v1 v2 v3 v4 v5 v6 : V) : Prop :=
  ∃ c : Bool,
    col v1 v2 v3 v4 = c ∧ col v1 v2 v3 v5 = c ∧ col v1 v2 v3 v6 = c ∧
    col v1 v2 v4 v5 = c ∧ col v1 v2 v4 v6 = c ∧ col v1 v2 v5 v6 = c ∧
    col v1 v3 v4 v5 = c ∧ col v1 v3 v4 v6 = c ∧ col v1 v3 v5 v6 = c ∧
    col v1 v4 v5 v6 = c ∧ col v2 v3 v4 v5 = c ∧ col v2 v3 v4 v6 = c ∧
    col v2 v3 v5 v6 = c ∧ col v2 v4 v5 v6 = c ∧ col v3 v4 v5 v6 = c

/-- Fast kernel-executable verifier for a fixed anchor x in 2..Q-1. -/
def checkPair (t : Nat → Bool) (x : Nat) (c : Bool) (y z : Nat) : Bool :=
  let c6 := t (divN y z)
  if c6 != c then true else
  let c9 := t (divN (subN y 1) (subN z 1))
  if c9 != c then true else
  let c12 := t (divN ((y * subN z 1) % Q) ((subN y 1 * z) % Q))
  if c12 != c then true else
  let c13 := t (divN (subN z x) (subN y x))
  if c13 != c then true else
  let c14 := t (divN ((y * subN z x) % Q) ((subN y x * z) % Q))
  if c14 != c then true else
  let c15 := t (divN ((subN y 1 * subN z x) % Q) ((subN y x * subN z 1) % Q))
  c15 != c

def checkYList (t : Nat → Bool) (x : Nat) (c : Bool) : List Nat → Bool
  | [] => true
  | y :: ys =>
    let rec go (zs : List Nat) : Bool :=
      match zs with
      | [] => true
      | z :: rest => if checkPair t x c y z then go rest else false
    if go ys then checkYList t x c ys else false

def filterY (t : Nat → Bool) (x : Nat) (c : Bool) (y : Nat) (acc : List Nat) : List Nat :=
  match y with
  | 0 => acc
  | y' + 1 =>
    if y' < 2 then acc
    else if y' == x then filterY t x c y' acc
    else
      let ok := t y' == c &&
                t (divN x y') == c &&
                t (divN (subN x 1) (subN y' 1)) == c &&
                t (divN ((x * subN y' 1) % Q) ((subN x 1 * y') % Q)) == c
      filterY t x c y' (if ok then y' :: acc else acc)

def checkX (t : Nat → Bool) (x : Nat) : Bool :=
  let c := t x
  let ys := filterY t x c Q []
  checkYList t x c ys

def REPS : List Nat := [2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31, 32, 33, 34, 35, 36, 37, 38, 39, 40, 41, 42, 45, 46, 47, 48, 49, 50, 51, 52, 53, 54, 55, 58, 61, 62, 65, 66, 67, 68, 69, 70, 75, 78, 79, 80, 83, 84, 85, 86, 87, 88, 89, 90, 91, 92, 95, 96, 98, 99, 102, 103, 114, 122, 125, 126, 137, 138, 141, 154, 155, 159, 160, 161, 162, 165, 166, 167, 168, 169, 170, 174, 179, 180, 204, 209, 210, 214, 215, 216, 217, 218, 219, 225, 228, 231, 232, 238, 241, 270]

end R664

end
