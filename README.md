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

---

## Project 3

### 1. How does the simulation work?
The simulation works by advancing forward across individual ticks, such that one tick is one hour and tick 0 is midnight.

When the program starts, Simulation::loadData reads 2 .csv files, namely patients.csv and doctors.csv. 

data/patients.csv has 20 patients and the rows name, age, date of birth, condition (0=healthy, 10=critical), arrivalTick, and  deadline (ticks before criticality). the simulation makes multiple patients arrive at the same tick. Patients wait in queue as sorted by the arrival tick, until it comes.

data/doctors.csv lists 13 doctors: name, age, date of birth, skill (1–10), and shift start/end hour. Some shifts cross midnight (e.g. 22 to 6).
A treatment takes ceil(12 / skill) ticks, so a skill-10 doctor needs 2 ticks and a skill-2 doctor needs 6. They cann only start patients during their shift, but ending a shoft finishes a treatment.

For each tick, the following occurs:
1. Discharge- doctors with finished treatments release their patients, the patient is healed (condition=0) and removed from the B-Tree and index.
2. Escalation- Each patient's deadline ticks, where condition=10 patients queue are updated.
3. arrivals- Patients whose arrival tick have come become added to the patient B-Tree (keyed by DOB)
4. Assignment- Each doctor that is not busy takes the highest-priority patient, as determinend by condition, then first-in first out.
5. Step- The tick increments and the doctor B-Tree is refreshed to hold only avaliable doctors.



#### Visual Component:
- Next Tick Button 
  - Shows the current tick/hour
  - Right arrow advannces time
- Patient/DOB B-tree
  - Live render of the patient B-tree
  - Each level is a rrow where each node is a box with DOB Keys and lines to children.
  - displays splits/merges live
- Lobby
  - waiting patients in priority order
  - colored By condition (green 0-5, orange 6-9, red=critical)
- Doctors
  - Skills and shift information


### 2. What value of *t* did we choose for the B-Tree, and why?

We use t=3 for the patient tree and the doctor tree.
 
Each node holds 2 to 5 keys (t-1 to 2t-1), and internal nodes have 3 to 6 children.

With only 20 patients/13 doctors simulated, a t value too large would keep everything in a single root node, and the tree would never split. t=3 is a level allowing the tree to regularly grow into two levels/split/merge. For example, t=2 is the smallest legal value, but we found that it would make the tree tall/narrow/split too often.

---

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
