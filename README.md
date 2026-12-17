# Library Manager

A C++ console application for managing library books (add, display, search by ID, and issue/return).

## Reflection

### Why Separate Branches Were Used
Using separate branches (`feature/search`, `feature/issue-return`, and `fix/input-validation`) isolated each feature and bug fix from `main` while work was in progress. That kept `main` stable at known release points, made changes easier to review and test independently, and prevented half-finished code from breaking other parts of the program.

### What the Merge Conflict Taught
Resolving the merge conflict in `main.cpp` showed how Git flags overlapping edits on the same lines (`<<<<<<<`, `=======`, `>>>>>>>`) when two branches modify related code independently. It reinforced checking both sides carefully, removing all conflict markers, keeping the intended behavior from both branches, and regression-testing the merged build afterward.

### Meaning of Each Version Number (`v1.0.0`–`v1.2.1`)
Following semantic versioning (`MAJOR.MINOR.PATCH`):
- `v1.0.0`: Initial working baseline release with core book addition and display functionality.
- `v1.1.0`: Minor feature release adding book search by ID.
- `v1.2.0`: Minor feature release adding book issue and return workflows after merging and resolving conflicts.
- `v1.2.1`: Patch release fixing a bug (rejecting non-positive book IDs when adding a book) without changing the feature set.
