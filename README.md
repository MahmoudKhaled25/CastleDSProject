[README PHASE 2.md](https://github.com/user-attachments/files/36259785/README.PHASE.2.md)
# Castle Battle Simulation - Phase 2

A C++ data-structures course project: a turn-based simulation of a medieval castle defended by four towers against waves of enemies. All data structures are written from scratch (**no STL containers**) and the design follows **object-oriented principles** (inheritance, polymorphism, encapsulation).

> **Status:** Phase 2 is implemented: the full fighting logic, statistics, the output file, Interactive and Silent modes, six test files, and both bonuses. The items that are still open before delivery are listed at the end of this document.

---

## Team

| Member | Contribution |
|---|---|
| **Malak** | Phase 1: data members of `Enemy`, `Tower` and `Castle`, status bar statistics. Phase 2: enemy behaviour (`Act` of Fighter, Healer and Freezer), the **priority function**, updated test files. |
| **Youstena** | Phase 1: `Queue<T>`, `LinkedList<T>`, sample files. Phase 2: **mode and test-file menu**, **tower destruction** (moving enemies to the next region), six test files, the **Wizard** enemy (bonus). |
| **Mohamed** | Phase 1: random kill. Phase 2: battle logic, **active enemies divided per region**, Phase 2 core update, **individual tower stats and tower reconstruction** (bonus). |
| **Mahmoud** (team leader) | Input loading, PDF-rule fixes, **separation of simulation and drawing**, **output file and Silent mode**, `Battle` destructor, the **Stealth** enemy (bonus), project integration and Git workflow. |

---

## The Game in Brief

- The castle has **4 towers**, one per region: **A, B, C, D**. Each tower has its own health, power and maximum number of enemies it shoots per step.
- Enemies arrive over time, start **60 m** from the tower of their region and move towards it (closest distance: **2 m**).
- Enemy types: **Fighter**, **Healer**, **Freezer** and the bonus types **Stealth** and **Wizard**.
- Time advances in discrete **time steps**; the game ends with **WIN** (every enemy is killed) or **LOSS** (every tower is destroyed). There is no draw.
- The mode (**Interactive** or **Silent**) and the test file are chosen from the console menu at start-up.

---

## What Phase 2 Delivers

- [x] **Combat logic**: priority-based target selection, damage formulas, reload handling, healing, freezing (enemies and towers)
- [x] **One active list per region**, plus the Inactive and Killed queues
- [x] **Tower destruction**: current and future enemies of that region move to the next region clockwise (A, B, C, D, A)
- [x] **Game result** (WIN / LOSS) and the real stopping condition
- [x] **Statistics**: first-shot delay (FD), kill delay (KD) and lifetime (LT = FD + KD) per enemy
- [x] **Output file** written at the end of every game (see format below)
- [x] **Interactive mode** (GUI, one time step per click) and **Silent mode** (no GUI, output file only)
- [x] **Console menu** to choose the mode and one of six test files
- [x] **Six test files** (weak to strong scenarios) with their output files
- [x] **Memory management**: `~Battle` frees every enemy exactly once
- [x] **Bonus 1**: towers with individual parameters and **tower reconstruction**
- [x] **Bonus 2**: two new enemy types, **Stealth** and **Wizard**

### Order of one time step

1. Enemies whose arrival time is reached move from the *Inactive* queue to the *Active* list of their region.
2. Region by region: every active enemy **acts** (attack, heal or freeze, or waits for its reload), **moves**, and gets its **priority**.
3. The tower attacks the top `N` enemies by priority. Killed enemies move to the *Killed* queue.
4. Tower effects are updated (Wizard potions) and the tower is reconstructed or, when it is destroyed, its enemies are moved to the next region (see Bonus 1).
5. The game result is checked.

### Rules and formulas

| Rule | Formula |
|---|---|
| Fighter damage to its tower | `K x power / distance`, `K = 1` (`0.5` if health is below half) |
| Tower damage to an enemy | `tower power / distance x (1 / K)`, `K = 2` for Healers, `1` otherwise |
| Healer | Heals the damaged enemy with the lowest health in its region within 2 m of it (never itself). It heals its power, up to the enemy's original health |
| Freezer | Adds `power / 3` ice to the tower (at most 25 per shot); the tower freezes when the accumulated ice reaches 50 and skips its attack while frozen |
| Tower ice shots | At most 20% of all shots, each with a 30% chance (`srand(1)` keeps runs reproducible). A frozen enemy does not act or move for 3 steps |
| Movement | One step per time step; **below half health** an enemy moves every second step |
| Reload | An enemy acts when it arrives, then waits `reload period` steps |
| FD / KD / LT | `FD = first-shot time - arrival time`, `KD = kill time - first-shot time`, `LT = FD + KD` |

### Tower priority

The tower scores every visible active enemy and shoots the `N` best:

```
priority = 100 x (0.30 type + 0.25 distance + 0.20 power + 0.15 lost health + 0.10 state)
```

| Factor | Score |
|---|---|
| Type | Freezer 1.0, Wizard 0.9, Healer 0.7, Stealth 0.5, Fighter 0.4 |
| Distance | `(60 - d) / 58` (closer is higher) |
| Power | `power / 500` |
| Lost health | `1 - health / original health` |
| State | Active 1.0, Frozen 0.5 |

### Data structure choices

| List | Structure | Why |
|---|---|---|
| **Inactive** enemies | `Queue` | Input is sorted by arrival time, so only the front is inspected. O(1) enqueue and dequeue. |
| **Active** enemies | **4 `LinkedList`s, one per region** | A tower, a Healer and the transport logic only deal with their own region, so each step scans a short list instead of all enemies. Removing a killed enemy from the middle is O(1) once found. |
| **Killed** enemies | `Queue` | Enemies are killed in chronological order, which is the order the output file needs. They are kept for the statistics. |
| **Top `N` targets** | Sorted array per region (insertion) | `N` is small, so keeping the best `N` costs `O(M x N)` for `M` active enemies. A priority queue would keep all `M` ordered for no benefit. |

Enemy objects are **never copied**: all lists store `Enemy*`, and each enemy is in exactly one container at any time.

---

## Enemy Types

| Code | Type | GUI color | Behaviour |
|---|---|---|---|
| 1 | **Fighter** | dark blue | Hits its tower every reload |
| 2 | **Healer** | orange red | Heals nearby damaged enemies; takes half damage from towers |
| 3 | **Freezer** | cyan | Accumulates ice on the tower until it freezes |
| 4 | **Stealth** (bonus) | dark violet (light grey while hidden) | Fighter that is hidden for 3 steps, then visible for 2, repeating. The tower cannot target it while hidden |
| 5 | **Wizard** (bonus) | maroon | Fighter that throws a potion every 4 steps, alternating Weakness and Poison |

### Bonus 1: individual towers and reconstruction

- Each tower has its own health, `N` and power (one line per tower in the input file).
- When a tower's health drops to **10 or below** (or it is destroyed), it receives health from the other towers that have more than **15**, until it reaches **50**. Health is only moved, never created, so the sum of all towers' health is conserved.
- In this mode enemies are **not** moved to another region. The mode is selected by the `ENABLE_reconstructionTowers` macro in `Battle.h` (`1` = reconstruction, `0` = move enemies on destruction; it is currently `0`).

### Bonus 2: new enemy types

- **Stealth**: starts hidden. The cycle (3 hidden, 2 visible) is set by `StealthHiddenPeriod` and `StealthVisiblePeriod` in `Defs.h`. It still attacks while hidden.
- **Wizard**: throws **Weakness** (tower power reduced by 30% for 3 steps), then **Poison** (each step for 3 steps the tower loses half of the Wizard's normal hit), then repeats. Effects are tracked with independent counters on the tower, so one ending never cancels the other, and repeated potions refresh the duration instead of stacking. Constants: `WizardPotionCooldown`, `WizardEffectDuration`, `WizardWeaknessRatio`, `WizardPoisonRatio`.

---

## Modes and Output

At start-up the console asks for the **mode** (Interactive or Silent) and then the **test file** (Test 1 to 6).

- **Interactive**: the GUI draws the four regions; click to advance one time step. The status bar shows, per region, the tower health, active counts per type (F, H, Z, S, W) and the killed count.
- **Silent**: the simulation runs without the GUI and only writes the output file.

The output file is written next to the input (`TestFiles/Output_TestFileN.txt`):

```
KTS S FD KD LT
72 2 0.00 66.00 66.00
...
T1_Total_Damage T2_Total_Damage T3_Total_Damage T4_Total_Damage
38.05 28.76 1.23 4.03

Game is WIN
Total Enemies = 24
Average First-Shot Delay = 22.46
Average Kill Delay = 47.96
```

- Killed enemies are sorted by kill time, then by FD.
- On a **WIN** the summary shows the total number of enemies; on a **LOSS** it shows the killed and the alive (active + inactive) enemies. Averages are over the killed enemies.

---

## Project Structure

```
CastleDSProject.sln / .vcxproj
Demo_Main.cpp                 main()
Battle.h / Battle.cpp         Controller: loading, time step, result, output file, destructor
FileReading.h / .cpp          Input file parser (ReadInputFile)
Defs.h                        Shared constants and enums
Castle/                       Castle.*, Tower.* (reconstruction, ice, Wizard effects)
Enemies/                      Enemy.* (abstract), Fighter.*, Healer.*, Freezer.*, Stealth.*, Wizard.*
DSs/                          Node.h, Queue.h, LinkedList.h
ModeMenu/                     Menu.* (console menu: mode and test file)
GUI/                          GUI.* (provided)
CMUgraphicsLib/               Graphics library (provided, not modified)
TestFiles/                    Six test files and their output files
```

---

## Build and Run

**Requirements:** Windows and Visual Studio 2022 (Desktop development with C++).

1. Clone the repository and open `CastleDSProject.sln`.
2. Build and run (`F5`).
3. In the console choose the mode and a test file. In Interactive mode click in the GUI window to advance one time step; at the end click again to exit.

### Input file format

```
TH N TP REG      (4 lines, one per tower)
S TYP T H POW RLD REG
...
-1
```

| Field | Meaning |
|---|---|
| `TH` / `N` / `TP` / `REG` | Tower health / max enemies it shoots per step / tower power / its region (`A`-`D`) |
| `S` | Enemy ID |
| `TYP` | `1` Fighter, `2` Healer, `3` Freezer, `4` Stealth, `5` Wizard |
| `T` | Arrival time step |
| `H` / `POW` / `RLD` | Enemy health / power / reload period |
| `REG` | Region: `A`, `B`, `C` or `D` |

### Test files

| File | Towers (`TH` / `N` / `TP`) | Enemies | Mix (F / H / Z / S / W) | Arrivals | Result |
|---|---|---|---|---|---|
| `TestFile1.txt` | 110-130 / 2-3 / 10-14 | 24 | 5 / 3 / 2 / 9 / 5 | steps 1-50 | WIN |
| `TestFile2.txt` | 110-130 / 2-3 / 12-15 | 40 | 16 / 6 / 6 / 4 / 8 | steps 1-30 | LOSS |
| `TestFile3.txt` | 100-270 / 2-4 / 24-30 | 35 | 12 / 4 / 7 / 7 / 5 | steps 2-100 | WIN |
| `TestFile4.txt` | 480-520 / 5-6 / 38-42 | 50 | 20 / 7 / 9 / 6 / 8 | steps 1-80 | WIN |
| `TestFile5.txt` | 380-450 / 4-5 / 38-42 | 70 | 15 / 10 / 23 / 9 / 13 | steps 2-99 | WIN |
| `TestFile6.txt` | 1150-1250 / 9-10 / 85-95 | 40 | 10 / 10 / 0 / 10 / 10 | steps 0-156 | LOSS |

`F / H / Z / S / W` = Fighter / Healer / Freezer / Stealth / Wizard. `TestFile6.txt` has no Freezers and is the hardest case (very strong enemies against strong towers). The results are those recorded in the committed output files.

---

## Before Delivery (To Do)

- [ ] Demo video (up to 15 minutes) and the work distribution document
- [ ] Run all six files in both modes, with `ENABLE_reconstructionTowers` set to `1` and to `0`, and check the outputs
- [ ] Decide with the instructor: default value of `ENABLE_reconstructionTowers`, and whether the original single-line tower format must also be accepted
- [ ] Tune the reconstruction constants (10 / 50 / 15 are absolute values, not relative to each tower's health)
- [ ] Code cleaning: unused members (`AddEnemy`, `EnemyCount_Reg*`, `TotalEnemiesCount`), commented-out code, public arrays in `Battle`, the unused `DSs_Test` project

### Known behaviour to be aware of

- If the last enemy is killed in the same step in which the last tower falls, the game is counted as a **WIN**.
- The input file must contain four tower lines (one per region).

---

## Development Rules

- **No STL containers**, no external data-structure libraries, **no global variables**.
- One class per `.h`/`.cpp` pair (templates live in headers).
- `Enemy` is abstract; each type overrides its behaviour.
- An enemy is allocated once; lists hold pointers and `~Battle` frees each enemy once.

## Git Workflow

```
main    stable versions (end of each phase)
 └── dev    integration branch
      └── <member>/<feature>    one branch per task
```

1. Create your branch from `dev`, commit often, and push it.
2. When a piece of work is complete and builds, open a **Pull Request into `dev`**.
3. Before opening the PR (and before a new task): `git checkout dev`, `git pull`, return to your branch, `git merge dev`.
4. The team leader reviews and merges. `dev` is merged into `main` when a phase is finished.
