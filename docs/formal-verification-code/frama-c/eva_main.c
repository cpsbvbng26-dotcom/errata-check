/* Eva (abstract interpretation) driver for core.c.
 * Used because the Ubuntu frama-c-base package does not ship the WP
 * plug-in; see README.md.  Inputs are nondeterministic intervals and
 * the record/ledger fields are case-split so that Eva's non-relational
 * domains can decide the assertions. */
#include "core.c"

int Frama_C_interval(int min, int max);

int main(void) {
    /* 1. Errata warning: concrete cases + symbolic range. */
    int present[8];
    for (int i = 0; i < 8; i++) present[i] = 1;
    int w0 = audit_warn(present, 8);
    //@ assert w0 == 0;
    present[3] = 0;
    int w1 = audit_warn(present, 8);
    //@ assert w1 == 1;
    for (int i = 0; i < 8; i++) present[i] = Frama_C_interval(0, 1);
    int warn = audit_warn(present, 8);
    //@ assert warn == 0 || warn == 1;

    /* 2. Identifier sameness. */
    int a = Frama_C_interval(-100, 100);
    int s0 = same_id(a, a);
    //@ assert s0 == 1;
    int s1 = same_id(7, 7); int s2 = same_id(7, 8); int s3 = same_id(8, 7);
    //@ assert s1 == 1 && s2 == 0 && s3 == 0;

    /* 3. Pin resolution determinism / range. */
    int p = Frama_C_interval(0, 100000);
    int rp = resolve_pin(p); int rp2 = resolve_pin(p);
    int r42 = resolve_pin(42);
    //@ assert rp == rp2;
    //@ assert rp >= 13;
    //@ assert r42 == 42 * 7919 + 13;

    /* 4. Sophaxis rule, case-split on every field. */
    struct record r;
    r.doi = Frama_C_interval(0, 1);
    r.orcid = Frama_C_interval(0, 1);
    r.moderated = Frama_C_interval(0, 1);
    r.published = Frama_C_interval(0, 1);
    r.retained = Frama_C_interval(0, 1);
    int comp;
    if (r.doi) { if (r.orcid) { if (r.moderated) {
    if (r.published) { if (r.retained) {
        comp = compliant(r);
        //@ assert comp == 0;
    } else {
        comp = compliant(r);
        //@ assert comp == 1;
        //@ assert r.doi && r.orcid && r.moderated && !r.retained;
    } } else {
        comp = compliant(r);
        //@ assert comp == !r.retained;
    } } else {
        //@ assert !r.published || comp == 0;
    } } else {
        //@ assert !r.published || comp == 0;
    } } else {
        //@ assert !r.published || comp == 0;
    }

    /* 5. Self-correction ledger, case-split. */
    struct ledger_entry e;
    e.standing = Frama_C_interval(0, 1);
    e.has_refutation_procedure = Frama_C_interval(0, 1);
    int lok;
    if (e.standing) {
        if (e.has_refutation_procedure) {
            lok = ledger_ok(e);
            //@ assert lok == 1;
        } else {
            lok = ledger_ok(e);
            //@ assert lok == 0;
        }
    } else {
        //@ assert lok == 1;
    }
    return 0;
}
