@echo off
REM Batch script to compile and run all merge sort implementations on Windows

echo ========================================
echo Parallel Merge Sort - Windows Build Script
echo ========================================
echo.

REM Check for GCC
where gcc >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo Error: GCC not found. Please install MinGW or use WSL.
    pause
    exit /b 1
)

REM Check for MPI
where mpiexec >nul 2>nul
if %ERRORLEVEL% NEQ 0 (
    echo Warning: MS-MPI not found. MPI version will not compile.
    echo Download from: https://learn.microsoft.com/en-us/message-passing-interface/microsoft-mpi
    set MPI_AVAILABLE=0
) else (
    set MPI_AVAILABLE=1
)

echo.
echo Step 1: Compiling Sequential Version...
gcc -O2 -Wall sequential_mergesort.c -o sequential_mergesort.exe
if %ERRORLEVEL% EQU 0 (
    echo [OK] Sequential version compiled
) else (
    echo [ERROR] Sequential compilation failed
    pause
    exit /b 1
)

echo.
echo Step 2: Compiling OpenMP Version...
gcc -O2 -Wall -fopenmp openmp_mergesort.c -o openmp_mergesort.exe
if %ERRORLEVEL% EQU 0 (
    echo [OK] OpenMP version compiled
) else (
    echo [ERROR] OpenMP compilation failed
    pause
    exit /b 1
)

echo.
echo Step 3: Compiling MPI Version...
if %MPI_AVAILABLE% EQU 1 (
    mpicc -O2 -Wall mpi_mergesort.c -o mpi_mergesort.exe
    if %ERRORLEVEL% EQU 0 (
        echo [OK] MPI version compiled
    ) else (
        echo [ERROR] MPI compilation failed
    )
) else (
    echo [SKIP] MPI not available
)

echo.
echo ========================================
echo All programs compiled successfully!
echo ========================================
echo.

REM Ask user if they want to run tests
set /p RUN_TESTS="Do you want to run tests? (Y/N): "
if /i "%RUN_TESTS%"=="Y" (
    echo.
    echo Running tests...
    echo.
    
    echo === Testing Sequential (100K elements) ===
    sequential_mergesort.exe 100000
    echo.
    
    echo === Testing OpenMP with 4 threads (100K elements) ===
    openmp_mergesort.exe 100000 4
    echo.
    
    if %MPI_AVAILABLE% EQU 1 (
        echo === Testing MPI with 4 processes (100K elements) ===
        mpiexec -n 4 mpi_mergesort.exe 100000
        echo.
    )
    
    echo Tests completed!
)

echo.
echo Usage:
echo   sequential_mergesort.exe [array_size]
echo   openmp_mergesort.exe [array_size] [num_threads]
echo   mpiexec -n [processes] mpi_mergesort.exe [array_size]
echo.
echo Examples:
echo   sequential_mergesort.exe 1000000
echo   openmp_mergesort.exe 1000000 4
echo   mpiexec -n 4 mpi_mergesort.exe 1000000
echo.

pause
