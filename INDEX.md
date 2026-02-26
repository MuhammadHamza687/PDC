# 📖 INDEX - Parallel Merge Sort Lab

## 🗂️ File Navigation Guide

This index helps you quickly find the right file for your needs.

---

## 🎯 Start Here

### **New to this lab?** → [QUICKSTART.md](QUICKSTART.md)
Quick reference guide to get started immediately

### **Want detailed instructions?** → [README.md](README.md)
Complete lab documentation with all details

### **Need to setup distributed execution?** → [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md)
Part 4 guide for running on two machines

---

## 💻 Source Code Files

### Core Implementations:

| File | Description | Part | Usage |
|------|-------------|------|-------|
| [sequential_mergesort.c](sequential_mergesort.c) | Sequential baseline | Part 1 | `./sequential_mergesort [size]` |
| [openmp_mergesort.c](openmp_mergesort.c) | OpenMP parallel | Part 2 | `./openmp_mergesort [size] [threads]` |
| [mpi_mergesort.c](mpi_mergesort.c) | MPI distributed | Part 3-4 | `mpirun -np [N] ./mpi_mergesort [size]` |

### Bonus Implementations:

| File | Description | Bonus Task | Usage |
|------|-------------|------------|-------|
| [mpi_mergesort_loadbalance.c](mpi_mergesort_loadbalance.c) | Dynamic load balancing | Task 1 | `mpirun -np [N] ./mpi_mergesort_loadbalance [size]` |
| [openmp_quicksort.c](openmp_quicksort.c) | OpenMP QuickSort | Task 3 | `./openmp_quicksort [size] [threads]` |
| [mpi_quicksort.c](mpi_quicksort.c) | MPI QuickSort | Task 3 | `mpirun -np [N] ./mpi_quicksort [size]` |

---

## 🔧 Build & Execution Files

### Choose Your Platform:

| File | Platform | When to Use |
|------|----------|-------------|
| [Makefile](Makefile) | Linux/Mac/WSL | **Recommended** - Most powerful |
| [build_and_run.bat](build_and_run.bat) | Windows | Native Windows with CMD |
| [build_and_run.sh](build_and_run.sh) | Linux/Mac | Alternative to Makefile |
| [run_tests.py](run_tests.py) | All (Python) | Automated performance testing |
| [test_large_datasets.py](test_large_datasets.py) | All (Python) | Bonus Task 2: 5M+ elements |
| [compare_algorithms.py](compare_algorithms.py) | All (Python) | Bonus Task 3: Algorithm comparison |

**Quick Commands:**
```bash
# Using Makefile (recommended)
make all          # Compile everything
make test         # Run basic tests
make benchmark    # Full performance test

# Using build scripts
./build_and_run.sh      # Linux/Mac
build_and_run.bat       # Windows

# Using Python script
python run_tests.py 1000000
```

---

## 📚 Documentation Files

### By Purpose:

#### **Getting Started**
- **[QUICKSTART.md](QUICKSTART.md)** - Quick reference, checklists, formulas
- **[README.md](README.md)** - Complete documentation

#### **Advanced Topics**
- **[DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md)** - Part 4: Two machines setup
- **[PROJECT_SUMMARY.md](PROJECT_SUMMARY.md)** - Project overview, features, specs
- **[BONUS_TASKS.md](BONUS_TASKS.md)** - Complete guide to bonus implementations

#### **Lab Work**
- **[ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md)** - Performance analysis form
- **[INDEX.md](INDEX.md)** - This file (navigation guide)

---

## 🎓 By Lab Part

### Part 1: Sequential Implementation
📄 **Files needed:**
- [sequential_mergesort.c](sequential_mergesort.c)
- [Makefile](Makefile) or [build_and_run.bat](build_and_run.bat)

📖 **Documentation:**
- [README.md](README.md) - Section "Part 1"
- [QUICKSTART.md](QUICKSTART.md) - Sequential checklist

### Part 2: OpenMP Parallel
📄 **Files needed:**
- [openmp_mergesort.c](openmp_mergesort.c)
- [Makefile](Makefile) or [build_and_run.bat](build_and_run.bat)

📖 **Documentation:**
- [README.md](README.md) - Section "Part 2"
- [QUICKSTART.md](QUICKSTART.md) - OpenMP checklist

### Part 3: MPI Single Machine
📄 **Files needed:**
- [mpi_mergesort.c](mpi_mergesort.c)
- [Makefile](Makefile) or [build_and_run.bat](build_and_run.bat)

📖 **Documentation:**
- [README.md](README.md) - Section "Part 3"
- [QUICKSTART.md](QUICKSTART.md) - MPI Single checklist

### Part 4: MPI Distributed
📄 **Files needed:**
- [mpi_mergesort.c](mpi_mergesort.c) (same as Part 3)
- Hostfile (you create this)

📖 **Documentation:**
- [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md) - **Complete guide**
- [README.md](README.md) - Section "Part 4"
- [QUICKSTART.md](QUICKSTART.md) - Distributed checklist

### Part 5: Performance Analysis
📄 **Files needed:**
- [ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md) - **Fill this out**
- [run_tests.py](run_tests.py) - Optional automation

📖 **Documentation:**
- [README.md](README.md) - Section "Part 5"
- [QUICKSTART.md](QUICKSTART.md) - Analysis formulas

---

## 🔍 By Task

### "I need to compile the programs"
1. **Windows**: Run [build_and_run.bat](build_and_run.bat)
2. **Linux/Mac**: Run [build_and_run.sh](build_and_run.sh) or `make all`
3. **Manual**: See [README.md](README.md) - Compilation section

### "I need to run performance tests"
1. **Automated**: `python run_tests.py 1000000`
2. **Manual**: `make benchmark`
3. **Custom**: See [QUICKSTART.md](QUICKSTART.md) - Execution commands

### "I need to setup two machines"
1. **Complete guide**: [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md)
2. **Quick reference**: [README.md](README.md) - Part 4 section
3. **Troubleshooting**: [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md) - Troubleshooting section

### "I need to fill out the report"
1. **Template**: [ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md)
2. **Formulas**: [QUICKSTART.md](QUICKSTART.md) - Calculations section
3. **Example**: [README.md](README.md) - Performance Analysis section

### "I'm having issues"
1. **Common problems**: [QUICKSTART.md](QUICKSTART.md) - Troubleshooting
2. **Part 4 problems**: [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md) - Troubleshooting
3. **Compilation issues**: [README.md](README.md) - Troubleshooting section

### "I want to understand the code"
1. **Overview**: [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md)
2. **Comments**: Read the source files directly
3. **Architecture**: [README.md](README.md) - Algorithm section

---

## 📊 Quick Reference Tables

### Command Quick Reference

| Task | Command | File |
|------|---------|------|
| Compile all | `make all` | Makefile |
| Test all | `make test` | Makefile |
| Benchmark | `make benchmark` | Makefile |
| Auto test | `python run_tests.py` | run_tests.py |
| Sequential | `./sequential_mergesort 1000000` | sequential_mergesort.c |
| OpenMP | `./openmp_mergesort 1000000 4` | openmp_mergesort.c |
| MPI Single | `mpirun -np 4 ./mpi_mergesort 1000000` | mpi_mergesort.c |
| MPI Distributed | `mpirun -np 4 --hostfile hostfile ./mpi_mergesort 1000000` | mpi_mergesort.c |

### File Size Reference

| File | Lines | Description |
|------|-------|-------------|
| sequential_mergesort.c | ~170 | Baseline implementation |
| openmp_mergesort.c | ~190 | Task-based parallel |
| mpi_mergesort.c | ~230 | Distributed memory |
| Makefile | ~130 | Build automation |
| run_tests.py | ~260 | Test automation |

---

## 📱 Quick Access by Document Type

### 📘 Tutorials
- [README.md](README.md) - Main tutorial
- [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md) - Distributed setup tutorial
- [QUICKSTART.md](QUICKSTART.md) - Quick tutorial

### 📋 Templates
- [ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md) - Performance analysis template

### 📖 References
- [PROJECT_SUMMARY.md](PROJECT_SUMMARY.md) - Project reference
- [INDEX.md](INDEX.md) - This navigation guide

### 🔧 Scripts
- [Makefile](Makefile) - Build automation
- [build_and_run.bat](build_and_run.bat) - Windows script
- [build_and_run.sh](build_and_run.sh) - Linux/Mac script
- [run_tests.py](run_tests.py) - Python test script

### 💻 Source Code
- [sequential_mergesort.c](sequential_mergesort.c) - Sequential version
- [openmp_mergesort.c](openmp_mergesort.c) - OpenMP version
- [mpi_mergesort.c](mpi_mergesort.c) - MPI version

---

## 🎯 Recommended Reading Order

### For Students:
1. **[QUICKSTART.md](QUICKSTART.md)** - Get oriented
2. **[README.md](README.md)** - Understand the lab
3. **Source files** - Review implementations
4. **[ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md)** - Prepare for analysis
5. **[DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md)** - When ready for Part 4

### For Quick Setup:
1. **[QUICKSTART.md](QUICKSTART.md)** - Platform-specific commands
2. **Build scripts** - Run them
3. **[ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md)** - Fill it out

### For Troubleshooting:
1. **[QUICKSTART.md](QUICKSTART.md)** - Common issues
2. **[README.md](README.md)** - Detailed troubleshooting
3. **[DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md)** - Part 4 specific

---

## 📞 Where to Find Specific Information

### Installation & Setup
- **MPI Installation**: [README.md](README.md) → Prerequisites
- **Windows Setup**: [build_and_run.bat](build_and_run.bat) + [README.md](README.md)
- **Linux Setup**: [build_and_run.sh](build_and_run.sh) + [README.md](README.md)
- **Two Machines**: [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md)

### Execution
- **Basic Commands**: [QUICKSTART.md](QUICKSTART.md) → Quick Start
- **All Options**: [README.md](README.md) → Execution
- **Distributed**: [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md) → Running

### Analysis
- **Formulas**: [QUICKSTART.md](QUICKSTART.md) → Performance Calculation
- **Template**: [ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md)
- **Examples**: [README.md](README.md) → Performance Analysis

### Troubleshooting
- **General**: [QUICKSTART.md](QUICKSTART.md) → Common Issues
- **Detailed**: [README.md](README.md) → Troubleshooting
- **Distributed**: [DISTRIBUTED_SETUP.md](DISTRIBUTED_SETUP.md) → Troubleshooting

---

## 🎓 Study Materials

### Understanding Concepts:
- **Parallel Computing**: [README.md](README.md) → Learning Outcomes
- **Speedup/Efficiency**: [QUICKSTART.md](QUICKSTART.md) → Calculations
- **MPI Communication**: [mpi_mergesort.c](mpi_mergesort.c) → Code comments

### Practical Skills:
- **Compilation**: [Makefile](Makefile) → All targets
- **Testing**: [run_tests.py](run_tests.py) → Automated testing
- **Analysis**: [ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md) → All sections

---

## ✅ Checklist: Files You Need

### To Compile and Run:
- ✅ sequential_mergesort.c
- ✅ openmp_mergesort.c
- ✅ mpi_mergesort.c
- ✅ Makefile OR build_and_run.bat/sh

### To Complete Lab:
- ✅ README.md (instructions)
- ✅ QUICKSTART.md (quick reference)
- ✅ ANALYSIS_TEMPLATE.md (report template)

### For Part 4 Only:
- ✅ DISTRIBUTED_SETUP.md (setup guide)
- ✅ hostfile (you create this)

### Optional but Helpful:
- ✅ run_tests.py (automation)
- ✅ PROJECT_SUMMARY.md (overview)
- ✅ INDEX.md (this file)

---

## 🚀 Getting Started Now

### First Time?
1. Open [QUICKSTART.md](QUICKSTART.md)
2. Follow platform-specific instructions
3. Run your first test
4. Check [README.md](README.md) for details

### Ready to Work?
1. Compile: `make all`
2. Test: `make test`
3. Analyze: Fill [ANALYSIS_TEMPLATE.md](ANALYSIS_TEMPLATE.md)
4. Submit: Follow checklist in [QUICKSTART.md](QUICKSTART.md)

---

## 📧 Need Help?

Can't find what you need? Try:
1. **Search this file** (INDEX.md) for keywords
2. **Check [QUICKSTART.md](QUICKSTART.md)** for common tasks
3. **Review [README.md](README.md)** for comprehensive info
4. **Consult instructor** if issue persists

---

**This index is your roadmap. Use it whenever you need to find something! 🗺️**

---

**Last Updated**: February 26, 2026  
**Total Files**: 12  
**Status**: Complete
