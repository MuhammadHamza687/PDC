# Performance Analysis Template

## Student Information
- **Name**: _____________________________
- **Roll Number**: _____________________________
- **Date**: _____________________________

---

## System Specifications

### Hardware Details:
- **Processor**: _____________________________
- **Number of Cores**: _____________________________
- **Number of Threads**: _____________________________
- **RAM**: _____ GB
- **Cache Size**: _____________________________
- **Operating System**: _____________________________

### Software Details:
- **GCC Version**: _____________________________
- **OpenMP Version**: _____________________________
- **MPI Implementation**: _____________________________
- **MPI Version**: _____________________________

---

## Part 1: Sequential Merge Sort Results

### Test Configuration:
- Array Size: 1,000,000 elements

### Execution:
```bash
Command: ./sequential_mergesort 1000000
```

### Results:
| Trial | Execution Time (seconds) |
|-------|--------------------------|
| 1     |                          |
| 2     |                          |
| 3     |                          |
| Average |                        |

**Baseline Time (T_sequential)**: _________ seconds

**Screenshot**: [Attach screenshot of execution]

---

## Part 2: OpenMP Parallel Merge Sort Results

### Test 1: 2 Threads

**Command**: `./openmp_mergesort 1000000 2`

| Trial | Execution Time (seconds) | Speedup | Efficiency |
|-------|--------------------------|---------|------------|
| 1     |                          |         |            |
| 2     |                          |         |            |
| 3     |                          |         |            |
| Average |                        |         |            |

**Calculations:**
- Speedup = T_sequential / T_parallel = _____ / _____ = _____x
- Efficiency = (Speedup / 2) × 100% = _____% 

### Test 2: 4 Threads

**Command**: `./openmp_mergesort 1000000 4`

| Trial | Execution Time (seconds) | Speedup | Efficiency |
|-------|--------------------------|---------|------------|
| 1     |                          |         |            |
| 2     |                          |         |            |
| 3     |                          |         |            |
| Average |                        |         |            |

**Calculations:**
- Speedup = T_sequential / T_parallel = _____ / _____ = _____x
- Efficiency = (Speedup / 4) × 100% = _____% 

### Test 3: 8 Threads

**Command**: `./openmp_mergesort 1000000 8`

| Trial | Execution Time (seconds) | Speedup | Efficiency |
|-------|--------------------------|---------|------------|
| 1     |                          |         |            |
| 2     |                          |         |            |
| 3     |                          |         |            |
| Average |                        |         |            |

**Calculations:**
- Speedup = T_sequential / T_parallel = _____ / _____ = _____x
- Efficiency = (Speedup / 8) × 100% = _____% 

**Screenshots**: [Attach screenshots of all three executions]

---

## Part 3: MPI Parallel Merge Sort Results (Single Machine)

### Test 1: 2 Processes

**Command**: `mpirun -np 2 ./mpi_mergesort 1000000`

| Trial | Execution Time (seconds) | Speedup | Efficiency |
|-------|--------------------------|---------|------------|
| 1     |                          |         |            |
| 2     |                          |         |            |
| 3     |                          |         |            |
| Average |                        |         |            |

**Calculations:**
- Speedup = T_sequential / T_parallel = _____ / _____ = _____x
- Efficiency = (Speedup / 2) × 100% = _____% 

### Test 2: 4 Processes

**Command**: `mpirun -np 4 ./mpi_mergesort 1000000`

| Trial | Execution Time (seconds) | Speedup | Efficiency |
|-------|--------------------------|---------|------------|
| 1     |                          |         |            |
| 2     |                          |         |            |
| 3     |                          |         |            |
| Average |                        |         |            |

**Calculations:**
- Speedup = T_sequential / T_parallel = _____ / _____ = _____x
- Efficiency = (Speedup / 4) × 100% = _____% 

### Test 3: 8 Processes

**Command**: `mpirun -np 8 ./mpi_mergesort 1000000`

| Trial | Execution Time (seconds) | Speedup | Efficiency |
|-------|--------------------------|---------|------------|
| 1     |                          |         |            |
| 2     |                          |         |            |
| 3     |                          |         |            |
| Average |                        |         |            |

**Calculations:**
- Speedup = T_sequential / T_parallel = _____ / _____ = _____x
- Efficiency = (Speedup / 8) × 100% = _____% 

**Screenshots**: [Attach screenshots of all three executions]

---

## Part 4: MPI Distributed Execution (Two Machines)

### Machine Configuration:

**Machine 1:**
- Hostname: _____________________________
- IP Address: _____________________________
- Number of Processes: _____

**Machine 2:**
- Hostname: _____________________________
- IP Address: _____________________________
- Number of Processes: _____

### Hostfile Content:
```
[Paste your hostfile content here]
```

### Test: 4 Processes Across Two Machines

**Command**: `mpirun -np 4 --hostfile hostfile ./mpi_mergesort 1000000`

| Trial | Execution Time (seconds) | Speedup | Efficiency | Network Overhead |
|-------|--------------------------|---------|------------|------------------|
| 1     |                          |         |            |                  |
| 2     |                          |         |            |                  |
| 3     |                          |         |            |                  |
| Average |                        |         |            |                  |

**Calculations:**
- Speedup = T_sequential / T_distributed = _____ / _____ = _____x
- Efficiency = (Speedup / 4) × 100% = _____% 
- Network Overhead = T_distributed - T_single_machine_4proc = _____ seconds

**Screenshot**: [Attach screenshot showing different processor names]

---

## Consolidated Performance Table

| Version | Threads/Processes | Time (sec) | Speedup | Efficiency |
|---------|-------------------|------------|---------|------------|
| Sequential | 1 | | 1.00x | 100.0% |
| OpenMP | 2 | | | |
| OpenMP | 4 | | | |
| OpenMP | 8 | | | |
| MPI (Single) | 2 | | | |
| MPI (Single) | 4 | | | |
| MPI (Single) | 8 | | | |
| MPI (Distributed) | 4 | | | |

---

## Analysis and Discussion

### 1. Performance Comparison

**Which version achieved the best performance?**

_Answer:_




**Why did this version perform best?**

_Answer:_




### 2. Scalability Analysis

**Did speedup scale linearly with the number of threads/processes?**

_Answer:_




**If not, what factors limited scalability?**

_Answer:_




### 3. OpenMP vs MPI Comparison

**Which paradigm (OpenMP or MPI) performed better on a single machine?**

_Answer:_




**Explain the performance difference:**

_Answer:_




### 4. Communication Overhead

**What overhead did you observe in distributed MPI execution?**

_Answer:_




**How does communication overhead affect performance?**

_Answer:_




### 5. Efficiency Analysis

**Which configuration had the best efficiency?**

_Answer:_




**Why did efficiency decrease with more threads/processes?**

_Answer:_




### 6. Amdahl's Law

**Based on your results, estimate the parallel fraction of the algorithm:**

_Calculation:_




**What is the theoretical maximum speedup?**

_Answer:_




### 7. Practical Considerations

**At what array size would you recommend using parallelization?**

_Answer:_




**When would you choose OpenMP over MPI?**

_Answer:_




**When would distributed execution be beneficial?**

_Answer:_




---

## Observations and Challenges

### Challenges Faced:

1. _________________________________
2. _________________________________
3. _________________________________

### Solutions Applied:

1. _________________________________
2. _________________________________
3. _________________________________

### Interesting Observations:

1. _________________________________
2. _________________________________
3. _________________________________

---

## Bonus Tasks (Optional)

### Task 1: Large Dataset Testing

**Array Size**: 5,000,000 elements

| Version | Time (sec) | Speedup |
|---------|------------|---------|
| Sequential | | |
| OpenMP (4 threads) | | |
| MPI (4 processes) | | |

### Task 2: Algorithm Comparison

**If you implemented another sorting algorithm:**

_Algorithm Name:_ _____________________

_Comparison results:_




### Task 3: Dynamic Load Balancing

**If implemented:**

_Describe your approach:_




_Performance improvement:_




---

## Conclusion

### Summary of Findings:

_Write a brief summary (5-10 lines) of your findings:_




### Learning Outcomes:

**What did you learn about parallel computing?**

1. _________________________________
2. _________________________________
3. _________________________________

**What surprised you most?**

_Answer:_




---

## Attachments Checklist

- [ ] Screenshot: Sequential execution
- [ ] Screenshot: OpenMP with 2 threads
- [ ] Screenshot: OpenMP with 4 threads
- [ ] Screenshot: OpenMP with 8 threads
- [ ] Screenshot: MPI with 2 processes
- [ ] Screenshot: MPI with 4 processes
- [ ] Screenshot: MPI with 8 processes
- [ ] Screenshot: Distributed execution showing processor names
- [ ] Source code files (sequential, OpenMP, MPI)
- [ ] Makefile
- [ ] Any additional graphs or visualizations

---

## Declaration

I hereby declare that this lab work is my own and all sources have been properly cited.

**Signature**: _____________________  
**Date**: _____________________

---

**End of Report**
