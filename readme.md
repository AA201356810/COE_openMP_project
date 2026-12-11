# OpenMP PageRank Implementation & Benchmark

A C++23 implementation of the PageRank algorithm designed to benchmark and compare serial execution against OpenMP parallelization using both **static** and **dynamic** scheduling. The implementation supports dangling nodes and tracks convergence using a maximum rank difference tolerance.

## Project Structure

Before running the program, ensure your project directory includes the **`data_sets`** and **`output`** folders in the same working directory from which you run the executable:

```text
COE_openMP_project/
├── CMakeLists.txt
├── main.cpp
├── Page_Rank.cpp
├── Page_Rank.h
├── data_sets/                  # REQUIRED: Place input graph files here
│   ├── pr_s10k_100k.txt
│   ├── pr_s100k_1m.txt
│   ├── pr_s500k_5m.txt
│   ├── pr_u10k_100k.txt
│   ├── pr_u100k_1m.txt
│   ├── pr_u500k_5m.txt
│   └── test_graph_no_dangling.txt
└── output/                     # REQUIRED: Benchmark timing results are saved here
```

### Required Directories
* **`data_sets/`**: The program reads graph files directly from this directory. If the folder or the selected dataset file is missing, the program will exit with an error.
* **`output/`**: The program appends execution times (in seconds) to `.txt` files inside this directory. **This folder must be created manually before running the program**, otherwise the results will fail to save.

## Input File Format

Graph files placed in `data_sets/` should follow this format:
* Lines starting with `#` are treated as comments and skipped.
* The first non-comment line must contain `<number_of_nodes> <number_of_edges>`.
* Subsequent lines represent directed edges as `<source_node> <destination_node>` (0-indexed).

## Algorithm Parameters

Default parameters are defined in `Page_Rank.h`:
* **Max Iterations:** `200`
* **Damping Factor:** `0.85`
* **Convergence Tolerance:** `1e-6`
* **Dynamic Scheduling Chunk Size:** `64` (defined in `Page_Rank.cpp`)

## Prerequisites

* A C++23-compatible compiler with OpenMP support (e.g., `g++`, `clang++`).
* CMake (version 4.4 or as configured in `CMakeLists.txt`).

## Compilation

### Option 1: Using CMake (Recommended)
Run the following commands from the project root directory:

```bash
mkdir -p build output data_sets
cmake -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build
```

### Option 2: Compiling Directly with `g++`
If you prefer to compile without CMake:

```bash
mkdir -p output data_sets
g++ -std=c++23 -O3 -fopenmp main.cpp Page_Rank.cpp -o COE_openMP_project
```

## Usage

Run the compiled executable from the **project root directory** (so it can locate `data_sets/` and `output/`):

```bash
./build/COE_openMP_project
```

### Interactive Menu

When launched, the program presents two modes:

1. **Full Test (`[1]`)**
   * Automatically runs datasets `1` through `6`.
   * Executes **5 runs** for each configuration:
     * Serial (single thread)
     * OpenMP Static scheduling with `1, 2, 4, 8, 16, 24` threads
     * OpenMP Dynamic scheduling (chunk size `64`) with `1, 2, 4, 8, 16, 24` threads
2. **Specific Experiment (`[2]`)**
   * Prompts you to choose:
     * **Scheduling:** `[1] Static` or `[2] Dynamic`
     * **Thread Count:** Any positive integer
     * **Dataset:**
       * `[1]` Skewed — 10k nodes, 100k edges (`pr_s10k_100k.txt`)
       * `[2]` Skewed — 100k nodes, 1M edges (`pr_s100k_1m.txt`)
       * `[3]` Skewed — 500k nodes, 5M edges (`pr_s500k_5m.txt`)
       * `[4]` Uniform — 10k nodes, 100k edges (`pr_u10k_100k.txt`)
       * `[5]` Uniform — 100k nodes, 1M edges (`pr_u100k_1m.txt`)
       * `[6]` Uniform — 500k nodes, 5M edges (`pr_u500k_5m.txt`)
       * `[7]` Test set (`test_graph_no_dangling.txt`)

## Output

* **Console:** Displays the number of iterations until convergence, final maximum rank change, the highest-ranked node ID and its rank, the total sum of ranks, and the execution time.
* **Files (`output/`):** Appends the elapsed execution time (in seconds) to a corresponding file named `<dataset>_<mode>.txt` (e.g., `output/pr_s10k_100k_static_8_threads.txt`), making it easy to import into Excel or Python for plotting.