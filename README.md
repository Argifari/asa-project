# Guilty Gear -Strive- Combo Optimizer (`asa-project`)

A computational experiment and C++ simulation engine that models the fighting game mechanics and frame data of **Sol Badguy** (*Guilty Gear -Strive-*) as a **Directed Acyclic Graph (DAG)** to find the optimal highest-damage combo route.

This repository compares five classic and metaheuristic algorithms: **Greedy**, **Breadth-First Search (BFS)**, **Depth-First Search (DFS)**, **Dynamic Programming (DP)**, and **Genetic Algorithm (GA)**.

---

## Key Features

* **Accurate Frame Data & Game Mechanics Modeling:** Incorporates *Startup Frames*, *Active/Recovery Frames*, *Hitstun*, multiplicative *Damage Proration*, and progressive *Hitstun Decay*.
* **State-Space DAG Transformation:** Uses temporal constraints (*Hitstun Decay* and *Proration* floor) to guarantee acyclic traversal during runtime, preventing infinite loops.
* **Software-Level Cache Flushing:** Implements a 32 MB dummy array allocation with `volatile` read operations (stepping by 64-byte cache lines) between benchmarks to enforce a **Cold Cache** environment and ensure unbiased `<chrono>` execution timing.
* **Modular C++ Architecture:** Separates JSON data parsing, core data models, and each algorithm into independent `.h`/`.cpp` modules.

---

## Benchmark Results (Cold Cache)

All tests were executed starting from **Close Slash (`c.S`)** on a dataset of 21 Sol Badguy moves (`solData.json`), compiled with GCC `g++ -O3` on Windows 11 (AMD Ryzen 5, 16 GB RAM).

| Algorithm | Max Damage | Route Length | Execution Time ($\mu s$) | Solution Quality | Paradigm |
| :--- | :---: | :---: | :---: | :---: | :--- |
| **Greedy** | 164 PTS | 2 hits | **0 $\mu s$** (< 1 $\mu s$) | Local Optimum | Deterministic |
| **DFS** | **258 PTS** | 12 hits | **0 $\mu s$** (< 1 $\mu s$) | **Global Optimum** | Deterministic |
| **BFS** | **258 PTS** | 12 hits | 3,015 $\mu s$ | **Global Optimum** | Deterministic |
| **DP** | **258 PTS** | 12 hits | 6,178 $\mu s$ | **Global Optimum** | Deterministic |
| **GA** | 199–204 PTS | 3–4 hits | 9,045 $\mu s$ | Near-Optimal | Stochastic |

### Optimal Route Discovered (BFS, DFS, DP — 258 Damage PTS)

```text
c.S -> 2S -> 5H -> 214S -> 5K -> 6S -> 214S -> 5K -> 6S -> 214S -> 2K -> 632146H
```

### Key Takeaways

* **Global Optimum:** BFS, DFS, and DP all converge on the exact same 12-hit route, validating the frame data link (`currHitstun >= 0`) and `DECAY_FACTOR` logic.
* **Why Greedy Fails:** Greedy immediately picks *Tyrant Rave* (`632146H`) for its high base damage (120 PTS), which has an empty `validCancel: []` list and drops the combo after 2 hits.
* **Why DFS Beats DP on Small Graphs:** DFS leverages the recursive *Call Stack* with pass-by-reference backtracking (`< 1 µs`), whereas DP incurs *Red-Black Tree* balancing and string-key allocation overhead from `std::map` on a 21-node graph.
* **Healthy Metaheuristic Convergence:** After enforcing graph topology checks (`std::find` on `validCancel`) inside the GA fitness function, GA reliably escapes Greedy's local optimum without violating game rules.

---

## Project Structure

```text
asa-project/
├── data/
│   └── solData.json          # 21-move Sol Badguy frame data & validCancel adjacency list
├── algoritma/
│   ├── json.hpp              # nlohmann/json single-header library
│   ├── model/                # Core structs (MoveData, State) & data loader
│   ├── greedy/               # Greedy Best-First implementation
│   ├── bfs/                  # Breadth-First Search implementation
│   ├── dfs/                  # Depth-First Search implementation
│   ├── dp/                   # Top-Down Dynamic Programming (Memoization)
│   └── ga/                   # Genetic Algorithm (Tournament Selection, Crossover, Mutation)
├── variables/                # Shared constants & helper declarations
└── main.cpp                  # Benchmark runner with chrono timing & flushCache()
```

---

## Getting Started

### Prerequisites

* C++ Compiler supporting **C++17** or newer (e.g., GCC `g++`, Clang, MSVC)

### Build & Run

Clone the repository and compile from the project root:

```bash
git clone https://github.com/Argifari/asa-project.git
cd asa-project

# Compile with -O3 optimization
g++ -O3 -std=c++17 main.cpp \
  algoritma/model/*.cpp \
  algoritma/greedy/*.cpp \
  algoritma/bfs/*.cpp \
  algoritma/dfs/*.cpp \
  algoritma/dp/*.cpp \
  algoritma/ga/*.cpp \
  -o combo_optimizer

# Run the benchmark
./combo_optimizer
```

---

## Roadmap (v2 Development)

* \[ \] **DP Optimization:** Replace `std::map<std::string, int>` with `std::unordered_map<uint64_t, int>` using bitwise state encoding (*bitmasking*).
* \[ \] **Centralized Transition Engine:** Unify `tryTransition()` across all algorithms with separated `initialProration` and `forcedProration`.
* \[ \] **Expanded Mechanics:** Add *Tension Gauge* (0–100), *Roman Cancel* (50% Tension), *Counter Hit* bonus hitstun, and *Wallbreak* detection.
* \[ \] **Multi-Character Scraper:** Python script to parse Dustloop Wiki frame data directly into JSON.
* \[ \] **Interactive Web Demo:** Compile the C++ engine to WebAssembly (Emscripten) and build a visual frame-timeline UI in Next.js.

---

## References & Links

* **Frame Data Source:** [Dustloop Wiki – Guilty Gear -Strive-](https://www.dustloop.com/wiki/index.php?title=Guilty_Gear_-Strive-)
* **Demo Video:** [YouTube Walkthrough](https://www.youtube.com/watch?v=Zqv-McBjwqU)
* **Author:** Muhammad Firdaus Argifari (`24060124130107`) — Department of Informatics, Universitas Diponegoro
