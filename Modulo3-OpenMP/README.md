# Parallel Partitioned Hash Join with Duplicates

SPM Modular Project – Module 3  
University of Pisa  
Academic Year 2025/2026

Student: Omar Yahya Saeed Saad Al-nadhari  

---

# Project Description

This project extends the implementation developed in Module 2 by introducing additional parallel implementations of the partitioned hash join algorithm using OpenMP.

The main objective is to study and compare different parallelization strategies and evaluate their scalability and performance on both uniform and skewed datasets.

The project includes:

- A sequential baseline implementation
- A parallel implementation using C++ threads
- An OpenMP loop-based implementation using `parallel for`
- An OpenMP task-based implementation using `tasks`

The experiments analyze both:
- Strong scalability
- Weak scalability

under different workload distributions.

---

# Project Structure

```text
Modulo3/
├── src/
│   ├── hashjoin_seq.cpp
│   ├── hashjoin_par.cpp
│   ├── hashjoin_omp_loop.cpp
│   └── hashjoin_omp_task.cpp
├── bin/
├── Makefile
├── README.md
└── report.pdf
```

## Start an Interactive SLURM Session

```bash
srun -p gpu-shared -w node09  --nodes=1  --ntasks=1  --cpus-per-task=8  --time=00:10:00  --pty bash
```

This command requests an interactive SLURM allocation on the `node09` compute node for a maximum duration of 10 minutes.

The requested resources are:

- `-p gpu-shared`: Selects the `gpu-shared` SLURM partition.
- `-w node09`: Requests the specific compute node named `node09`.
- `--nodes=1`: Allocates one compute node.
- `--ntasks=1`: Starts one process.
- `--cpus-per-task=8`: Allocates eight CPU cores to the process, allowing the program to use up to eight threads.
- `--time=00:10:00`: Sets the maximum allocation time to 10 minutes.
- `--pty bash`: Opens an interactive Bash shell on the allocated compute node.

After the interactive session starts, enter the project directory:

```bash
cd Modulo3
```

# Build and Execution Instructions

All commands in this README assume that the current working directory is the project root:

```bash
Modulo3/
```
### Building the Project:
## Compile the sequential implementation

```bash
g++ src/hashjoin_seq.cpp -std=c++17 -O3 -o bin/hashjoin_seq
```

This command compiles the sequential implementation and creates the executable: ```bin/hashjoin_seq```

The options mean:

- `g++`: Uses the GNU C++ compiler.
- `src/hashjoin_seq.cpp`: Specifies the source file.
- `-std=c++17`: Compiles the program using the C++17 standard.
- `-O3`: Enables a high level of compiler optimization.
- `-o bin/hashjoin_seq`: Specifies the output executable name and location.

## Compile the C++ threads implementation

```bash
g++ src/hashjoin_par.cpp -std=c++17 -O3 -pthread -o bin/hashjoin_par
```

This command compiles the manual C++ threads implementation and creates: ```bin/hashjoin_par```

The `-pthread` option enables POSIX thread support required by `std::thread` and links the necessary threading library.

---

## Compile the OpenMP loop-based implementation

```bash
g++ src/hashjoin_omp_loop.cpp -std=c++17 -O3 -fopenmp -o bin/hashjoin_omp_loop
```

This command compiles the OpenMP loop-based implementation and creates: ```bin/hashjoin_omp_loop```

The `-fopenmp` option enables OpenMP directives such as:
```cpp
#pragma omp parallel for
```
and links the OpenMP runtime library.

---
## Compile the OpenMP task-based implementation

```bash
g++ src/hashjoin_omp_task.cpp -std=c++17 -O3 -fopenmp -o bin/hashjoin_omp_task
```

This command compiles the OpenMP task-based implementation and creates: ```bin/hashjoin_omp_task```

The `-fopenmp` option is required to support OpenMP parallel regions, tasks, synchronization directives, and runtime functions.


---
## MakeFile
Clean previously compiled executables
```bash
make clean
```
This command removes the four existing executables from the bin/ directory.

### Compile all implementations:
```bash
make
```
This command compiles the following executables:
```bash
bin/hashjoin_seq
bin/hashjoin_par
bin/hashjoin_omp_loop
bin/hashjoin_omp_task
```
------------------------------------------------

## Command-Line Parameters

| Parameter | Description |
|---|---|
| `-nr NR` | Number of records generated for relation `R`. |
| `-ns NS` | Number of records generated for relation `S`. |
| `-seed SEED` | Seed used for deterministic and reproducible input generation. |
| `-max-key K` | Generates keys in the interval `[0, K)`. |
| `-p P` | Number of partitions. In the current implementation, it must be a power of two. |
| `-t T` | Number of worker threads used by the parallel implementations. |
| `-skew 0` | Generates a uniformly distributed dataset. |
| `-skew 1` | Generates a skewed dataset with uneven partition sizes. |
------------------------------------------------
## Basic Execution Commands

### Sequential implementation — uniform dataset

```bash
./bin/hashjoin_seq  -nr 1000000  -ns 1000000  -seed 42  -max-key 10000  -p 256  -skew 0
```
This command runs the sequential baseline on a uniformly distributed dataset.
The sequential implementation does not accept a thread-count parameter because it always runs with one thread.


### Sequential implementation — skewed dataset
```bash
./bin/hashjoin_seq  -nr 1000000  -ns 1000000  -seed 42  -max-key 10000  -p 256  -skew 1
```
This command runs the sequential baseline on the skewed dataset.


### C++ threads implementation — uniform dataset (Parallel)
```bash
./bin/hashjoin_par  -nr 1000000  -ns 1000000  -seed 42  -max-key 10000  -p 256  -t 8  -skew 0
```
This command runs the C++ threads implementation with eight worker threads on a uniform dataset.

### C++ threads implementation — skewed dataset

```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 10000 -p 256 -t 8 -skew 1
```
This command runs the C++ threads implementation with eight worker threads on a skewed dataset.

### OpenMP loop implementation — uniform dataset
```bash
./bin/hashjoin_omp_loop  -nr 1000000  -ns 1000000  -seed 42  -max-key 10000  -p 256  -t 8  -skew 0
```
This command runs the OpenMP ```parallel for``` implementation with eight threads and static scheduling on a uniform dataset.


### OpenMP loop implementation — skewed dataset
```bash
./bin/hashjoin_omp_loop  -nr 1000000  -ns 1000000  -seed 42  -max-key 10000  -p 256  -t 8  -skew 1
```
This command runs the OpenMP loop-based implementation with eight threads on a skewed dataset.


### OpenMP task implementation — uniform dataset
```bash
./bin/hashjoin_omp_task   -nr 1000000  -ns 1000000  -seed 42  -max-key 10000  -p 256  -t 8  -skew 0
```
This command runs the OpenMP task-based implementation with eight threads on a uniform dataset.

### OpenMP task implementation — skewed dataset
```bash
./bin/hashjoin_omp_task  -nr 1000000  -ns 1000000  -seed 42  -max-key 10000  -p 256  -t 8  -skew 1
```
This command runs the OpenMP task-based implementation with eight threads on a skewed dataset.
The skewed configuration is useful for evaluating the dynamic load-balancing behavior of OpenMP tasks.
-------------------------------------
# Strong Scalability Experiments

Strong scalability keeps the input size constant while increasing the number of threads.

The fixed input configuration is:

```text
NR = NS = 1,000,000
P = 256
Threads = 1, 2, 4, 8
```
## Sequential uniform baseline
```bash
./bin/hashjoin_seq -nr 1000000 -ns 1000000 -seed 42 -max-key 10000 -p 256 -skew 0
```
This command measures the sequential execution time used as the baseline for the uniform-dataset speedup calculations.

## Sequential skewed baseline
```bash
./bin/hashjoin_seq -nr 1000000 -ns 1000000 -seed 42 -max-key 10000 -p 256 -skew 1
```
This command measures the sequential execution time used as the baseline for the skewed-dataset speedup calculations.

## C++ threads — uniform dataset
```bash
for t in 1 2 4 8; do
    ./bin/hashjoin_par \
    -nr 1000000 -ns 1000000 \
    -seed 42 -max-key 10000 -p 256 \
    -t "$t" -skew 0
done
```
This loop runs the C++ threads implementation with 1, 2, 4, and 8 threads while keeping the input size fixed.

## OpenMP loop — uniform dataset
```bash
for t in 1 2 4 8; do
    ./bin/hashjoin_omp_loop \
    -nr 1000000 -ns 1000000 \
    -seed 42 -max-key 10000 -p 256 \
    -t "$t" -skew 0
done
```
This loop evaluates the strong scalability of the OpenMP loop-based implementation on the uniform dataset.

## OpenMP tasks — uniform dataset
```bash
for t in 1 2 4 8; do
    ./bin/hashjoin_omp_task \
    -nr 1000000 -ns 1000000 \
    -seed 42 -max-key 10000 -p 256 \
    -t "$t" -skew 0
done
```
This loop evaluates the strong scalability of the OpenMP task-based implementation on the uniform dataset.

## All parallel implementations — skewed dataset
```bash
for executable in hashjoin_par hashjoin_omp_loop hashjoin_omp_task; do
    for t in 1 2 4 8; do
        ./bin/"$executable" \
        -nr 1000000 -ns 1000000 \
        -seed 42 -max-key 10000 -p 256 \
        -t "$t" -skew 1
    done
done
```
This command runs all three parallel implementations with 1, 2, 4, and 8 threads on the fixed-size skewed dataset.

It produces twelve executions:
```text
3 implementations × 4 thread counts = 12 runs
```

-------------------------------------
## Correctness Tests
For inputs where both NR and NS are at most 500, the programs automatically execute the quadratic naive verifier.

The following values must match:
```text
join_count       == naive_join_count
checksum1        == naive_checksum1
checksum2        == naive_checksum2
```
### Sequential correctness test
```text
./bin/hashjoin_seq  -nr 100  -ns 120  -seed 42  -max-key 50  -p 8  -skew 0
```
This command compares the sequential partitioned hash join with the exact naive join on a small uniform dataset.

### C++ threads correctness test
```text
./bin/hashjoin_par  -nr 100  -ns 120  -seed 42  -max-key 50  -p 8  -t 4  -skew 0
```
This command verifies the C++ threads implementation using four threads.

### OpenMP loop correctness test
```text
./bin/hashjoin_omp_loop  -nr 100  -ns 120  -seed 42  -max-key 50  -p 8  -t 4  -skew 0
```
This command verifies the OpenMP loop implementation using four threads.

### OpenMP task correctness test
```text
./bin/hashjoin_omp_task  -nr 100  -ns 120  -seed 42  -max-key 50  -p 8  -t 4  -skew 0
```
This command verifies the OpenMP task implementation using four threads.

### Correctness test with skew
```text
./bin/hashjoin_omp_task  -nr 100  -ns 120  -seed 42  -max-key 50  -p 8  -t 4  -skew 1
```
This command verifies the OpenMP task implementation on a small skewed dataset.

All four implementations should produce identical values for:
```text
join_count
checksum1
checksum2
```
when executed with identical input parameters.
