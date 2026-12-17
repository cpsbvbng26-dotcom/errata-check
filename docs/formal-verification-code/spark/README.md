# SPARK (GNATprove) — abstract specification cores

- Model: `core.ads` / `core.adb`, project `core.gpr` (abstract
  specification model only; it does not model or prove anything about
  any concrete software implementation).
- Tool: GNATprove FSF 16.2.0 (Why3 1.8.2+git, Alt-Ergo 2.6.5,
  CVC5 1.4.2, Z3 5.4.1 bundled), obtained as the official Alire binary
  archive `gnatprove-x86_64-linux-16.2.0-1.tar.gz` from
  alire-project/GNAT-FSF-builds (sha256 verified against the Alire
  index), plus GPRBuild 26.0.0 from the same source; both extracted
  under `.tools/`. Alire itself: 2.1.1 official binary.
- Run: `./run.sh` (sets `TMPDIR` under `.tools/` because the system
  `/tmp` is a small tmpfs).
- Result (2026-12-17): `Success: all checks proved (16 checks)` at
  `--level=2 --report=all`. Full output in `gnatprove-output.txt`.
  The four lemma procedures emit "subprogram has no effect" warnings,
  which is expected: they exist only to carry the postcondition.
- Verification items: 16 checks (postconditions, loop invariant
  initialization/preservation, termination) covering
  1. errata warning <=> absent citation (8-entry array, loop invariant),
  2. identifier sameness equivalence,
  3. pin-resolution determinism,
  4. Sophaxis rule (published + compliant => DOI + ORCID + moderation,
     manuscript not retained),
  5. self-correction ledger (standing => refutation procedure).
- Scope note: citation array is fixed at 8 entries; pins are
  0..100000 so `pin * 7919 + 13` stays inside `Integer`.
