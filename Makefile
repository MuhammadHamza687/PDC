# Makefile for Parallel Merge Sort Implementations
# Supports Sequential, OpenMP, and MPI versions

# Compiler settings
CC = gcc
MPICC = mpicc

# Compiler flags
CFLAGS = -O2 -Wall
OMPFLAGS = -fopenmp
MPIFLAGS = -O2 -Wall

# Target executables
SEQ_TARGET = sequential_mergesort
OMP_TARGET = openmp_mergesort
MPI_TARGET = mpi_mergesort

# Bonus executables
OMP_QUICK_TARGET = openmp_quicksort
MPI_QUICK_TARGET = mpi_quicksort
MPI_LB_TARGET = mpi_mergesort_loadbalance

# Source files
SEQ_SRC = sequential_mergesort.c
OMP_SRC = openmp_mergesort.c
MPI_SRC = mpi_mergesort.c

# Bonus source files
OMP_QUICK_SRC = openmp_quicksort.c
MPI_QUICK_SRC = mpi_quicksort.c
MPI_LB_SRC = mpi_mergesort_loadbalance.c

# Default target - build all
all: sequential openmp mpi
	@echo "All programs compiled successfully!"
	@echo "Run 'make test' to execute all versions"

# Build everything including bonus tasks
bonus: all openmp-quick mpi-quick mpi-loadbalance
	@echo "All programs including bonus tasks compiled!"
	@echo "Run 'make test-bonus' to test bonus implementations"

# Sequential version
sequential: $(SEQ_SRC)
	$(CC) $(CFLAGS) $(SEQ_SRC) -o $(SEQ_TARGET)
	@echo "✓ Sequential version compiled"

# OpenMP version
openmp: $(OMP_SRC)
	$(CC) $(CFLAGS) $(OMPFLAGS) $(OMP_SRC) -o $(OMP_TARGET)
	@echo "✓ OpenMP version compiled"

# MPI version
mpi: $(MPI_SRC)
	$(MPICC) $(MPIFLAGS) $(MPI_SRC) -o $(MPI_TARGET)
	@echo "✓ MPI version compiled"

# Bonus: OpenMP QuickSort
openmp-quick: $(OMP_QUICK_SRC)
	$(CC) $(CFLAGS) $(OMPFLAGS) $(OMP_QUICK_SRC) -o $(OMP_QUICK_TARGET)
	@echo "✓ OpenMP QuickSort compiled"

# Bonus: MPI QuickSort
mpi-quick: $(MPI_QUICK_SRC)
	$(MPICC) $(MPIFLAGS) $(MPI_QUICK_SRC) -o $(MPI_QUICK_TARGET)
	@echo "✓ MPI QuickSort compiled"

# Bonus: MPI with Load Balancing
mpi-loadbalance: $(MPI_LB_SRC)
	$(MPICC) $(MPIFLAGS) $(MPI_LB_SRC) -o $(MPI_LB_TARGET)
	@echo "✓ MPI Load Balance version compiled"

# Test targets with different configurations
test: test-sequential test-openmp test-mpi

test-sequential:
	@echo "\n=== Testing Sequential Version ==="
	./$(SEQ_TARGET) 100000

test-openmp:
	@echo "\n=== Testing OpenMP Version ==="
	@echo "With 2 threads:"
	./$(OMP_TARGET) 100000 2
	@echo "\nWith 4 threads:"
	./$(OMP_TARGET) 100000 4
	@echo "\nWith 8 threads:"
	./$(OMP_TARGET) 100000 8

test-mpi:
	@echo "\n=== Testing MPI Version ==="
	@echo "With 2 processes:"
	mpirun -np 2 ./$(MPI_TARGET) 100000
	@echo "\nWith 4 processes:"
	mpirun -np 4 ./$(MPI_TARGET) 100000

# Bonus tests
test-bonus: test-quicksort test-loadbalance test-comparison

test-quicksort:
	@echo "\n=== Testing QuickSort Implementations ==="
	@echo "OpenMP QuickSort (4 threads):"
	./$(OMP_QUICK_TARGET) 100000 4
	@echo "\nMPI QuickSort (4 processes):"
	mpirun -np 4 ./$(MPI_QUICK_TARGET) 100000

test-loadbalance:
	@echo "\n=== Testing Load Balanced MPI ==="
	mpirun -np 4 ./$(MPI_LB_TARGET) 100000

test-comparison:
	@echo "\n=== Algorithm Comparison ==="
	python compare_algorithms.py 500000

test-large:
	@echo "\n=== Large Dataset Testing ==="
	@echo "Warning: This will take 10-30 minutes"
	python test_large_datasets.py

# Large dataset tests (1 million elements)
test-large: test-large-seq test-large-omp test-large-mpi

test-large-seq:
	@echo "\n=== Testing Sequential with 1M elements ==="
	./$(SEQ_TARGET) 1000000

test-large-omp:
	@echo "\n=== Testing OpenMP with 1M elements ==="
	./$(OMP_TARGET) 1000000 4

test-large-mpi:
	@echo "\n=== Testing MPI with 1M elements ==="
	mpirun -np 4 ./$(MPI_TARGET) 1000000

# Performance benchmarking
benchmark:
	@echo "Running performance benchmarks..."
	@echo "This may take several minutes..."
	@echo "\n" > benchmark_results.txt
	@echo "=== PERFORMANCE BENCHMARK RESULTS ===" >> benchmark_results.txt
	@echo "Array Size: 1,000,000 elements" >> benchmark_results.txt
	@echo "Date: $$(date)" >> benchmark_results.txt
	@echo "\n--- Sequential ---" >> benchmark_results.txt
	./$(SEQ_TARGET) 1000000 >> benchmark_results.txt 2>&1
	@echo "\n--- OpenMP 2 Threads ---" >> benchmark_results.txt
	./$(OMP_TARGET) 1000000 2 >> benchmark_results.txt 2>&1
	@echo "\n--- OpenMP 4 Threads ---" >> benchmark_results.txt
	./$(OMP_TARGET) 1000000 4 >> benchmark_results.txt 2>&1
	@echo "\n--- OpenMP 8 Threads ---" >> benchmark_results.txt
	./$(OMP_TARGET) 1000000 8 >> benchmark_results.txt 2>&1
	@echo "\n--- MPI 2 Processes ---" >> benchmark_results.txt
	mpirun -np 2 ./$(MPI_TARGET) 1000000 >> benchmark_results.txt 2>&1
	@echo "\n--- MPI 4 Processes ---" >> benchmark_results.txt
	mpirun -np 4 ./$(MPI_TARGET) 1000000 >> benchmark_results.txt 2>&1
	@echo "\n--- MPI 8 Processes ---" >> benchmark_results.txt
	mpirun -np 8 ./$(MPI_TARGET) 1000000 >> benchmark_results.txt 2>&1
	@echo "\nBenchmark complete! Results saved to benchmark_results.txt"
	@cat benchmark_results.txt

# Clean build artifacts
clean:
	rm -f $(SEQ_TARGET) $(OMP_TARGET) $(MPI_TARGET)
	rm -f $(OMP_QUICK_TARGET) $(MPI_QUICK_TARGET) $(MPI_LB_TARGET)
	rm -f *.o *.exe
	rm -f benchmark_results.txt large_dataset_*.txt large_dataset_*.csv
	@echo "Cleaned all build artifacts"

# Help target
help:
	@echo "Parallel Merge Sort - Makefile Commands"
	@echo "========================================"
	@echo "Basic Targets:"
	@echo "  make all          - Compile all basic versions"
	@echo "  make bonus        - Compile all including bonus tasks"
	@echo "  make sequential   - Compile sequential version only"
	@echo "  make openmp       - Compile OpenMP version only"
	@echo "  make mpi          - Compile MPI version only"
	@echo ""
	@echo "Bonus Targets:"
	@echo "  make openmp-quick    - Compile OpenMP QuickSort"
	@echo "  make mpi-quick       - Compile MPI QuickSort"
	@echo "  make mpi-loadbalance - Compile MPI with load balancing"
	@echo ""
	@echo "Testing:"
	@echo "  make test            - Run tests on all versions"
	@echo "  make test-bonus      - Run bonus implementation tests"
	@echo "  make test-comparison - Compare Merge Sort vs QuickSort"
	@echo "  make test-large      - Run large dataset tests (5M+ elements)"
	@echo "  make benchmark       - Run comprehensive performance tests"
	@echo ""
	@echo "Maintenance:"
	@echo "  make clean           - Remove compiled files"
	@echo ""
	@echo "Manual execution examples:"
	@echo "  ./sequential_mergesort 500000"
	@echo "  ./openmp_mergesort 500000 4"
	@echo "  ./openmp_quicksort 500000 4"
	@echo "  mpirun -np 4 ./mpi_mergesort 500000"
	@echo "  mpirun -np 4 ./mpi_quicksort 500000"
	@echo "  mpirun -np 4 ./mpi_mergesort_loadbalance 500000"
	@echo ""
	@echo "Bonus Task Scripts:"
	@echo "  python compare_algorithms.py 1000000"
	@echo "  python test_large_datasets.py"

.PHONY: all bonus sequential openmp mpi openmp-quick mpi-quick mpi-loadbalance \
        test test-sequential test-openmp test-mpi test-bonus test-quicksort \
        test-loadbalance test-comparison test-large test-large-seq test-large-omp \
        test-large-mpi benchmark clean help
