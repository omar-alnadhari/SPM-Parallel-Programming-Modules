# Distributed Partitioned Hash Join with Duplicates using MPI

SPM Modular Project – Module 4  
University of Pisa  
Academic Year 2025/2026

Student: Omar Yahya Saeed Saad Al-Nadhari  


---

## Project Description

This project implements a distributed-memory version of the partitioned hash join algorithm using MPI.

The implementation keeps the same input generation scheme, partition mapping function, and correctness checks used in the previous modules. Each MPI process handles a subset of partitions according to its rank, and partial results are combined using `MPI_Reduce`.

The goal is to evaluate the behavior of the algorithm in a distributed-memory environment and study the trade-off between local computation and MPI communication.

---

## Project Structure

```text
Modulo4/
├── src/
│   ├── hashjoin_seq.cpp
│   └── hashjoin_mpi.cpp
├── bin/
├── Makefile
├── README.md
└── report.pdf
```

---

## Source Files

### `hashjoin_seq.cpp`

Sequential baseline implementation of the partitioned hash join algorithm.  
It is used for correctness comparison and as the reference baseline.

### `hashjoin_mpi.cpp`

MPI implementation of the partitioned hash join algorithm.

Each MPI process processes only the partitions assigned to its rank.  
The partial results are combined using `MPI_Reduce`.

The MPI output includes:

- `join_count`
- `checksum1`
- `checksum2`
- `local_join_time`
- `communication_time`
- `total_time`

---

## Build Instructions

A `Makefile` is provided to compile both the sequential and MPI implementations.

To compile:

```bash
make
```

This creates the following executables:

```text
bin/hashjoin_seq
bin/hashjoin_mpi
```

To remove compiled files:

```bash
make clean
```

Manual compilation commands:

```bash
g++ src/hashjoin_seq.cpp -std=c++17 -O3 -o bin/hashjoin_seq
mpic++ src/hashjoin_mpi.cpp -std=c++17 -O3 -o bin/hashjoin_mpi
```

---
## Reserve 8 Nodes on the Cluster
```bash
srun -p normal -N 8 -n 8 --ntasks-per-node=1 --time=00:10:00 --pty bash -i
```
This command requests an interactive SLURM allocation on the normal partition using 8 compute nodes and 8 tasks, with one task assigned to each node, for 10 minutes.

## Running the Programs

Sequential version:

```bash
./bin/hashjoin_seq -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
```

MPI version with 4 processes:

```bash
mpirun -np 4 ./bin/hashjoin_mpi -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
```

Example allocation on the cluster:

```bash
srun -p normal -N 8 -n 8 --time=00:40:00 --pty bash
cd ~/Modulo4
```

Then run:

```bash
mpirun -np 8 ./bin/hashjoin_mpi -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
```

---

## Parameters

| Parameter | Description |
|---|---|
| `-nr` | Number of records in relation R |
| `-ns` | Number of records in relation S |
| `-seed` | Deterministic random seed |
| `-max-key` | Maximum generated key |
| `-p` | Number of partitions |
| `-skew` | Dataset type: `0` uniform, `1` skewed |

---

## Correctness Check

Correctness is verified using:

- `join_count`
- `checksum1`
- `checksum2`

For small inputs, the program also prints naive verification values.

Example:

```bash
mpirun -np 2 ./bin/hashjoin_mpi -nr 100 -ns 120 -seed 42 -max-key 32 -p 8 -skew 0
```

The MPI output values:

```text
join_count
checksum1
checksum2
```

should match:

```text
naive_join_count
naive_checksum1
naive_checksum2
```

---

## Strong Scaling Experiment

Strong scaling uses a fixed input size:

```text
NR = 1000000
NS = 1000000
P  = 256
```

Commands:

```bash
mpirun -np 1 ./bin/hashjoin_mpi -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
mpirun -np 2 ./bin/hashjoin_mpi -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
mpirun -np 4 ./bin/hashjoin_mpi -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
mpirun -np 8 ./bin/hashjoin_mpi -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
```

---

## Weak Scaling Experiment

Weak scaling increases the input size with the number of MPI processes:

| MPI Processes | NR | NS |
|---:|---:|---:|
| 1 | 250000 | 250000 |
| 2 | 500000 | 500000 |
| 4 | 1000000 | 1000000 |
| 8 | 2000000 | 2000000 |

Commands:

```bash
mpirun -np 1 ./bin/hashjoin_mpi -nr 250000 -ns 250000 -seed 42 -max-key 65536 -p 256 -skew 0
mpirun -np 2 ./bin/hashjoin_mpi -nr 500000 -ns 500000 -seed 42 -max-key 65536 -p 256 -skew 0
mpirun -np 4 ./bin/hashjoin_mpi -nr 1000000 -ns 1000000 -seed 42 -max-key 65536 -p 256 -skew 0
mpirun -np 8 ./bin/hashjoin_mpi -nr 2000000 -ns 2000000 -seed 42 -max-key 65536 -p 256 -skew 0
```

---

## Notes

- The MPI implementation uses deterministic input generation.
- Each MPI process generates the same input relations but processes only the partitions assigned to its rank.
- Partial results are combined using `MPI_Reduce`.
- The measured output includes local join time, communication time, and total execution time.
- The detailed experimental results and discussion are included in `report.pdf`.