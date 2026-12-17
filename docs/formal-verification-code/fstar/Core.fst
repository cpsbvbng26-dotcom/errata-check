module Core

(* Abstract specification cores only.  This module does not model, and does
   not prove anything about, any concrete software implementation.

   Cores:
   1. errata warning  <=>  a cited item is absent
   2. identifier sameness is an equivalence relation (here: equality)
   3. pin resolution is deterministic
   4. a compliant published Sophaxis record has DOI + ORCID + moderation
      and the manuscript is not retained
   5. a standing self-correction-ledger entry has a refutation procedure
*)

(* ---------- 1. Errata warning <=> absent citation ---------- *)

let rec warn (present : list bool) : Tot bool =
  match present with
  | [] -> false
  | p :: rest -> (not p) || warn rest

let rec exists_absent (present : list bool) : Tot bool =
  match present with
  | [] -> false
  | p :: rest -> (not p) || exists_absent rest

let rec warn_iff_absent (present : list bool)
  : Lemma (warn present = exists_absent present) =
  match present with
  | [] -> ()
  | _ :: rest -> warn_iff_absent rest

(* The same statement phrased with list membership: warning holds exactly
   when [false] (an absent citation) occurs in the list. *)
let rec warn_true_iff_mem_false (present : list bool)
  : Lemma (warn present = true <==> FStar.List.Tot.mem false present) =
  match present with
  | [] -> ()
  | _ :: rest -> warn_true_iff_mem_false rest

let no_absent_no_warn (present : list bool)
  : Lemma (requires (forall p. FStar.List.Tot.mem p present ==> p = true))
          (ensures warn present = false) =
  warn_true_iff_mem_false present

(* ---------- 2. Identifier sameness is an equivalence ---------- *)

let same_id (a b : int) : Tot bool = (a = b)

let same_id_refl (a : int) : Lemma (same_id a a = true) = ()

let same_id_sym (a b : int)
  : Lemma (same_id a b = same_id b a) = ()

let same_id_trans (a b c : int)
  : Lemma (requires same_id a b = true /\ same_id b c = true)
          (ensures same_id a c = true) = ()

let same_id_iff_equal (a b : int)
  : Lemma (same_id a b = true <==> a = b) = ()

(* ---------- 3. Pin resolution is deterministic ---------- *)

let resolve_pin (pin : int) : Tot int = pin * 7919 + 13

let resolve_pin_deterministic (p1 p2 : int)
  : Lemma (requires p1 = p2)
          (ensures resolve_pin p1 = resolve_pin p2) = ()

let resolve_pin_functional (p : int)
  : Lemma (resolve_pin p = resolve_pin p) = ()

(* ---------- 4. Sophaxis overlay rule ---------- *)

type record = {
  doi       : bool;
  orcid     : bool;
  moderated : bool;
  published : bool;
  retained  : bool
}

let compliant (r : record) : Tot bool =
  ((not r.published) || (r.doi && r.orcid && r.moderated))
  && (not r.retained)

let published_compliant_has_all (r : record)
  : Lemma (requires compliant r = true /\ r.published = true)
          (ensures r.doi = true /\ r.orcid = true
                   /\ r.moderated = true /\ r.retained = false) = ()

let compliant_never_retained (r : record)
  : Lemma (requires compliant r = true)
          (ensures r.retained = false) = ()

let published_without_doi_not_compliant (r : record)
  : Lemma (requires r.published = true /\ r.doi = false)
          (ensures compliant r = false) = ()

(* ---------- 5. Self-correction ledger ---------- *)

type ledger_entry = {
  standing                 : bool;
  has_refutation_procedure : bool
}

let ledger_ok (e : ledger_entry) : Tot bool =
  (not e.standing) || e.has_refutation_procedure

let standing_has_refutation (e : ledger_entry)
  : Lemma (requires ledger_ok e = true /\ e.standing = true)
          (ensures e.has_refutation_procedure = true) = ()

let no_refutation_not_standing (e : ledger_entry)
  : Lemma (requires ledger_ok e = true
                    /\ e.has_refutation_procedure = false)
          (ensures e.standing = false) = ()
