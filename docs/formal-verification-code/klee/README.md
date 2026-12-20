# KLEE — abstract specification cores

- Model: `core.c` with symbolic inputs and `klee_assert` (abstract
  specification model only; it does not model or prove anything about
  any concrete software implementation).
- Tool: KLEE 3.2 (build revision 92ee8201, Ubuntu LLVM 13.0.1) from the
  official KLEE Snap package (stable channel, revision 23; sha3-384
  verified against the Snap Store API), extracted with `unsquashfs`
  under `.tools/root`. Bitcode is produced by Ubuntu clang 13.0.1
  (jammy `clang-13` .debs extracted under `.tools/clang13`), matching
  KLEE's LLVM version.
- Run: `./run.sh`.
- Result (2026-12-17): exit 0, no assertion errors; 30720 completed
  paths, 0 partially completed, 36 solver queries. Output in
  `klee-output.txt`; run statistics in `klee-out/info`. The model is
  written branchlessly where possible, but `klee_assert` itself forks
  on symbolic conditions, hence the large path count (about 30 s).
- Verification items: 14 `klee_assert` assertions covering
  1. errata warning <=> absent citation (symbolic 8-entry array),
  2. identifier sameness equivalence,
  3. pin-resolution determinism,
  4. Sophaxis rule (published + compliant => DOI + ORCID + moderation,
     manuscript not retained),
  5. self-correction ledger (standing => refutation procedure).
- Scope note: KLEE is symbolic execution, not a deductive prover; each
  assertion is discharged by its constraint solver (STP/MiniSat) for
  all symbolic values satisfying the assumptions on the explored
  paths. Citation array bounded to a fixed length; pins restricted to
  0..100000.
