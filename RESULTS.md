# Implementation and validation

Implemented an AVL tree in src/map.hpp with logarithmic insertion, lookup,
and deletion, bidirectional iterators, deep copies, and exception checks.
Deletion transplants nodes to preserve iterators to surviving elements.
No key or mapped value is constructed for the end iterator.

The submission header uses only iostream plus the unchanged supplied helpers.
Repaired the client's missing submit_code method.

## Local validation

- All ten public drivers passed, including the five memcheck variants.
- All three corner tests passed against the implemented map.
- A 200,000-operation comparison against std::map passed with AddressSanitizer
  and UndefinedBehaviorSanitizer enabled.
- Public/corner tests can be rerun with python3 tests/run.py.
- Sanitizer test command:
  g++ -std=c++14 -O1 -g -fsanitize=address,undefined -Isrc tests/randomized.cpp -o /tmp/map-randomized
  followed by /tmp/map-randomized.

## Online judge

Submitted source revision: 66104fbe41ccc20c8eb78b2f2bf36bf46f0a799f

| Attempt | Problem | Submission ID | Result | Score |
| --- | --- | --- | --- | --- |
| 1 | 2671 | 879411 | Accepted | 100/100 |
| 2 | 2672 | 879413 | Accepted | 100/100 |

All test groups passed on both problems. Two of six shared attempts were
used; four remain. No submissions were aborted. No repository changes or
pushes were made while either submission was awaiting a result.
