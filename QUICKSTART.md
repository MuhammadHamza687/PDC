# 🎓 Parallel Merge Sort Lab - Quick Start Guide

## 📦 What You Have

Your complete lab implementation includes:

### Source Code Files:
1. **sequential_mergesort.c** - Baseline sequential implementation
2. **openmp_mergesort.c** - OpenMP parallel version with tasks
3. **mpi_mergesort.c** - MPI distributed memory version

### Build Scripts:
- **Makefile** - For Linux/Mac/WSL (recommended)
- **build_and_run.bat** - For Windows (native)
- **build_and_run.sh** - For Linux/Mac

### Documentation:
- **README.md** - Complete lab documentation
- **DISTRIBUTED_SETUP.md** - Guide for Part 4 (two machines)
- **ANALYSIS_TEMPLATE.md** - Performance analysis template

### Testing Tools:
- **run_tests.py** - Automated performance testing script

---

## 🚀 Quick Start (Choose Your Platform)

### Windows Users:

```batch
cd e:\BS\PDC\Github\Parallelism\MergeSort
build_and_run.bat
```

### Linux/Mac/WSL Users:

```bash
cd /path/to/Parallelism/MergeSort
chmod +x build_and_run.sh
./build_and_run.sh
```

### Using Makefile (All Platforms):

```bash
make all        # Compile everything
make test       # Run basic tests
make benchmark  # Full performance benchmark
```

---

## 📋 Lab Completion Checklist

### ✅ Part 1: Sequential Implementation
- [ ] Compile: `gcc -O2 sequential_mergesort.c -o sequential_mergesort`
- [ ] Run: `./sequential_mergesort 100000`
- [ ] Run: `./sequential_mergesort 1000000`
- [ ] Take screenshot
- [ ] Record execution time

### ✅ Part 2: OpenMP Implementation
- [ ] Compile: `gcc -O2 -fopenmp openmp_mergesort.c -o openmp_mergesort`
- [ ] Run with 2 threads: `./openmp_mergesort 1000000 2`
- [ ] Run with 4 threads: `./openmp_mergesort 1000000 4`
- [ ] Run with 8 threads: `./openmp_mergesort 1000000 8`
- [ ] Take screenshots for each
- [ ] Record all execution times

### ✅ Part 3: MPI Implementation (Single Machine)
- [ ] Compile: `mpicc -O2 mpi_mergesort.c -o mpi_mergesort`
- [ ] Run with 2 processes: `mpirun -np 2 ./mpi_mergesort 1000000`
- [ ] Run with 4 processes: `mpirun -np 4 ./mpi_mergesort 1000000`
- [ ] Run with 8 processes: `mpirun -np 8 ./mpi_mergesort 1000000`
- [ ] Take screenshots for each
- [ ] Record all execution times

### ✅ Part 4: MPI Distributed (Two Machines)
- [ ] Setup SSH between machines (Linux)
- [ ] Install MPI on both machines
- [ ] Copy executable to second machine
- [ ] Create hostfile
- [ ] Run: `mpirun -np 4 --hostfile hostfile ./mpi_mergesort 1000000`
- [ ] Verify processor names shown
- [ ] Take screenshot showing both machine names
- [ ] Record execution time
- [ ] See **DISTRIBUTED_SETUP.md** for detailed instructions

### ✅ Part 5: Performance Analysis
- [ ] Fill out **ANALYSIS_TEMPLATE.md**
- [ ] Calculate all speedups
- [ ] Calculate all efficiencies
- [ ] Create performance comparison table
- [ ] Answer analysis questions
- [ ] Write conclusion

### ✅ Submission Requirements
- [ ] All three source code files
- [ ] Makefile or build script
- [ ] All screenshots (at least 8)
- [ ] Completed performance analysis
- [ ] Performance comparison table
- [ ] README with execution instructions

---

## 📊 Performance Calculation Formulas

### Speedup:
```
Speedup = T_sequential / T_parallel
```

### Efficiency:
```
Efficiency = (Speedup / Number_of_Threads) × 100%
```

### Example:
- Sequential: 5.0 seconds
- OpenMP (4 threads): 1.5 seconds
- Speedup = 5.0 / 1.5 = **3.33x**
- Efficiency = (3.33 / 4) × 100% = **83.25%**

---

## 🎯 Expected Results (Typical)

For 1,000,000 elements on a quad-core system:

| Version | Time | Speedup | Efficiency |
|---------|------|---------|------------|
| Sequential | ~3-5s | 1.00x | 100% |
| OpenMP (2) | ~2-3s | ~2.0x | ~100% |
| OpenMP (4) | ~1-2s | ~2.5-3x | ~70% |
| MPI (2) | ~2-3s | ~2.0x | ~100% |
| MPI (4) | ~1-2s | ~2.5-3x | ~70% |

*Note: Actual results vary based on hardware*

---

## 🐛 Common Issues and Solutions

### Issue 1: "mpirun: command not found"
**Solution:**
- Windows: Install MS-MPI
- Linux: `sudo apt-get install openmpi-bin libopenmpi-dev`
- Mac: `brew install open-mpi`

### Issue 2: OpenMP not working
**Solution:** Make sure to use `-fopenmp` flag:
```bash
gcc -fopenmp openmp_mergesort.c -o openmp_mergesort
```

### Issue 3: Segmentation fault with large arrays
**Solution:** Increase stack size:
```bash
# Linux/Mac
ulimit -s unlimited

# Windows
editbin /STACK:64000000 program.exe
```

### Issue 4: MPI distributed execution fails
**Solution:**
- Check SSH: `ssh machine2 hostname`
- Verify MPI installed on both machines
- Check firewall settings
- See **DISTRIBUTED_SETUP.md** for detailed troubleshooting

---

## 📞 Support Resources

1. **Documentation Files**:
   - README.md - General instructions
   - DISTRIBUTED_SETUP.md - Part 4 setup
   - ANALYSIS_TEMPLATE.md - Report template

2. **Online Resources**:
   - OpenMP: https://www.openmp.org/resources/tutorials-articles/
   - MPI: https://mpitutorial.com/
   - GCC: https://gcc.gnu.org/onlinedocs/

3. **Testing**:
   - Use `make test` for quick verification
   - Use `make benchmark` for comprehensive testing
   - Use `python run_tests.py` for automated testing

---

## 💡 Pro Tips

1. **Start Small**: Test with 100,000 elements first, then scale up
2. **Multiple Runs**: Run each test 3-5 times and take average
3. **System Load**: Close other applications during testing
4. **Screenshots**: Capture full terminal output including timing
5. **Documentation**: Keep notes of any issues encountered

---

## 📈 Grading Criteria (Typical)

- **Part 1 (Sequential)**: 15%
- **Part 2 (OpenMP)**: 25%
- **Part 3 (MPI Single)**: 25%
- **Part 4 (MPI Distributed)**: 15%
- **Part 5 (Analysis)**: 20%
- **Bonus Tasks**: +10%

---

## 🎯 Success Indicators

You know you're successful when:
- ✓ All programs compile without errors
- ✓ All programs produce sorted arrays (verified)
- ✓ Parallel versions are faster than sequential
- ✓ Screenshots clearly show execution details
- ✓ Performance table is complete with calculations
- ✓ Distributed execution shows different machine names
- ✓ Analysis answers demonstrate understanding

---

## 📅 Time Estimates

- **Setup & Compilation**: 30 minutes
- **Part 1 (Sequential)**: 15 minutes
- **Part 2 (OpenMP)**: 30 minutes
- **Part 3 (MPI Single)**: 30 minutes
- **Part 4 (MPI Distributed)**: 1-2 hours (setup time)
- **Part 5 (Analysis)**: 1 hour
- **Total**: 3-4 hours

---

## 🔥 Final Steps Before Submission

1. **Verify All Files**:
   ```bash
   ls -la *.c *.md Makefile
   ```

2. **Test Compilation**:
   ```bash
   make clean
   make all
   ```

3. **Quick Functionality Test**:
   ```bash
   make test
   ```

4. **Check All Screenshots** (minimum 8):
   - 1 Sequential
   - 3 OpenMP (2, 4, 8 threads)
   - 3 MPI Single (2, 4, 8 processes)
   - 1 MPI Distributed (showing machine names)

5. **Review Analysis Template**:
   - All tables filled
   - All calculations correct
   - All questions answered
   - Graphs/charts (if applicable)

6. **Package for Submission**:
   ```bash
   # Create submission folder
   mkdir Parallel_MergeSort_Submission
   cp *.c *.md Makefile *.png Parallel_MergeSort_Submission/
   zip -r Submission.zip Parallel_MergeSort_Submission/
   ```

---

## 🌟 You're Ready!

Everything is set up and ready to go. Follow the checklist, take your time with measurements, and document your findings thoroughly.

**Good luck with your parallel computing lab! 🚀**

---

**Questions? Check README.md or DISTRIBUTED_SETUP.md for detailed guides.**
