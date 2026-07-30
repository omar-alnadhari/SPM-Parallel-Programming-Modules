# SPM Modular Project – Modulo1

University of Pisa  
Academic Year 2025/2026

Student: Omar Yahya Saeed Saad Al-nadhari  

## Overview
This project implements the partition mapping kernel used in a partitioned hash join with duplicates.

Given an input array of `N` 64-bit keys (`uint64_t`), the program maps each key to a partition identifier in the range `[0, P)`.

The project includes:
- a baseline scalar version
- a GCC auto-vectorized version
- a manual AVX2 intrinsics version
- a small correctness-check program for element-by-element comparison

## Project Structure
```text
modulo1/
├── src/
│   ├── main.cpp
│   ├── avx2.cpp
│   └── compare_small.cpp
├── Makefile
├── README.md
└── report.pdf
```

## Build and Run Commands

### Reserve an interactive SLURM session on node09

```bash
srun -p gpu-shared -w node09 --nodes=1 --ntasks=1 --cpus-per-task=8 --time=00:10:00 --pty bash
```

Opens an interactive shell on `node09` for 10 minutes using 8 CPU cores.

---

### Reserve any available node

```bash
srun -p gpu-shared --nodes=1 --ntasks=1 --cpus-per-task=8 --time=00:10:00 --pty bash
```

Opens an interactive shell on any available node in the `gpu-shared` partition.

---

### Check the current node

```bash
hostname
```

Prints the name of the node where the commands are running.

---

## Build the project
### Build the plain C++ version (Manualy): 

```bash
g++ src/main.cpp -std=c++17 -O3 -o bin/plain
```
This compiles main.cpp as the plain optimized C++ version.

### Build the scalar baseline version (Manualy):
```bash
g++ src/main.cpp -std=c++17 -O3 -fno-tree-vectorize -o bin/baseline
```
This compiles main.cpp with GCC auto-vectorization disabled.

### Build the GCC auto-vectorized version (Manualy):
```bash
g++ src/main.cpp -std=c++17 -O3 -march=native -fopt-info-vec-all=build/autovec_report.txt -o bin/autovec
```
This compiles main.cpp with GCC auto-vectorization enabled and generates the vectorization report.

### Build the manual AVX2 version (Manualy):
```bash
g++ src/avx2.cpp -std=c++17 -O3 -mavx2 -o bin/avx2
```
This compiles the manual AVX2 implementation.

## Manual Clean Command

```bash
rm -f bin/plain bin/baseline bin/autovec bin/avx2 bin/compare_small build/autovec_report.txt
```

### Build using the Makefile:
```bash
make clean
make
```
This removes old binaries and rebuilds the main project executables.


---

### Build the correctness-check program

```bash
g++ src/compare_small.cpp -std=c++17 -O3 -mavx2 -o bin/compare_small
```

Builds the element-by-element correctness comparison program.

---

### Run the correctness check

```bash
./bin/compare_small 17 256 42
```

Compares the scalar output and the AVX2 output element by element.

---

### Check GCC auto-vectorization report

```bash
grep -E "optimized|missed|vectorized" build/autovec_report.txt
```

Shows the important GCC vectorization messages.

---

## Local Run Commands inside the SLURM Interactive Session

### Run baseline with 10 million keys

```bash
./bin/baseline 10000000 256 42
```

Runs the scalar baseline version.

---

### Run GCC auto-vectorized version with 10 million keys

```bash
./bin/autovec 10000000 256 42
```

Runs the GCC auto-vectorized version.

---

### Run manual AVX2 version with 10 million keys

```bash
./bin/avx2 10000000 256 42
```

Runs the manual AVX2 version.

---

### Run baseline with 20 million keys

```bash
./bin/baseline 20000000 256 42
```

Runs the scalar baseline version with a larger input.

---

### Run GCC auto-vectorized version with 20 million keys

```bash
./bin/autovec 20000000 256 42
```

Runs the GCC auto-vectorized version with a larger input.

---

### Run manual AVX2 version with 20 million keys

```bash
./bin/avx2 20000000 256 42
```

Runs the manual AVX2 version with a larger input.

---

### Exit the compute node

```bash
exit
```

Exits the interactive SLURM session.

---

## Direct SLURM Run Commands

### Direct baseline run

```bash
srun -p gpu-shared -w node09 --nodes=1 --ntasks=1 --cpus-per-task=8 --time=00:10:00 ./bin/baseline 10000000 256 42
```

Runs the baseline version directly on `node09`.

---

### Direct GCC auto-vectorized run

```bash
srun -p gpu-shared -w node09 --nodes=1 --ntasks=1 --cpus-per-task=8 --time=00:10:00 ./bin/autovec 10000000 256 42
```

Runs the GCC auto-vectorized version directly on `node09`.

---

### Direct manual AVX2 run

```bash
srun -p gpu-shared -w node09 --nodes=1 --ntasks=1 --cpus-per-task=8 --time=00:10:00 ./bin/avx2 10000000 256 42
```

Runs the manual AVX2 version directly on `node09`.

---




