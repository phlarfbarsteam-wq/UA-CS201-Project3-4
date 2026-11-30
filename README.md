# UA CS 201 Project 3/4: Hospital Simulation

## Build and run

```bash
make
make run
make clean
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
- [x] Optimize patient indexing (shared DOBs, indexing on arrival, sorted arrivals)
- [] Tag the final commit `SUBMISSION-PROJECT-3`, `PROJECT-3`, or some derivative

---

## Report

---

## Project 3

### 1. How does the simulation work?
The simulation works by advancing forward across individual ticks, such that one tick is one hour and tick 0 is midnight.

When the program starts, Simulation::loadData reads 2 .csv files, namely patients.csv and doctors.csv. 

Data/patients.csv has 20 patients and their name, age, date of birth, condition (0=healthy, 10=critical), arrivalTick, and  deadline (ticks before criticality). Several patients can arrive on the same tick. Patients wait in a pending list, sorted by arrival tick, until they arrive.

data/doctors.csv lists 13 doctors: name, age, date of birth, skill (1–10), and shift start/end hour. Some shifts cross midnight (e.g. 22 to 6).
A treatment takes ceil(12 / skill) ticks, so a skill-10 doctor needs 2 ticks and a skill-2 doctor needs 6. They can only start a patient during their shift; a treatment already underway finishes even if the shift ends.

For each tick, the following occurs:
1. Discharge- doctors with finished treatments release their patients, the patient is treated (condition=0) and removed from the B-Tree and index.
2. Escalation- Each waiting patient's deadline drops by 1; at 0 the patient becomes critical (condition=10).
3. Arrivals- Patients whose arrival tick has come are added to the patient B-Tree (keyed by DOB) and the name index, and join the waiting queue, a heap that is rebuilt only if a condition changed or someone arrived.
4. Assignment- Each doctor that is not busy takes the top of the heap, the highest-priority patient, as determined by condition, then first-in first out.
5. Step- The tick increments and the doctor B-Tree is refreshed to hold only available doctors.



#### Visual Component:
- Next Tick Button 
  - Shows the current tick/hour
  - Right arrow advances time
- Patient/DOB B-tree
  - Live render of the patient B-tree
  - Each level is a row where each node is a box with DOB Keys and lines to children.
  - displays splits/merges live
- Lobby
  - waiting patients in priority order
  - colored By condition (green 0-5, orange 6-9, red=critical)
- Doctors
  - Skills and shift information


### 2. What value of *t* did we choose for the B-Tree, and why?

We use t=3 for the patient tree and the doctor tree.
 
Each node holds 2 to 5 keys (t-1 to 2t-1), and internal nodes have 3 to 6 children.

With only 20 patients/13 doctors simulated, a t value too large would keep everything in a single root node, and the tree would never split. t=3 is a level allowing the tree to regularly grow into two levels/split/merge. For example, t=2 is the smallest legal value.

---

## Project 4

### 1. How does the new simulation work? New components

#### Addition 1: B-Tree delete

BTree::erase removes a key using borrow and merge such that each node maintains at least t - 1 keys. This is because if the root becomes empty, its only child becomes the new root. Needed to prune patients who have been treated and doctors off shift; otherwise the trees would grow monotonically.

Each B-Tree key holds a list of everyone with that DOB, so people who share a birthday are not overwritten. Discharging a patient removes only that patient, and the key is deleted once its list is empty.


#### Addition 2: Patient name index (std::unordered_map)

patientsByName maps a patient name to every current patient with that name and is updated whenever a patient arrives or is discharged. The hash map finds them in O(1) on average and returns every patient who shares the name.

#### Addition 3: B-Tree viewer
The simulation passes the tree as levels of nodes and keys to the window, which draws one row per level, one box per node with its DOB keys, and lines from each parent to its children. 


#### Makefile

The assignment requires a Makefile: ours wraps CMake (make, make run, make clean) and has flags to work with different toolchains.

### 2. Team contributions

| Member | Contributions |
|---|---|
| Joey Thomas | P3: CMake, Patient, patient dataset, CSV loading, heap waiting queue, doctor assignment, SFML window (Next Tick, lobby, doctors panel, lookup), UML. P4: UML update, source comments |
| Ashton Edwards | P3: B-Tree (insert, search), Doctor, doctor dataset. P4: B-Tree delete, doctor shift index, name index and search UI, B-Tree viewer, proposal |
| Parker Patton | Makefile, shared DOBs, indexing on arrival, sorted arrivals, Project report |
