# RE to DFA  (Compiler Design Assignment)

Course: Compiler Design   

## Regular Expression

```
R.E = ab* + [a*(b+)* + ab]+
```

**Alphabet:** `{a, b}`

---

## Part 1 — ε-NFA (Thompson's Construction)

The RE is split into two top-level alternatives joined by `+`:

| Sub-expression | Thompson rule used |
|---|---|
| `ab*` | Concatenation + Kleene star |
| `[a*(b+)* + ab]+` | Union, Kleene star, concatenation, one-or-more (`+` = `XX*`) |

A super-start state `qs` and super-accept state `qf` unify the two branches with ε-transitions.

**Key states:**

| State | Role |
|---|---|
| q0–q4 | Handle `ab*` |
| q5–q9 | Handle `a*(b+)*` branch |
| q10–q11 | Handle `ab` branch |
| q12–q13 | Union merge + accept |
| qs, qf | Overall start and accept |

---

## Part 2 — DFA (Subset Construction)

ε-closures computed for each reachable subset:

| DFA State | ε-NFA subset | Accept? |
|---|---|---|
| A (start) | {qs, q0, q5, q6, q10} | No |
| B | {q1, q2, q3, q4, q11} | **Yes** |
| C | {q6, q8, q10} | No |
| D | {q3,q4,q8,q9,q12,q13,q5,q6,q10} | **Yes** |
| E | {q9,q12,q13,q5,q6,q10} | **Yes** |
| DEAD | ∅ | No |

**Transition table:**

|       | `a`  | `b`  |
|-------|------|------|
| A     | B    | DEAD |
| B     | C    | D    |
| C     | B    | E    |
| D     | B    | D    |
| E     | B    | E    |
| DEAD  | DEAD | DEAD |

---

## Part 3 — C++ DFA Implementation

### Build

```bash
g++ -o dfa_re dfa_re.cpp
./dfa_re
```

### Test Cases

| # | Input  | Expected | Reason |
|---|--------|----------|--------|
| 1 | `ab`   | ACCEPT   | Matches `ab*` (also `ab` in `[..]+`) |
| 2 | `abb`  | ACCEPT   | Matches `ab*` with multiple b |
| 3 | `aabb` | ACCEPT   | Matches `[a*(b+)*]+` — aa then bb |
| 4 | `abbb` | ACCEPT   | Matches `ab*` with b+ |
| 5 | `b`    | REJECT   | No leading `a` — goes to DEAD |

---

## File Structure

```
.
├── dfa_re.cpp     # C++ DFA implementation
└── README.md      # This file
```
