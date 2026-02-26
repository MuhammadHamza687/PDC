#!/bin/bash
# Shell script to compile and run all merge sort implementations on Linux/Mac

echo "========================================"
echo "Parallel Merge Sort - Linux/Mac Build Script"
echo "========================================"
echo ""

# Check for GCC
if ! command -v gcc &> /dev/null; then
    echo "Error: GCC not found. Please install it first."
    echo "Ubuntu/Debian: sudo apt-get install gcc"
    echo "Mac: xcode-select --install"
    exit 1
fi

# Check for MPI
MPI_AVAILABLE=0
if command -v mpicc &> /dev/null; then
    MPI_AVAILABLE=1
else
    echo "Warning: MPI compiler not found. MPI version will not compile."
    echo "Ubuntu/Debian: sudo apt-get install openmpi-bin libopenmpi-dev"
    echo "Mac: brew install open-mpi"
fi

echo ""
echo "Step 1: Compiling Sequential Version..."
gcc -O2 -Wall sequential_mergesort.c -o sequential_mergesort
if [ $? -eq 0 ]; then
    echo "[OK] Sequential version compiled"
else
    echo "[ERROR] Sequential compilation failed"
    exit 1
fi

echo ""
echo "Step 2: Compiling OpenMP Version..."
gcc -O2 -Wall -fopenmp openmp_mergesort.c -o openmp_mergesort
if [ $? -eq 0 ]; then
    echo "[OK] OpenMP version compiled"
else
    echo "[ERROR] OpenMP compilation failed"
    exit 1
fi

echo ""
echo "Step 3: Compiling MPI Version..."
if [ $MPI_AVAILABLE -eq 1 ]; then
    mpicc -O2 -Wall mpi_mergesort.c -o mpi_mergesort
    if [ $? -eq 0 ]; then
        echo "[OK] MPI version compiled"
    else
        echo "[ERROR] MPI compilation failed"
    fi
else
    echo "[SKIP] MPI not available"
fi

echo ""
echo "========================================"
echo "All programs compiled successfully!"
echo "========================================"
echo ""

# Ask user if they want to run tests
read -p "Do you want to run tests? (y/n): " -n 1 -r
echo ""
if [[ $REPLY =~ ^[Yy]$ ]]; then
    echo ""
    echo "Running tests..."
    echo ""
    
    echo "=== Testing Sequential (100K elements) ==="
    ./sequential_mergesort 100000
    echo ""
    
    echo "=== Testing OpenMP with 4 threads (100K elements) ==="
    ./openmp_mergesort 100000 4
    echo ""
    
    if [ $MPI_AVAILABLE -eq 1 ]; then
        echo "=== Testing MPI with 4 processes (100K elements) ==="
        mpirun -np 4 ./mpi_mergesort 100000
        echo ""
    fi
    
    echo "Tests completed!"
fi

echo ""
echo "Usage:"
echo "  ./sequential_mergesort [array_size]"
echo "  ./openmp_mergesort [array_size] [num_threads]"
echo "  mpirun -np [processes] ./mpi_mergesort [array_size]"
echo ""
echo "Examples:"
echo "  ./sequential_mergesort 1000000"
echo "  ./openmp_mergesort 1000000 4"
echo "  mpirun -np 4 ./mpi_mergesort 1000000"
echo ""
