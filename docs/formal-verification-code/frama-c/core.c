/* Abstract specification cores only; not a model of any concrete
 * implementation.  ACSL contracts for Frama-C/WP deductive proof;
 * eva_main.c additionally exercises the same functions under Eva.
 * The citation array length is an arbitrary n >= 0, so item 1 is
 * stated for every length, not only a bound. */

/* 1. Errata warning <=> an absent citation exists. */
/*@ lemma exists_witness:
      \forall int *p, integer n, integer w;
        0 <= w < n && p[w] == 0 ==>
        (\exists integer i; 0 <= i < n && p[i] == 0);
    lemma forall_extend:
      \forall int *p, integer i;
        (\forall integer j; 0 <= j < i ==> p[j] != 0) && p[i] != 0 ==>
        (\forall integer j; 0 <= j < i + 1 ==> p[j] != 0);
*/
/*@ requires n >= 0;
    requires \valid_read(present + (0 .. n - 1));
    assigns \nothing;
    ensures \result == 0 || \result == 1;
    ensures \result == 1 ==>
            (\exists integer i; 0 <= i < n && present[i] == 0);
    ensures \result == 0 ==>
            (\forall integer i; 0 <= i < n ==> present[i] != 0);
*/
int audit_warn(const int *present, int n) {
    int warn = 0;
    /*@ ghost int witness = -1; */
    /*@ loop invariant 0 <= i <= n;
        loop invariant warn == 1 ==>
                       (0 <= witness < i && present[witness] == 0);
        loop invariant warn == 0 ==> witness == -1;
        loop invariant warn == 0 ==>
                       (\forall integer j; 0 <= j < i ==> present[j] != 0);
        loop assigns i, warn, witness;
        loop variant n - i;
    */
    for (int i = 0; i < n; i++) {
        if (!present[i]) {
            /*@ ghost if (warn == 0) witness = i; */
            warn = 1;
        }
    }
    return warn;
}

/* 2. Identifier sameness is equality, hence an equivalence. */
/*@ logic integer lsame(integer a, integer b) = (a == b) ? 1 : 0; */

/*@ assigns \nothing;
    ensures \result == lsame(a, b);
*/
int same_id(int a, int b) { return a == b; }

/*@ assigns \nothing;
    ensures lsame(a, a) == 1;
    ensures lsame(a, b) == lsame(b, a);
    ensures (lsame(a, b) == 1 && lsame(b, c) == 1)
            ==> lsame(a, c) == 1;
*/
void same_id_equivalence(int a, int b, int c) {}

/* 3. Pin resolution is deterministic. */
/*@ logic integer lresolve(integer pin) = pin * 7919 + 13; */

/*@ requires 0 <= pin <= 100000;
    assigns \nothing;
    ensures \result == lresolve(pin);
*/
int resolve_pin(int pin) { return pin * 7919 + 13; }

/*@ assigns \nothing;
    ensures p1 == p2 ==> lresolve(p1) == lresolve(p2);
*/
void resolve_pin_deterministic(int p1, int p2) {}

/* 4. Sophaxis overlay rule. */
struct record {
    int doi, orcid, moderated, published, retained;
};

/*@ logic integer lcompliant(integer doi, integer orcid,
                             integer moderated, integer published,
                             integer retained) =
      (((published == 0) || (doi != 0 && orcid != 0 && moderated != 0))
       && retained == 0) ? 1 : 0; */

/*@ assigns \nothing;
    ensures \result == lcompliant(r.doi, r.orcid, r.moderated,
                                  r.published, r.retained);
*/
int compliant(struct record r) {
    return ((!r.published) || (r.doi && r.orcid && r.moderated))
           && !r.retained;
}

/*@ assigns \nothing;
    ensures (lcompliant(r.doi, r.orcid, r.moderated,
                        r.published, r.retained) == 1
             && r.published != 0)
            ==> (r.doi != 0 && r.orcid != 0 && r.moderated != 0
                 && r.retained == 0);
    ensures lcompliant(r.doi, r.orcid, r.moderated,
                       r.published, r.retained) == 1
            ==> r.retained == 0;
    ensures (r.published != 0 && r.doi == 0)
            ==> lcompliant(r.doi, r.orcid, r.moderated,
                           r.published, r.retained) == 0;
*/
void sophaxis_rule(struct record r) {}

/* 5. Self-correction ledger: standing => refutation procedure. */
struct ledger_entry {
    int standing, has_refutation_procedure;
};

/*@ logic integer lledger(integer standing, integer has_refutation) =
      ((standing == 0) || has_refutation != 0) ? 1 : 0; */

/*@ assigns \nothing;
    ensures \result == lledger(e.standing, e.has_refutation_procedure);
*/
int ledger_ok(struct ledger_entry e) {
    return (!e.standing) || e.has_refutation_procedure;
}

/*@ assigns \nothing;
    ensures (lledger(e.standing, e.has_refutation_procedure) == 1
             && e.standing != 0)
            ==> e.has_refutation_procedure != 0;
    ensures (lledger(e.standing, e.has_refutation_procedure) == 1
             && e.has_refutation_procedure == 0)
            ==> e.standing == 0;
*/
void ledger_rule(struct ledger_entry e) {}
