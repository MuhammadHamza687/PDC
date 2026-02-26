# Parallel Merge Sort Lab - Complete Implementation

## 📋 Overview

This lab implements **Merge Sort** using four different approaches:
1. **Sequential C Implementation** (Baseline)
2. **Shared Memory Parallelism** using OpenMP
3. **Distributed Memory Parallelism** using MPI (Single Machine)
4. **Distributed System** using MPI (Multiple Machines)

## 📁 Project Structure

```
MergeSort/
├── sequential_mergesort.c    # Part 1: Sequential baseline
├── openmp_mergesort.c         # Part 2: OpenMP parallel version
├── mpi_mergesort.c            # Part 3: MPI distributed version
├── Makefile                   # Build automation
├── README.md                  # This file
└── results/                   # Performance results (create this)
```

## 🛠️ Prerequisites

### Required Software:
- **GCC Compiler** (with OpenMP support)
- **MPI Implementation** (MS-MPI for Windows, OpenMPI for Linux)
- **Make** utility

### Installation on Windows:
1. Install MinGW-w64 or use WSL
2. Install MS-MPI: https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi
3. Add MPI to PATH

### Installation on Linux:
```bash
sudo apt-get update
sudo apt-get install gcc make
sudo apt-get install openmpi-bin openmpi-common libopenmpi-dev
```

## 🚀 Compilation

### Compile All Versions:
```bash
make all
```

### Compile Individual Versions:
```bash
make sequential   # Sequential version only
make openmp       # OpenMP version only
make mpi          # MPI version only
```

## ▶️ Execution

### Part 1: Sequential Merge Sort
```bash
# Syntax: ./sequential_mergesort [array_size]
./sequential_mergesort 100000
./sequential_mergesort 1000000
```

### Part 2: OpenMP Parallel Merge Sort
```bash
# Syntax: ./openmp_mergesort [array_size] [num_threads]
./openmp_mergesort 100000 2    # 2 threads
./openmp_mergesort 100000 4    # 4 threads
./openmp_mergesort 100000 8    # 8 threads
./openmp_mergesort 1000000 4   # 1M elements, 4 threads
```

### Part 3: MPI Parallel Merge Sort (Single Machine)
```bash
# Syntax: mpirun -np [processes] ./mpi_mergesort [array_size]
mpirun -np 2 ./mpi_mergesort 100000    # 2 processes
mpirun -np 4 ./mpi_mergesort 100000    # 4 processes
mpirun -np 8 ./mpi_mergesort 100000    # 8 processes
mpirun -np 4 ./mpi_mergesort 1000000   # 1M elements
```

### Part 4: MPI Distributed Execution (Two Machines)

#### Setup for Distributed Execution:

**Step 1: Configure SSH (Linux/Mac)**
```bash
# On both machines, enable passwordless SSH
ssh-keygen -t rsa
ssh-copy-id user@machine2
```

**Step 2: Create Hostfile**
Create a file named `hostfile`:
```
machine1 slots=2
machine2 slots=2
```

**Step 3: Run Distributed MPI**
```bash
# Run across two machines
mpirun -np 4 --hostfile hostfile ./mpi_mergesort 1000000

# Or specify hosts directly
mpirun -np 4 --host machine1:2,machine2:2 ./mpi_mergesort 1000000
```

**For Windows with MS-MPI:**
```bash
# Register both machines
mpiexec -register

# Run distributed
mpiexec -n 4 -hosts 2 machine1 2 machine2 mpi_mergesort.exe 1000000
```

## 🧪 Testing

### Quick Test (All Versions):
```bash
make test
```

### Large Dataset Test (1M elements):
```bash
make test-large
```

### Comprehensive Benchmark:
```bash
make benchmark
```
This will test all configurations and save results to `benchmark_results.txt`

## 📊 Performance Analysis Template

### Data Collection Guide

Run each configuration 3-5 times and record the average execution time.

#### Test Configuration:
- **Array Size**: 1,000,000 elements
- **CPU**: [Your CPU Model]
- **Cores**: [Number of Physical Cores]
- **RAM**: [Your RAM Size]
- **OS**: [Your Operating System]

### Performance Results Table

| Version | Threads/Processes | Time (sec) | Speedup | Efficiency |
|---------|-------------------|------------|---------|------------|
| Sequential | 1 | _____s | 1.00x | 100% |
| OpenMP | 2 | _____s | _____x | _____% |
| OpenMP | 4 | _____s | _____x | _____% |
| OpenMP | 8 | _____s | _____x | _____% |
| MPI (Single) | 2 | _____s | _____x | _____% |
| MPI (Single) | 4 | _____s | _____x | _____% |
| MPI (Single) | 8 | _____s | _____x | _____% |
| MPI (Distributed) | 4 | _____s | _____x | _____% |

### Calculations:

**Speedup Formula:**
```
Speedup = T_sequential / T_parallel
```

**Efficiency Formula:**
```
Efficiency = (Speedup / Number_of_Threads) × 100%
```

**Example:**
- Sequential time: 5.0 seconds
- OpenMP (4 threads): 1.5 seconds
- Speedup = 5.0 / 1.5 = 3.33x
- Efficiency = (3.33 / 4) × 100% = 83.25%

## 📈 Analysis Questions

Answer these questions in your lab report:

1. **Which version achieved the best performance? Why?**

2. **Did speedup scale linearly with thread/process count?**

3. **Compare OpenMP vs MPI performance. Which was faster and why?**

4. **What overhead did you observe in MPI distributed execution?**

5. **At what array size do you see diminishing returns from parallelization?**

6. **What are the limitations of each approach?**

## 🔍 Verification

All implementations include automatic correctness verification:
- ✓ means the array is correctly sorted
- ✗ means there's an error

## 💡 Expected Results

### Typical Performance (Sample):
- **Sequential**: ~2-5 seconds for 1M elements
- **OpenMP (4 threads)**: ~0.8-1.5 seconds (2-3x speedup)
- **MPI (4 processes)**: ~1-2 seconds (2-3x speedup)

*Actual results depend on hardware, array size, and system load*

## 🐛 Troubleshooting

### Common Issues:

**Issue**: `mpirun: command not found`
- **Solution**: Install MPI and add to PATH

**Issue**: OpenMP not working
- **Solution**: Ensure compiler supports OpenMP (add `-fopenmp` flag)

**Issue**: Segmentation fault with large arrays
- **Solution**: Increase stack size: `ulimit -s unlimited` (Linux)

**Issue**: MPI processes not distributing across machines
- **Solution**: Check SSH connectivity and hostfile configuration

## 📝 Submission Checklist

- [ ] All three source code files (sequential, OpenMP, MPI)
- [ ] Makefile
- [ ] Performance results table (filled)
- [ ] Screenshots of execution for each version
- [ ] Screenshot of distributed execution showing processor names
- [ ] Analysis and answers to questions
- [ ] Comparison of all approaches

## 🎯 Bonus Tasks

1. **Dynamic Load Balancing**: Implement work stealing for better load distribution
2. **Very Large Datasets**: Test with 5M+ elements
3. **Algorithm Comparison**: Implement parallel QuickSort and compare
4. **Hybrid Approach**: Combine OpenMP + MPI in a single program
5. **Performance Visualization**: Generate speedup and efficiency graphs

## 📚 Additional Resources

- [OpenMP Tutorial](https://www.openmp.org/resources/tutorials-articles/)
- [MPI Tutorial](https://mpitutorial.com/)
- [Merge Sort Algorithm](https://en.wikipedia.org/wiki/Merge_sort)
- [Amdahl's Law](https://en.wikipedia.org/wiki/Amdahl%27s_law)

## 🎓 Learning Outcomes

After completing this lab, you will understand:
- ✅ Divide and conquer parallelism strategies
- ✅ Difference between shared and distributed memory models
- ✅ Communication overhead in distributed systems
- ✅ Performance measurement and speedup calculation
- ✅ Scalability limitations in parallel computing
- ✅ Trade-offs between different parallel paradigms

## 📞 Support

For issues or questions:
- Check the troubleshooting section
- Review MPI/OpenMP documentation
- Consult with lab instructor

---

**Good luck with your parallel computing lab! 🚀**
