# UA CS 201 Project 3/4: Hospital Simulation

Team: Joey Thomas, Ashton Edwards, Parker Patton

## Build and run

```bash
make
make run
make clean
```

Requires CMake 3.16+ and SFML 3.

The Makefile wraps CMake (`make`, `make run`, `make clean`) and accepts `CMAKE_FLAGS` for other toolchains.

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
- [x] Tag the final commit `SUBMISSION-PROJECT-3`, `PROJECT-3`, or some derivative
- [x] Implement B-Tree delete (`erase` with borrow and merge)
- [x] Add patient name index (`std::unordered_map`) and name search
- [x] Add B-Tree viewer
- [x] Tag the final commit `SUBMISSION-PROJECT4`

---

## Report

---

## Project 3

### 1. How does the simulation work?

The simulation advances one tick at a time, where one tick is one hour and tick 0 is midnight.

When the program starts, `Simulation::loadData` reads `data/patients.csv` and `data/doctors.csv`. Both datasets were made by the team.

`data/patients.csv` has 20 patients with name, age, date of birth, condition (0 = healthy, 10 = critical), arrival tick, and deadline (ticks before becoming critical). Several patients can arrive on the same tick. Patients wait in a pending list, sorted by arrival tick, until they arrive.

`data/doctors.csv` has 13 doctors with name, age, date of birth, skill (1-10), and shift start/end hour. Some shifts cross midnight (e.g. 22 to 6). Doctors on shift are indexed in the doctor B-Tree (keyed by DOB). A treatment takes ceil(12 / skill) ticks, so a skill-10 doctor needs 2 ticks and a skill-2 doctor needs 6. Doctors can only start a patient during their shift; a treatment already underway finishes even if the shift ends.

For each tick, the following occurs:
1. Discharge: doctors with finished treatments release their patients; the patient is healed (condition = 0) and removed from the patient B-Tree and the name index.
2. Escalation: each waiting patient's deadline drops by 1; at 0 the patient becomes critical (condition = 10).
3. Arrivals: patients whose arrival tick has come are added to the patient B-Tree (keyed by DOB) and the name index, and join the waiting queue, a heap that is rebuilt only if a condition changed or someone arrived.
4. Assignment: each doctor that is on shift and not busy takes the top of the heap, the highest-priority patient, as determined by condition, then first-in first-out.
5. Step: the tick increments, and the doctor B-Tree is refreshed to hold only doctors on shift.

#### Example

- Tick 0: Squidward (condition 9), Spongebob (7), and Donald (4) arrive. The doctors on shift at midnight take them in priority order: Hadley treats Squidward until tick 2, Kutner treats Spongebob until tick 3, and Volakis treats Donald until tick 2.
- Tick 1: Krabs (8) and Patrick (2) arrive. Park takes Krabs until tick 4, and Patrick waits in the lobby.
- Tick 2: Squidward and Donald are healed. Case (10) and Joey (3) arrive. Wilson, whose shift starts at 2, takes Case until tick 5, and Hadley takes Joey until tick 4. Volakis's shift ended at 2, so Patrick (deadline now 11) keeps waiting.

#### Visual component (SFML)

- Next Tick button
  - Shows the current tick and hour
  - The Right arrow key also advances time
- Patient DOB B-Tree
  - One row per level, one box per node with its DOB keys, and lines to its children
  - Redrawn every frame, so splits appear as patients arrive and merges as they leave
- Lobby
  - Waiting patients in priority order, showing name, condition, and deadline
  - Colored by condition (green 0-5, orange 6-9, red = critical)
- Doctors
  - Each doctor's skill, shift, and whether they are on shift (ON/OFF, grey when off)
  - Who they are treating (name colored by condition) and the tick the treatment ends, or "idle"
- Lookup
  - Type a DOB (YYYY-MM-DD) or a patient name
  - A DOB searches the patient B-Tree and the doctor B-Tree; one match is shown below the prompt, and several are listed in a scrollable panel. Off-shift doctors are not indexed, so their DOB is not found.
  - If no DOB matches, the name index is searched, and every patient with that name is listed in the scrollable panel (mouse wheel to scroll)

### 2. What value of *t* did we choose for the B-Tree, and why?

We use t = 3 for the patient tree and the doctor tree.

Each node holds 2 to 5 keys (t - 1 to 2t - 1), and internal nodes have 3 to 6 children.

With only 20 patients and 13 doctors, a large t would keep everything in a single root node, and the tree would never split. t = 3 lets the tree grow past one level, split as patients arrive, and merge as they leave. t = 2 is the smallest legal value.

---

## Project 4

### 1. How does the new simulation work? New components

#### Addition 1: B-Tree delete

BTree::erase removes a key using borrow and merge such that each node maintains at least t - 1 keys. If the root becomes empty, its only child becomes the new root. Needed to prune patients who have been treated and doctors off shift; otherwise the trees would grow monotonically.

Each B-Tree key holds a list of everyone with that DOB, so people who share a birthday are not overwritten. Discharging a patient removes only that patient, and the key is deleted once its list is empty.


#### Addition 2: Patient name index (std::unordered_map)

patientsByName maps a patient name to every current patient with that name and is updated whenever a patient arrives or is discharged. The hash map finds them in O(1) on average and returns every patient who shares the name. The lookup box falls back to this index when no DOB matches and lists the results in a scrollable panel.

#### Addition 3: B-Tree viewer
The simulation passes the tree as levels of nodes and keys to the window, which draws one row per level, one box per node with its DOB keys, and lines from each parent to its children. 

### 2. Team contributions

| Member | Contributions |
|---|---|
| Joey Thomas | P3: CMake, Patient, patient dataset, CSV loading, heap waiting queue, doctor assignment, SFML window (Next Tick, lobby, doctors panel, lookup), UML, report fixes. P4: source comments, ported Parker's shared DOBs, arrival indexing and sorted arrivals from his `meow` branch, report fixes |
| Ashton Edwards | P3: B-Tree (insert, search), Doctor, doctor dataset. P4: B-Tree delete, doctor shift index, name index and search UI, B-Tree viewer, proposal, README report merge and typo fixes |
| Parker Patton | P3: Makefile, report draft. P4: shared DOBs, indexing on arrival, sorted arrivals (on `meow`, ported by Joey) |
