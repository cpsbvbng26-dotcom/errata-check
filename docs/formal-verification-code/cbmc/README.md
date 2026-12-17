# CBMC — abstract specification cores

- Model: `core.c` (abstract specification model only; it does not model
  or prove anything about any concrete software implementation).
- Tool: CBMC 6.11.0, official `ubuntu-24.04-cbmc-6.11.0-Linux.deb` from
  the diffblue/cbmc GitHub release, extracted (not installed) under
  `.tools/root`.
- Run: `./run.sh` (equivalently
  `.tools/root/usr/bin/cbmc core.c --unwind 10 --unwinding-assertions`).
  Note: the default SAT backend took about 4.5 minutes on this machine,
  mostly on the symbolic `pin * 7919` multiplication.
- Result (2026-12-17): `VERIFICATION SUCCESSFUL`, 0 of 36 properties
  failed. Full output in `cbmc-output.txt`.
- Verification items: 36 properties = 14 specification assertions plus
  22 automatically generated safety properties (overflow, pointer
  dereference, array bounds), covering
  1. errata warning <=> absent citation (symbolic array),
  2. identifier sameness: reflexivity, symmetry, transitivity, iff equality,
  3. pin-resolution determinism,
  4. Sophaxis rule: published + compliant => DOI + ORCID + moderation and
     manuscript not retained; compliant => not retained; published without
     DOI => not compliant,
  5. self-correction ledger: standing => refutation procedure, and the
     contrapositive.
- Scope note: bounded model checking. The citation array is bounded to
  8 entries and loops are unwound 10 times with unwinding assertions, so
  the loop bound is exact for this model; pins are restricted to
  0..100000 so `pin * 7919 + 13` stays inside `int`. Identifiers and the
  record/ledger fields are fully symbolic within those bounds.
