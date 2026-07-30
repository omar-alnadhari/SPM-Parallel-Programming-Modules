# SPM Modular Project – Modulo2

University of Pisa  
Academic Year 2025/2026

Student: Omar Yahya Saeed Saad Al-nadhari  

## Overview
This project implements a partitioned hash join with duplicates, starting from the provided sequential reference code and extending it with a parallel version based on C++ threads.

The implementation uses the partition mapping function developed in Modulo1. The final output consists of:
- `join_count`
- `checksum1`
- `checksum2`

These values are used to verify correctness.

## Project Structure
```text
Modulo2/
├── src/
│   ├── hashjoin_seq.cpp
│   └── hashjoin_par.cpp
├── bin/
├── README.md
└── report.pdf
```



## Build Instructions

#### Cluster Reservation
```bash
srun -p gpu-shared -w node09 --nodes=1 --ntasks=1 --cpus-per-task=16 --time=00:10:00 --pty bash -i
```
This command reserves one process with 16 CPUs on ```node09``` for a maximum of 10 minutes and opens an interactive Bash shell inside the compute node.
#### Sequential version

```bash
g++ src/hashjoin_seq.cpp -std=c++17 -O3 -o bin/hashjoin_seq
```
This command compiles the sequential implementation using the C++17 standard and optimization level O3. The generated executable is stored as bin/hashjoin_seq.

#### Parallel version
```bash
g++ src/hashjoin_par.cpp -std=c++17 -O3 -pthread -o bin/hashjoin_par
```
This command compiles the parallel implementation using the C++17 standard and optimization level O3. The -pthread option enables support for C++ threads, and the generated executable is stored as bin/hashjoin_par.

## Running the Programs

### Sequential version
```bash
./bin/hashjoin_seq -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256
```

### Parallel version
```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 4
```

## Meaning of the Parameters
- `-nr` : number of records in relation `R`
- `-ns` : number of records in relation `S`
- `-seed` : deterministic seed used to generate the input data
- `-max-key` : keys are generated in the range `[0, max-key)`
- `-p` : number of partitions
- `-t` : number of threads (parallel version only)


## Correctness Checks

### Small input check
The small input also activates the naive all-pairs verifier because both relations contain fewer than 500 records.
#### Sequential:
```bash
./bin/hashjoin_seq -nr 5 -ns 8 -seed 13 -max-key 8 -p 4
```
This command runs the sequential implementation on a very small dataset. The program also executes the naive verifier and prints its expected result.
#### Parallel:
```bash
./bin/hashjoin_par -nr 5 -ns 8 -seed 13 -max-key 8 -p 4 -t 2
```
This command runs the parallel implementation on the same small dataset using two worker threads.

The sequential, parallel, and naive results should have identical join counts and checksums.

### Large input check
The large input check compares the optimized sequential and parallel implementations without running the expensive naive verifier.
#### Sequential:
```bash
./bin/hashjoin_seq -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256
```
This command runs the sequential correctness baseline using one million records in each relation and 256 partitions.
#### Parallel:
```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 4
```
This command runs the parallel implementation on exactly the same input using four worker threads.

The following values must match between the two versions:
```bash
join_count
checksum1
checksum2
```
The execution times are expected to be different.

## Performance Experiments
### Strong scalability
Strong scalability keeps the input size fixed while increasing the number of worker threads.

The goal is to measure whether the execution time decreases when more threads are used for the same workload.
```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 1
```
Runs the parallel implementation with one worker thread.
```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 2
```
Runs the same fixed workload using two worker threads.
```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 4
```
Runs the same fixed workload using four worker threads.
```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 8
```
Runs the same fixed workload using eight worker threads.

The speedup is calculated as:
```bash
Speedup = Sequential execution time / Parallel execution time
```
### Weak scalability
Weak scalability increases the input size together with the number of threads.

The goal is to keep the amount of work per thread approximately constant. In an ideal weak scalability experiment, the execution time should remain approximately constant.
```bash
./bin/hashjoin_par -nr 250000 -ns 250000 -seed 42 -max-key 65536 -p 256 -t 1
```
Runs the first weak scalability experiment using one thread and 250,000 records per relation.
```bash
./bin/hashjoin_par -nr 500000 -ns 500000 -seed 42 -max-key 65536 -p 256 -t 2
```
Doubles both the input size and the number of threads.
```bash
./bin/hashjoin_par -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -t 4
```
Runs the experiment using four threads and one million records per relation.
```bash
./bin/hashjoin_par -nr 2000000 -ns 2000000 -seed 42 -max-key 65536 -p 256 -t 8
```

Runs the experiment using eight threads and two million records per relation.

Each performance experiment reported in the final report was repeated three times, and the median execution time was used.

## Notes
- The sequential version is the correctness baseline.
- The parallel version keeps the same overall algorithmic structure and parallelizes the local join phase across partitions using C++ threads.
- The reported times in the final report are based on the median of three runs.