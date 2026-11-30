# UA CS 201 Project 3/4: Hospital Simulation

## Build and run

```bash
cmake -S . -B build
cmake --build build
./build/hospital
```

Requires CMake 3.16+ and SFML 3.

## Layout

- `src/` source code
- `data/` patient and doctor CSV files
- `assets/` fonts
- `docs/` project instructions and rubrics
- `uml/` class diagram

## To-Do

- [x] Implement `BTree.hpp` (`splitChild`, `insertNonFull`, `insert`, `search`)
- [x] Implement `Patient` and `Doctor`
- [x] Implement `Simulation` (CSV loading, `nextTick`, priority queue, lookups)
- [x] Implement `App` (SFML window, Next Tick button, DOB lookup) and `main`
- [] Tag the final commit `SUBMISSION-PROJECT-3`, `PROJECT-3`, or some derivative

---

## Report

## Project 4

### 1. How does the new simulation work? New components

#### Addition 1: B-Tree delete

BTree::erase removes a key using borrow and merge such that each node maintains at least t - 1 keys. This is because if the root becomes empty, its only child becomes the new root. Needed to prune patients who have been treated and doctors off shift; otherwise the trees would grow monotonically.


#### Addition 2: Patient name index (std::unordered_map)

patientsByName maps a patient name to every current patient with that name and is updated whenever a patient arrives or is discharged. The hash map finds them in O(1) on average and returns every patient who shares the name.

#### Addition 3: B-Tree viewer
The simulation passes the tree as levels of nodes and keys to the window, which draws one row per level, one box per node with its DOB keys, and lines from each parent to its children. 

#### Addition 4: Red-black tree priority queue (LLRB)

By replacing the waiting room from a vector maintained with std::make_heap and std::pop_head with an LLRB tree, we can use its operations. insert, delete, delete-min, search, and in-order traversal, all kept balanced with rotations and color flips.

Each waiting patient is stored under the key (-condition, arrival tick, arrival order), such that the smallest key is always the most urgent patient. This gives the next patient in O(log n) while asymptotically improving other operations.

For example, escalation walks the tree once to count down every deadline, collects the patients who became critical, and re-inserts them afterward, saving complexity.

#### Addition 5: Shared dates of birth and optimizations

This allows for several people per DOB, rather than overwriting them. Now each B-Tree key holds a list of people. Insertion adds to the list, and Erase removes one person and deletes the key only when the list is empty.

Additionally, now DOB lookups show multple match, patients enter the trees on their arrival tick, and arrivals are calcuated in one pass.
#### Makefile

The assignment requires a Makefile: ours wraps CMake (make, make run, make clean) and has flags to work with different toolchains.

### 2. Team contributions

| Member | Contributions |
|---|---|
| Joey Thomas | |
| Ashton Edwards | |
| Parker Patton | Makefile, LLRB priority queue, multiple people per DOB in the B-Trees, muulti-match lookups, accurate arrivals, sorted pending queue, Project report |
