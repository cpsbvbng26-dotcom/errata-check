# Frama-C — abstract specification cores

- Models: `core.c` with ACSL contracts (WP deductive proof) and
  `eva_main.c` (Eva driver). Abstract specification models only; they
  do not model or prove anything about any concrete software
  implementation.
- Tool: Frama-C 26.1 (Iron) built from the official Frama-C source
  archive with the WP plug-in (GUI disabled), using opam 2.6.1 with
  Why3 1.5.1 and Alt-Ergo 2.4.3-free, plus Z3 4.8.12 and CVC4 1.8 from
  Ubuntu 24.04 (noble) .deb packages. Everything is under `.tools/`;
  the build recipe is `.tools/build-wp.sh`.
  - Why a source build: the Ubuntu `frama-c-base` package
    (25.0-beta/Manganese, also extracted under `.tools/root`) does not
    ship the WP plug-in at all (`frama-c -plugins` lists Eva, Report,
    etc., but no WP), and apt in this environment is an allowlist that
    does not include Frama-C. Nix was also tried and failed with a
    store extended-attribute error.
- Run: `./run.sh`.
- Result (2026-12-17): WP proved **47 of 49 goals** (Qed 28, CVC4 11,
  Z3 8); full output in `frama-wp-output.txt`. The two unproved goals
  are both in `audit_warn`: `typed_audit_warn_ensures`
  (warning => an absent citation exists) and
  `typed_audit_warn_loop_invariant_2_preserved` (the corresponding
  forall loop invariant). They remained Unknown/Timeout with CVC4, Z3,
  Alt-Ergo (2.4.3 and 2.6.5) and Z3 5.4.1, despite a ghost witness
  variable and helper lemmas (the lemmas themselves were proved).
  So item 1 is **not** fully proved by Frama-C/WP here; all other
  items are. Eva (`eva_main.c`, output `frama-eva-output.txt`)
  validated 18 of 46 properties and left the rest unknown, as
  expected from its non-relational domains.
- Verification items: 49 WP goals (contracts, loop invariants,
  assigns, RTE) covering
  1. errata warning <=> absent citation (arbitrary length `n >= 0`;
     the `warn == 0 ==> forall present` direction and the range/RTE
     goals proved, the existential direction unproved, see above),
  2. identifier sameness equivalence,
  3. pin-resolution determinism,
  4. Sophaxis rule (published + compliant => DOI + ORCID + moderation,
     manuscript not retained),
  5. self-correction ledger (standing => refutation procedure).
