# F* — abstract specification cores

- Model: `Core.fst` (abstract specification model only; it does not model
  or prove anything about any concrete software implementation).
- Tool: F* 2026.12.06, official binary release
  `fstar-v2026.12.06-Linux-x86_64.tar.gz` from the FStarLang/FStar GitHub
  releases, extracted under `.tools/` (not part of the deliverable).
- Run: `./run.sh` (equivalently `.tools/fstar/bin/fstar.exe Core.fst`).
- Result (2026-12-17): verified. Output in `fstar-output.txt`:
  `Verified module: Core` / `All verification conditions discharged
  successfully`.
- Verification items: 14 lemmas covering
  1. errata warning <=> absent citation (list membership form included),
  2. identifier sameness: reflexivity, symmetry, transitivity, iff equality,
  3. pin-resolution determinism,
  4. Sophaxis rule: published + compliant => DOI + ORCID + moderation and
     manuscript not retained; compliant => not retained; published without
     DOI => not compliant,
  5. self-correction ledger: standing => refutation procedure, and the
     contrapositive.
- Scope note: the citation list is an arbitrary finite list (unbounded
  length); identifiers and pins are mathematical integers.
