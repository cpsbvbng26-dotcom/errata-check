/* Abstract specification cores only; not a model of any concrete
 * implementation.  Verified with CBMC (bounded model checking):
 * the citation array is bounded to N=8 entries and integer inputs are
 * range-restricted where arithmetic is involved.  All other inputs are
 * fully symbolic (nondeterministic). */

#define N 8

int nondet_int(void);
_Bool nondet_bool(void);

/* 1. Errata warning <=> an absent citation exists. */
static int audit_warn(const int present[N]) {
    int warn = 0;
    for (int i = 0; i < N; i++) {
        if (!present[i]) warn = 1;
    }
    return warn;
}

static int exists_absent(const int present[N]) {
    int found = 0;
    for (int i = 0; i < N; i++) {
        if (!present[i]) found = 1;
    }
    return found;
}

/* 2. Identifier sameness. */
static int same_id(int a, int b) { return a == b; }

/* 3. Pin resolution (deterministic function). */
static int resolve_pin(int pin) { return pin * 7919 + 13; }

/* 4/5. Record rules. */
struct record {
    int doi, orcid, moderated, published, retained;
};
static int compliant(struct record r) {
    return ((!r.published) || (r.doi && r.orcid && r.moderated))
           && !r.retained;
}

struct ledger_entry {
    int standing, has_refutation_procedure;
};
static int ledger_ok(struct ledger_entry e) {
    return (!e.standing) || e.has_refutation_procedure;
}

int main(void) {
    /* 1: warn iff absent citation, over a symbolic array. */
    int present[N];
    for (int i = 0; i < N; i++) present[i] = nondet_bool();
    __CPROVER_assert(audit_warn(present) == exists_absent(present),
                     "warn iff absent citation");
    /* No absent citation => no warning; one absent => warning. */
    int all_present[N];
    for (int i = 0; i < N; i++) all_present[i] = 1;
    __CPROVER_assert(audit_warn(all_present) == 0,
                     "all present: no warning");
    all_present[3] = 0;
    __CPROVER_assert(audit_warn(all_present) == 1,
                     "one absent: warning");

    /* 2: equivalence relation, fully symbolic identifiers. */
    int a = nondet_int(), b = nondet_int(), c = nondet_int();
    __CPROVER_assert(same_id(a, a) == 1, "same_id reflexive");
    __CPROVER_assert(same_id(a, b) == same_id(b, a), "same_id symmetric");
    __CPROVER_assume(same_id(a, b) && same_id(b, c));
    __CPROVER_assert(same_id(a, c) == 1, "same_id transitive");
    __CPROVER_assert(same_id(a, b) == (a == b), "same_id iff equal");

    /* 3: pin determinism (range keeps pin*7919+13 inside int). */
    int p1 = nondet_int(), p2 = nondet_int();
    __CPROVER_assume(p1 >= 0 && p1 <= 100000);
    __CPROVER_assume(p2 >= 0 && p2 <= 100000);
    __CPROVER_assume(p1 == p2);
    __CPROVER_assert(resolve_pin(p1) == resolve_pin(p2),
                     "equal pins resolve equally");
    __CPROVER_assert(resolve_pin(p1) == resolve_pin(p1),
                     "pin resolution functional");

    /* 4: Sophaxis overlay rule, fully symbolic record. */
    struct record r;
    r.doi = nondet_bool(); r.orcid = nondet_bool();
    r.moderated = nondet_bool(); r.published = nondet_bool();
    r.retained = nondet_bool();
    if (compliant(r) && r.published) {
        __CPROVER_assert(r.doi && r.orcid && r.moderated && !r.retained,
                         "published+compliant => DOI+ORCID+moderation, not retained");
    }
    if (compliant(r)) {
        __CPROVER_assert(!r.retained, "compliant => manuscript not retained");
    }
    if (r.published && !r.doi) {
        __CPROVER_assert(!compliant(r), "published without DOI not compliant");
    }

    /* 5: self-correction ledger, fully symbolic entry. */
    struct ledger_entry e;
    e.standing = nondet_bool();
    e.has_refutation_procedure = nondet_bool();
    if (ledger_ok(e) && e.standing) {
        __CPROVER_assert(e.has_refutation_procedure,
                         "standing => refutation procedure");
    }
    if (ledger_ok(e) && !e.has_refutation_procedure) {
        __CPROVER_assert(!e.standing,
                         "no refutation procedure => not standing");
    }
    return 0;
}
