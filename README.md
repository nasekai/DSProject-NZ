# Comparing Graph Representations in C++

**CSC-375 Data Structures Project — Nasir Cockhern and Zaid Al-Zaatreh**

This project compares two ways of representing the same Facebook friendship graph: an **adjacency matrix** and a **linked adjacency list**. We implement the representations in C++ using custom dynamic-array and linked-list classes based on our class materials.

Our goal is to explain how a storage choice affects construction time, connection checks, estimated memory requirements, and neighbor traversal. The program reads a local text file, builds both representations in RAM, runs the experiments, and prints the results in the terminal. No database server or graphical interface is required.

## Research question

**How do adjacency matrices and linked adjacency lists compare across four benchmarks?**

1. **Construction time:** time to allocate, initialize, and populate a complete graph representation.
2. **Individual connection-check time:** time to determine whether two users are directly connected.
3. **Estimated memory use:** calculated storage requirements for each representation.
4. **Neighbor traversal and summation time:** time to visit each node's neighbors and sum their IDs across the graph.

Neither representation is assumed to be best for every task. We compare their tradeoffs on the same dataset and computer.

## Dataset

The repository includes `facebook_combined.txt`, an edge-list file containing:

| Property | Value |
|---|---:|
| Users / vertices | 4,039 |
| Friendships / undirected edges | 88,234 |
| Node IDs | 0 through 4038 |
| Graph type | Undirected, unweighted |

Each pair of integers represents one friendship:

```text
0 1
0 2
1 3
```

These lines connect user 0 with users 1 and 2, and user 1 with user 3. IDs identify users; they are not counts of friends. Because the graph is undirected, each friendship is stored in both directions.

The input is a **dataset file**, not a database system. The program loads the connections into its own C++ data structures.

### Input assumptions

The current loader is designed for the included file:

- IDs are nonnegative integers and consecutive from zero. The program calculates the number of vertices as the largest ID plus one.
- Each connection is supplied once; the loader does not remove duplicates or reverse duplicates.
- The file is nonempty and contains valid integer pairs. There is no header or comment syntax.
- Isolated nodes cannot be declared separately in this edge-list format.

Negative IDs are rejected. Other malformed input can stop stream extraction without a detailed error. Sparse IDs, duplicate edges, and self-loops are not normalized, so arbitrary replacement datasets may need additional validation.

## Repository structure

| File | Responsibility |
|---|---|
| `main.cpp` | Loads the dataset, builds the representations, times operations, calculates storage estimates, and prints results. |
| `DynamicArray.h` | Custom templated array with indexing, resizing, copying, and cleanup. |
| `LinkedList.h` | Custom singly linked list with insertion, searching, traversal, copying, and cleanup. |
| `AdjacencyMatrix.h` | Graph representation using a dynamic array of dynamic integer arrays. |
| `AdjacencyList.h` | Graph representation using a dynamic array of linked neighbor lists. |
| `facebook_combined.txt` | Input connections shared by both representations. |
| `program` | Previously compiled executable; rebuild from source for your own operating system. |

The headers are included by `main.cpp`; they are not separate programs. Keep the source files and dataset together.

## Build and run

### Requirements

- A C++ compiler, such as GCC or Clang.
- A terminal. VS Code's integrated terminal works; VS Code itself is not the compiler.
- The source files and `facebook_combined.txt` in the project directory.

The commands below use C++17 and optimization level `-O2`. Use consistent compiler settings when comparing results, and record your compiler and machine when reporting measurements. Changing optimization settings can significantly change timings.

### Get the source

Download and extract the repository ZIP, or clone it:

```bash
git clone https://github.com/nasekai/DSProject-NZ.git
cd DSProject-NZ
```

### Linux or WSL Ubuntu

From the repository directory:

```bash
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o dsproject
./dsproject
```

### macOS, including Apple Silicon

With the Apple command-line developer tools installed:

```bash
clang++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o dsproject
./dsproject
```

If the compiler tools are missing, Apple's installer can be opened with `xcode-select --install`.

### Windows PowerShell with GCC available on PATH

```powershell
g++ -std=c++17 -O2 -Wall -Wextra -pedantic main.cpp -o program.exe
.\program.exe
```

If GCC was installed through MSYS2, use the configured terminal or ensure its compiler and runtime directory is on PATH. WSL users should use the Linux commands, even though their computer runs Windows.

**Run from the directory containing `facebook_combined.txt`.** The filename is hard-coded in `main.cpp`; this version does not accept a dataset path as a command-line argument.

Recompile after changing code. The program prints to the terminal and does not automatically create CSV files or a results directory. To save the output:

```bash
./dsproject > results.txt
```

In PowerShell:

```powershell
.\program.exe > results.txt
```

Use a different filename for each run if you want to preserve previous output.

## How the program works

### 1. Read the file to determine sizes

An `ifstream` reads the integer pairs. The first pass counts edges and tracks the largest node ID. Since this dataset starts at ID zero and has no gaps, `largest ID + 1` gives the number of users.

### 2. Return to the beginning and store the connections

`data.clear()` resets the stream's flags after reaching the end of the file; it does not erase the file. `data.seekg(0)` moves the reading position back to the beginning.

The program creates a `DynamicArray<edge>`. Each `edge` contains two integers, `u` and `v`. A second pass fills this shared input array.

This input array makes the construction comparison clearer: both representations receive connections already in RAM, so disk reading is outside the construction timers. It is not a third representation being benchmarked.

### 3. Construct the adjacency matrix

`AdjacencyMatrix matrix(users)` creates a square grid using `DynamicArray<DynamicArray<int>>` and initializes its cells to zero. For each friendship `(u, v)`, `addEdge` sets both `matrix[u][v]` and `matrix[v][u]` to 1.

The matrix allocates a cell for every pair of users, whether or not they are friends. It uses integer cells, not packed bits.

### 4. Construct the adjacency list

`AdjacencyList list(users)` creates an array of linked lists. Each list contains one user's neighbors. For each friendship `(u, v)`, `addEdge` inserts `v` into `u`'s list and `u` into `v`'s list.

Each linked entry contains a neighbor ID and a pointer to the next entry. New entries are inserted at the front. There are two neighbor entries per undirected edge: **176,468 entries** for this dataset.

For the three-edge example above, the lists become:

```text
0: 2 -> 1
1: 3 -> 0
2: 0
3: 1
```

These arrows connect linked-list entries; they do not describe additional graph edges.

### 5. Run the operations and print measurements

Both representations remain in memory while the program runs the connection and neighbor tests. Their destructors release allocated storage when the objects leave scope at program termination.

## Operations and experiments

The current program performs **one timed run per task per representation**. It does not automatically run seven trials, randomize questions, calculate medians, or alternate which representation goes first. The matrix is measured first in each timed comparison.

| Experiment | Work performed per representation | Output |
|---|---|---|
| Construction | One complete allocation, initialization, and population | Total milliseconds |
| Connection checks | One `hasEdge` call for each of the 88,234 input edges | Total milliseconds, average nanoseconds per check, connections found |
| Estimated storage | Evaluate formulas using counts and `sizeof` | Bytes |
| Neighbor traversal | One `sumNeighbors` call for each of the 4,039 users | Total milliseconds and sum of neighbor IDs |

### Construction timing

The timer starts before constructing the representation and stops after all input edges have been added. File reading, output, and destruction are outside this timing. Both the constructor and the `addEdge` loop contribute to the measured duration.

### Connection checks

`hasEdge(u, v)` returns whether a direct connection exists:

- The matrix reads the requested cell.
- The adjacency list searches the linked list belonging to `u` for the value `v`.

Every tested pair comes from the input, so all expected answers are **true**. There is no missing-connection test in this version. The program uses the returned Boolean:

```cpp
if (matrix.hasEdge(edges[i].u, edges[i].v)) {
    foundMatrixCon++;
}
```

The list uses the equivalent condition. This counts successful lookups rather than merely counting attempted questions. Both counts should be **88,234** for the included dataset.

The average is calculated as:

```text
average nanoseconds per check = total elapsed nanoseconds / number of edges
```

It is a batch average, not a separate clock measurement around each individual call. Loop, counter, and method overhead are included in the batch timing.

### Neighbor traversal and summation

The timed method is `sumNeighbors(u)`, not `getNeighbors(u)`.

- The matrix scans row `u` and adds each column ID whose cell is 1.
- The list uses `getFirst` and `getNext` to visit its neighbor entries and add their IDs.

For neighbors `5, 2, 1`, the returned sum is **8**, even though there are only **3 neighbors**. The program adds these results across all users, then prints the total outside the timer. The expected total for this dataset is **354,610,761** for both representations.

The printed total is a sum of IDs, not a count of people or friendships. Matching totals provide a useful consistency check, but do not prove that every neighbor set is correct: different sets can have the same sum.

Both classes also have `getNeighbors` methods that display neighbors. Those printing methods are not used by the timed neighbor experiment.

### Estimated memory requirements

The program calculates these estimates:

```text
Matrix:
V * V * sizeof(int)
+ V * sizeof(DynamicArray<int>)
+ sizeof(DynamicArray<DynamicArray<int>>)

List:
sizeof(DynamicArray<LinkedList<int>>)
+ V * sizeof(LinkedList<int>)
+ 2 * E * sizeof(Node<int>)
```

Here, `V` is the number of users and `E` is the number of undirected friendships. `sizeof` returns a size in bytes. `size_t` is an unsigned integer type used for sizes; its width depends on the platform, so it is not always eight bytes.

These formulas count the main storage components, including object padding included by `sizeof`. They are **not exact process-RAM measurements**. They exclude allocator bookkeeping, fragmentation, the shared edge array, and some small implementation details such as enclosing graph fields and a nested fallback object's allocation. The estimates do not measure peak memory or temporary memory while executing a method.

## Interpreting performance

Let `d(u)` denote the number of neighbors of node `u`.

| Property or operation | Adjacency matrix | Linked adjacency list |
|---|---|---|
| Storage growth | O(V²) | O(V + E) |
| Construction work | O(V² + E) | O(V + E) |
| Connection check | O(1) | O(d(u)) worst case |
| Traverse one user's neighbors | O(V) | O(d(u)) |
| Traverse neighbors of all users | O(V²) | O(V + E) |

These describe growth rates, not exact timings. Bounds checks, cache behavior, allocations, input order, compiler settings, and background activity affect measured times.

The Facebook graph is sparse: only a small fraction of possible user pairs are connected. An adjacency list can therefore avoid much of the matrix's storage and row-scanning work. A matrix, however, supports direct access when checking one particular pair.

**Our question is about tradeoffs, not a universal winner.** A different graph density, workload, or implementation could change the results.

## Results in the project presentation

The supplied presentation reports the following single-run results:

| Measurement | Adjacency matrix | Adjacency list |
|---|---:|---:|
| Construction | 115.269 ms | 3.385 ms |
| Average connection check | 20.83 ns/op | 175.114 ns/op |
| Estimated storage | 65,318,740 bytes | 2,888,144 bytes |
| Neighbor traversal and summation | 85.817 ms | 1.144 ms |

These are presentation figures, not guaranteed output from a new run. The deck does not specify the machine, compiler flags, or exact code revision used to produce them. In particular, its connection timings have not been independently confirmed to come from the corrected Boolean-consuming loops. Rerun the current code and record the environment before treating those figures as reproducible benchmark evidence.

One millisecond is 1/1,000 second. One nanosecond is 1/1,000,000,000 second. For time and storage comparisons, a smaller value means less time or space for the measured task.

## Limitations

- **Single measurements:** no repeated trials, medians, variability estimates, or confidence intervals.
- **Fixed execution order:** the matrix is measured first, so timing conditions are not fully balanced.
- **Only existing connections:** the lookup experiment does not characterize unsuccessful searches.
- **Estimated storage:** formulas do not include all runtime or allocation overhead.
- **Limited validation:** successful-lookup counts and matching sums are not exhaustive correctness tests, and the program does not automatically assert their expected values.
- **Dataset-specific input handling:** duplicate or malformed records and nonconsecutive IDs need more careful handling for other datasets.
- **Integer limits:** the neighbor sums and some intermediate size calculations use `int`; much larger datasets could overflow them.
- **Implementation-specific findings:** the matrix uses integer cells and custom row arrays; a byte matrix, bit-packed matrix, or different neighbor structure would be a different experiment.

## Troubleshooting

**`Can't open file`**

Run from the repository directory and confirm that `facebook_combined.txt` is present with that exact name. The program looks in the working directory, not automatically beside the executable.

**`g++` or `clang++` is not found**

The compiler is missing or not on PATH. Configure your installed compiler or use its appropriate terminal. VS Code alone does not supply a C++ compiler.

**The executable does not run on a teammate's computer**

Compile the source on that computer. A Windows, Linux, or macOS executable is not generally interchangeable. A file named `.exe` compiled inside WSL is still a Linux executable; the name does not change its format.

**Results differ between machines or runs**

This is expected. Compare both representations on the same machine using the same compiler flags. Keep results from different computers separate and record their environments.

**Connection timing is zero or unexpectedly tiny**

Use the latest code, which consumes `hasEdge` results. Earlier code ignored the result and incremented the counter unconditionally, allowing unused work to be removed by optimization. Clock resolution and the workload also affect very short measurements.

## Learning and presentation guide

A useful explanation order is:

1. Explain nodes, edges, and undirected friendships.
2. Describe why file loading is separated from construction.
3. Draw a tiny graph as a matrix and as linked neighbor lists.
4. Trace `addEdge`, `hasEdge`, and `sumNeighbors` in both representations.
5. Identify exactly what each timer includes.
6. Explain the storage formulas and why they are estimates.
7. Interpret the results alongside the limitations.

The main distinction to remember: **the matrix stores information for every possible pair; the linked list stores entries for actual neighbors.**

## Resources and acknowledgments

- CSC-375 class materials, including the dynamic-array and Linked List V2 classes.
- The Graph Representations Lab and its Facebook dataset used during the project.
- [GeeksforGeeks adjacency-matrix implementation reference](https://www.geeksforgeeks.org/cpp/cpp-program-to-implement-adjacency-matrix/), listed in the project presentation.
- AI assistance for understanding timing with `<chrono>` and storage estimation with `sizeof`, as acknowledged in the presentation. AI was also used during earlier planning and prototyping and to help draft this documentation; the current repository uses the class-based implementation described above.

Possible extensions include repeated measurements, unsuccessful-lookup tests, stronger correctness checks, and more complete memory accounting. These are future improvements, not features claimed by the current program.
