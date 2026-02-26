#!/usr/bin/env python3
"""
Algorithm Comparison Script
BONUS TASK 3: Compare Merge Sort with QuickSort

Generates detailed comparison between sorting algorithms
"""

import subprocess
import time
import re
import os
import sys

class AlgorithmComparison:
    def __init__(self, size=1000000):
        self.size = size
        self.results = []
    
    def run_test(self, executable, args, runs=3):
        """Run test multiple times and return average"""
        times = []
        for i in range(runs):
            try:
                result = subprocess.run(
                    [executable] + args,
                    capture_output=True,
                    text=True,
                    timeout=300
                )
                match = re.search(r'(?:Execution Time|Total Execution):\s+([\d.]+)', result.stdout)
                if match:
                    times.append(float(match.group(1)))
            except:
                pass
        
        return sum(times) / len(times) if times else None
    
    def compare_algorithms(self):
        print("=" * 80)
        print("ALGORITHM COMPARISON: Merge Sort vs Quick Sort")
        print("=" * 80)
        print(f"\nDataset Size: {self.size:,} elements")
        print("Each test run 3 times for accuracy\n")
        
        # OpenMP Comparison
        print("--- OpenMP Implementations (4 threads) ---")
        
        print("Testing Merge Sort...")
        merge_time = self.run_test('./openmp_mergesort', [str(self.size), '4'])
        if merge_time:
            print(f"  Merge Sort: {merge_time:.6f} sec")
            self.results.append(('OpenMP Merge Sort', merge_time))
        
        print("Testing Quick Sort...")
        quick_time = self.run_test('./openmp_quicksort', [str(self.size), '4'])
        if quick_time:
            print(f"  Quick Sort: {quick_time:.6f} sec")
            self.results.append(('OpenMP Quick Sort', quick_time))
        
        if merge_time and quick_time:
            if merge_time < quick_time:
                print(f"  → Merge Sort is {quick_time/merge_time:.2f}x faster")
            else:
                print(f"  → Quick Sort is {merge_time/quick_time:.2f}x faster")
        
        # MPI Comparison
        print("\n--- MPI Implementations (4 processes) ---")
        
        print("Testing Merge Sort...")
        merge_mpi = self.run_test('mpirun', ['-np', '4', './mpi_mergesort', str(self.size)])
        if merge_mpi:
            print(f"  Merge Sort: {merge_mpi:.6f} sec")
            self.results.append(('MPI Merge Sort', merge_mpi))
        
        print("Testing Quick Sort...")
        quick_mpi = self.run_test('mpirun', ['-np', '4', './mpi_quicksort', str(self.size)])
        if quick_mpi:
            print(f"  Quick Sort: {quick_mpi:.6f} sec")
            self.results.append(('MPI Quick Sort', quick_mpi))
        
        if merge_mpi and quick_mpi:
            if merge_mpi < quick_mpi:
                print(f"  → Merge Sort is {quick_mpi/merge_mpi:.2f}x faster")
            else:
                print(f"  → Quick Sort is {merge_mpi/quick_mpi:.2f}x faster")
        
        # Summary
        print("\n" + "=" * 80)
        print("COMPARISON SUMMARY")
        print("=" * 80)
        print(f"\n{'Implementation':<25} {'Time (sec)':<15} {'Rank':<10}")
        print("-" * 80)
        
        sorted_results = sorted(self.results, key=lambda x: x[1])
        for i, (name, time_val) in enumerate(sorted_results, 1):
            print(f"{name:<25} {time_val:<15.6f} #{i}")
        
        print("\n--- Algorithm Characteristics ---")
        print("\nMerge Sort:")
        print("  ✓ Guaranteed O(n log n) in all cases")
        print("  ✓ Stable sorting (preserves order of equal elements)")
        print("  ✓ Predictable performance")
        print("  ✗ Requires extra memory O(n)")
        print("  ✗ More memory bandwidth intensive")
        
        print("\nQuick Sort:")
        print("  ✓ In-place sorting (minimal extra memory)")
        print("  ✓ Better cache performance")
        print("  ✓ Lower constant factors")
        print("  ✗ O(n²) worst case (rare with good pivot)")
        print("  ✗ Not stable")
        
        print("\n--- Recommendations ---")
        if merge_time and quick_time:
            if merge_time < quick_time * 0.9:
                print("• Use Merge Sort: More reliable and faster in this test")
            elif quick_time < merge_time * 0.9:
                print("• Use Quick Sort: Better performance with less memory")
            else:
                print("• Similar performance: Choose based on stability needs")
                print("  - Need stable sort? → Merge Sort")
                print("  - Limited memory? → Quick Sort")

def main():
    size = 1000000
    if len(sys.argv) > 1:
        try:
            size = int(sys.argv[1])
        except:
            print("Invalid size, using 1,000,000")
    
    # Check executables
    required = ['openmp_mergesort', 'openmp_quicksort', 'mpi_mergesort', 'mpi_quicksort']
    for exe in required:
        if not os.path.exists(exe) and not os.path.exists(f"{exe}.exe"):
            print(f"Error: {exe} not found. Compile with 'make bonus'")
            sys.exit(1)
    
    comparer = AlgorithmComparison(size)
    comparer.compare_algorithms()

if __name__ == '__main__':
    main()
