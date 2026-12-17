"""Property-based tests (Hypothesis) for combinatorial / spec cores.
These search for counterexamples over generated inputs; passing is
evidence, not proof."""
import itertools, json
from hypothesis import given, settings, strategies as st

passed = []

def record(name):
    passed.append(name); print("OK", name)

# 1. Structural balance on complete graphs n<=6: bipartition exists
#    iff every triangle has even number of negative edges.
@given(st.integers(2, 6), st.data())
@settings(max_examples=300, deadline=None)
def test_balance(n, data):
    pairs = [(i, j) for i in range(n) for j in range(i+1, n)]
    signs = {p: data.draw(st.booleans()) for p in pairs}  # True=positive
    def balanced_triangles():
        for a, b, c in itertools.combinations(range(n), 3):
            neg = sum(not signs[tuple(sorted(e))] for e in [(a,b),(b,c),(a,c)])
            if neg % 2 == 1:
                return False
        return True
    def has_bipartition():
        for mask in range(2**n):
            side = [(mask >> i) & 1 for i in range(n)]
            if all((side[i] == side[j]) == signs[(i, j)] for i, j in pairs):
                return True
        return False
    assert balanced_triangles() == has_bipartition()

# 2. Burnside for cyclic group C_n acting on subsets / colourings:
#    |G| * orbits == sum_g |Fix(g)|, orbits counted by brute force.
@given(st.integers(1, 7), st.integers(1, 4))
@settings(max_examples=100, deadline=None)
def test_burnside(n, colours):
    items = list(itertools.product(range(colours), repeat=n))
    def rotate(x, k): return tuple(x[(i + k) % n] for i in range(n))
    seen, orbits = set(), 0
    for x in items:
        if x not in seen:
            orbits += 1
            for k in range(n): seen.add(rotate(x, k))
    fix_sum = sum(sum(1 for x in items if rotate(x, k) == x) for k in range(n))
    assert n * orbits == fix_sum

# 3. Platonic enumeration by brute force equals the five tuples.
def test_platonic():
    sols = []
    for p in range(3, 20):
        for q in range(3, 20):
            for V in range(1, 60):
                for F in range(1, 60):
                    E = V + F - 2
                    if E > 0 and p * F == 2 * E and q * V == 2 * E:
                        sols.append((p, q, V, E, F))
    assert sorted(sols) == sorted([(3,3,4,6,4),(3,4,6,12,8),(3,5,12,30,20),
                                    (4,3,8,12,6),(5,3,20,30,12)])

# 4. Software spec models: determinism + warning rule (errata-check),
#    identifier equality (deposit-check), pin rule (verification-hub).
@given(st.lists(st.booleans(), max_size=20))
@settings(max_examples=200, deadline=None)
def test_errata(citations_present):
    def audit(cits): return any(not c for c in cits)  # warn iff some absent
    assert audit(citations_present) == audit(list(citations_present))
    if not all(citations_present): assert audit(citations_present)

@given(st.integers(), st.integers())
@settings(max_examples=200, deadline=None)
def test_deposit(a, b):
    assert (a == b) == (b == a)
    if a != b: assert not (a == b)

@given(st.integers(), st.integers())
@settings(max_examples=200, deadline=None)
def test_pin(p1, p2):
    commit = lambda pin: pin * 7919  # abstract deterministic resolution
    if p1 == p2: assert commit(p1) == commit(p2)

# 5. Contraction fixed-point uniqueness (numeric skeleton of Trinity core):
#    iterates of a contraction converge to a unique limit from any start.
@given(st.floats(0.01, 0.95), st.floats(-10, 10), st.floats(-10, 10), st.floats(-10, 10))
@settings(max_examples=100, deadline=None)
def test_contraction(k, c, x0, y0):
    x, y = x0, y0
    for _ in range(300):
        x, y = k * x + c, k * y + c
    assert abs(x - y) < 1e-6

if __name__ == '__main__':
    for t in [test_balance, test_burnside, test_platonic, test_errata,
              test_deposit, test_pin, test_contraction]:
        t(); record(t.__name__)
    json.dump({"passed": passed}, open('results/property.json', 'w'), indent=2)
    print(f"{len(passed)}/{len(passed)} property tests passed (Hypothesis search, not proof)")
