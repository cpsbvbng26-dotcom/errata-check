// Software-specification cores abstracted from the correspondence table.
// Dafny verifies these contracts if the Dafny toolchain is available.

method Audit(citationsPresent: seq<bool>) returns (warn: bool)
  ensures warn == exists i :: 0 <= i < |citationsPresent| && !citationsPresent[i]
{
  warn := false;
  var i := 0;
  while i < |citationsPresent|
    invariant 0 <= i <= |citationsPresent|
    invariant warn == exists j :: 0 <= j < i && !citationsPresent[j]
  {
    if !citationsPresent[i] { warn := true; }
    i := i + 1;
  }
}

method SameIdentifier(a: int, b: int) returns (same: bool)
  ensures same == (a == b)
{
  same := a == b;
}

function ResolveCommit(pin: int): int { pin * 7919 }

lemma EqualPinsEqualCommits(p1: int, p2: int)
  requires p1 == p2
  ensures ResolveCommit(p1) == ResolveCommit(p2)
{}

// Sophaxis overlay rule skeleton
datatype Record = Record(doi: bool, orcid: bool, moderated: bool,
                         published: bool, retained: bool)
predicate Compliant(r: Record)
{
  (!r.published || (r.doi && r.orcid && r.moderated)) && !r.retained
}
lemma PublishedCompliantHasDoi(r: Record)
  requires Compliant(r) && r.published
  ensures r.doi && r.orcid && r.moderated && !r.retained
{}
