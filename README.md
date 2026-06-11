# Parallel Laplace Solver — MPI & OpenMP
**Course:** CS-435 Parallel and Distributed Processing | SEECS, NUST  
**Platform:** NUST RCMS Supercomputer (31-node Intel Xeon cluster)

A high-performance parallel implementation of the **2D Laplace heat-distribution solver** using the Jacobi iterative method. The project benchmarks two parallel paradigms — distributed memory (MPI) and shared memory (OpenMP) — on a real HPC cluster.

---

## Problem

Solve Laplace's equation over a 2D grid to compute steady-state heat distribution:

```
∇²u = 0
```

Boundary conditions: fixed temperatures on grid edges. The Jacobi method iteratively updates each interior cell as the average of its four neighbours until convergence.

---

## Implementations

### MPI (Distributed Memory)
- **1D Domain Decomposition:** Grid sliced into row-blocks; each process owns `N/P` rows
- **Halo Exchange:** Ghost rows exchanged between neighbours using `MPI_Sendrecv` to avoid deadlocks
- **Edge Safety:** `MPI_PROC_NULL` used for boundary processes

### OpenMP (Shared Memory)
- **Parallelization:** `#pragma omp parallel for collapse(2)` flattens nested 2D loops
- **Single-node baseline:** Runs on one compute node, all threads share memory space

---

## Project Structure

```
Taaha_Hashmi_HPC_Project/
├── CMakeLists.txt              # Top-level build config
├── src/
│   ├── main_mpi.cpp            # MPI implementation (C++98)
│   └── main_omp.cpp            # OpenMP implementation (C++98)
├── run_tests.sh                # Automated execution & data collection
├── cluster_map.sh              # Cluster hardware mapping via SSH
├── results.csv                 # Raw execution time data
├── cluster_data.csv            # Hardware telemetry from cluster nodes
├── laplace_performance_graph.png
└── Taaha_HPC_Report.pdf
```

---

## Build Instructions

> **Note:** Built and tested on NUST RCMS cluster (GCC 4.4.7). Compiled directly with `mpic++` and `g++` to bypass outdated CMake — see note below.

### Prerequisites
- MPI implementation (OpenMPI or MPICH)
- GCC with OpenMP support (`-fopenmp`)
- CMake 3.10+ *(optional, see note)*

### Compile Directly (Recommended for legacy clusters)

```bash
# MPI version
mpic++ -O2 -o laplace_mpi src/main_mpi.cpp

# OpenMP version
g++ -O2 -fopenmp -o laplace_omp src/main_omp.cpp
```

### CMake Build (Modern systems)

```bash
mkdir build && cd build
cmake ..
make
```

### Run

```bash
# MPI — 4 processes
mpirun -np 4 ./laplace_mpi

# OpenMP — 4 threads
OMP_NUM_THREADS=4 ./laplace_omp
```

---

## Cluster Environment

| Category | Details |
|---|---|
| Head Node | `afrit` (IP: 10.19.10.50) — restricted, no jobs run here |
| Compute Nodes | `compute-0-[0–6, 8–13, 16–19, 21–24, 26–28]` — Active |
| Offline Nodes | `compute-0-[7, 14, 15, 20, 25, 29, 30]` |
| CPU Architecture | Intel Xeon (x86_64) |
| RAM per Node | ~64 GB – 128 GB |
| Scheduler | PBS/Torque (bypassed via custom `cluster_map.sh` due to `qstat` group resolution errors) |

---

## Performance Results

All benchmarks run on `compute-0-5`, grid size **N=2000**, 1000 iterations.

### Execution Time (seconds)

| Cores / Threads | MPI Time (s) | OpenMP Time (s) |
|:-:|:-:|:-:|
| 1 | 0.0425 | 0.0557 |
| 2 | 0.0221 | 0.0440 |
| 4 | 0.0151 | 0.0383 |

### Speedup

| Cores / Threads | MPI Speedup | OpenMP Speedup |
|:-:|:-:|:-:|
| 2 | 1.92× | 1.27× |
| 4 | **2.81×** | 1.45× |

### Parallel Efficiency (N=2000, 4 cores)

| Implementation | Efficiency |
|---|---|
| MPI | ~70% |
| OpenMP | ~36% |

**MPI outperforms OpenMP** across all grid sizes and core counts. At 4 cores, MPI achieves near-linear scaling while OpenMP efficiency drops to 36% due to shared memory bandwidth contention.

---

## Bottleneck Analysis

**OpenMP — Memory Bandwidth**  
All threads compete for the same RAM bus. At higher thread counts, contention causes diminishing returns. The working set for N=2000 exceeds per-core cache capacity, forcing repeated main memory accesses.

**MPI — Communication Overhead**  
Performance ceiling is the halo exchange cost (network latency × boundary row size). For large grids this is negligible; for small grids communication overhead dominates computation time.

---

## Challenges & Resolutions

| Challenge | Resolution |
|---|---|
| SSH key rejection on head node (legacy `ssh-rsa`) | Forced algorithm with `-oHostKeyAlgorithms=+ssh-rsa` |
| GLIBC mismatch between local WSL build and cluster | Shifted entire build to HPC head node |
| GCC 4.4.7 — no C++11 support, `<chrono>` fails | Refactored to C++98; replaced timers with `MPI_Wtime` and `omp_get_wtime` |
| `qstat` PBS scheduler group resolution failure | Wrote custom `cluster_map.sh` to probe nodes directly via SSH |

---

## Key Takeaways

- MPI scales better than OpenMP for this workload because distributed processes eliminate memory bus contention entirely
- Shared memory parallelism (OpenMP) is limited by hardware memory bandwidth, not compute capacity
- Legacy HPC environments require careful toolchain management — C++98 compatibility and native compilation are often necessary

---

## Author

**Muhammad Taaha Hashmi**  
BE Electrical Engineering, SEECS NUST  
[linkedin.com/in/taahahashmi](https://linkedin.com/in/taahahashmi) | [github.com/TaahaHashmi](https://github.com/TaahaHashmi)
