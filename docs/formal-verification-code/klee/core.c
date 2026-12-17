/* Abstract specification cores only; not a model of any concrete
 * implementation.  Checked with KLEE symbolic execution: inputs are
 * symbolic, the citation array is bounded to N=8 entries, and integer
 * inputs are range-restricted where arithmetic is involved.  KLEE
 * explores the symbolic paths and discharges each klee_assert with its
 * constraint solver for all values satisfying the assumptions. */

#include <assert.h>
#include <klee/klee.h>

#define N 8

/* 1. Errata warning <=> an absent citation exists. */
static int audit_warn(const int present[N]) {
    int warn = 0;
    for (int i = 0; i < N; i++) {
        warn |= (present[i] == 0);  /* branchless: avoids path explosion */
    }
    return warn;
}

static int exists_absent(const int present[N]) {
    int found = 0;
    for (int i = 0; i < N; i++) {
        found |= (present[i] == 0);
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
    return ((r.published == 0) | (r.doi & r.orcid & r.moderated))
           & (r.retained == 0);
}

struct ledger_entry {
    int standing, has_refutation_procedure;
};
static int ledger_ok(struct ledger_entry e) {
    return (e.standing == 0) | e.has_refutation_procedure;
}

int main(void) {
    /* 1: warn iff absent citation, over a symbolic array. */
    int present[N];
    klee_make_symbolic(present, sizeof present, "present");
    for (int i = 0; i < N; i++) klee_assume(present[i] == 0 || present[i] == 1);
    klee_assert(audit_warn(present) == exists_absent(present));

    int all_present[N];
    for (int i = 0; i < N; i++) all_present[i] = 1;
    klee_assert(audit_warn(all_present) == 0);
    all_present[3] = 0;
    klee_assert(audit_warn(all_present) == 1);

    /* 2: equivalence relation, symbolic identifiers. */
    int a, b, c;
    klee_make_symbolic(&a, sizeof a, "a");
    klee_make_symbolic(&b, sizeof b, "b");
    klee_make_symbolic(&c, sizeof c, "c");
    klee_assert(same_id(a, a) == 1);
    klee_assert(same_id(a, b) == same_id(b, a));
    klee_assert(same_id(a, b) == (a == b));
    klee_assert(!(same_id(a, b) && same_id(b, c)) || same_id(a, c) == 1);

    /* 3: pin determinism (range keeps pin*7919+13 inside int). */
    int p1, p2;
    klee_make_symbolic(&p1, sizeof p1, "p1");
    klee_make_symbolic(&p2, sizeof p2, "p2");
    klee_assume(p1 >= 0 && p1 <= 100000);
    klee_assume(p2 >= 0 && p2 <= 100000);
    klee_assert(p1 != p2 || resolve_pin(p1) == resolve_pin(p2));
    klee_assert(resolve_pin(p1) == resolve_pin(p1));

    /* 4: Sophaxis overlay rule, symbolic record. */
    struct record r;
    klee_make_symbolic(&r, sizeof r, "record");
    klee_assume(r.doi == 0 || r.doi == 1);
    klee_assume(r.orcid == 0 || r.orcid == 1);
    klee_assume(r.moderated == 0 || r.moderated == 1);
    klee_assume(r.published == 0 || r.published == 1);
    klee_assume(r.retained == 0 || r.retained == 1);
    klee_assert(!(compliant(r) && r.published)
                || (r.doi && r.orcid && r.moderated && !r.retained));
    klee_assert(!compliant(r) || !r.retained);
    klee_assert(!(r.published && !r.doi) || !compliant(r));

    /* 5: self-correction ledger, symbolic entry. */
    struct ledger_entry e;
    klee_make_symbolic(&e, sizeof e, "ledger");
    klee_assume(e.standing == 0 || e.standing == 1);
    klee_assume(e.has_refutation_procedure == 0
                || e.has_refutation_procedure == 1);
    klee_assert(!(ledger_ok(e) && e.standing)
                || e.has_refutation_procedure);
    klee_assert(!(ledger_ok(e) && !e.has_refutation_procedure)
                || !e.standing);
    return 0;
}
