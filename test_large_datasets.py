#!/usr/bin/env python3
"""
Large Dataset Testing Script for Parallel Sorting Algorithms
BONUS TASK 2: Test with 5M+ elements

This script tests all sorting implementations with progressively larger datasets
and generates comprehensive performance comparisons.
"""

import subprocess
import time
import re
import os
import sys
from datetime import datetime

class LargeDatasetTest:
    def __init__(self):
        self.results = []
        self.dataset_sizes = [1000000, 2000000, 5000000, 10000000]
        
    def run_test(self, executable, args, timeout=600):
        """Run a single test with timeout"""
        try:
            print(f"  Running: {executable} {' '.join(args)}")
            result = subprocess.run(
                [executable] + args,
                capture_output=True,
                text=True,
                timeout=timeout
            )
            time_taken = self.extract_time(result.stdout)
            success = "correctly sorted" in result.stdout
            return time_taken, success
        except subprocess.TimeoutExpired:
            print(f"  ✗ Timeout ({timeout}s)")
            return None, False
        except Exception as e:
            print(f"  ✗ Error: {e}")
            return None, False
    
    def extract_time(self, output):
        """Extract execution time from program output"""
        match = re.search(r'(?:Execution Time|Total Execution):\s+([\d.]+)\s+seconds', output)
        if match:
            return float(match.group(1))
        return None
    
    def test_sequential(self, size):
        """Test sequential implementations"""
        print(f"\n  === Sequential Merge Sort ({size:,} elements) ===")
        time_val, success = self.run_test('./sequential_mergesort', [str(size)])
        if time_val:
            self.results.append({
                'algorithm': 'Merge Sort',
                'implementation': 'Sequential',
                'size': size,
                'threads_procs': 1,
                'time': time_val,
                'success': success
            })
        return time_val
    
    def test_openmp(self, size, algorithm='mergesort'):
        """Test OpenMP implementations"""
        if algorithm == 'mergesort':
            executable = './openmp_mergesort'
            algo_name = 'Merge Sort'
        else:
            executable = './openmp_quicksort'
            algo_name = 'Quick Sort'
        
        for threads in [2, 4, 8]:
            print(f"\n  === OpenMP {algo_name} - {threads} threads ({size:,} elements) ===")
            time_val, success = self.run_test(executable, [str(size), str(threads)])
            if time_val:
                self.results.append({
                    'algorithm': algo_name,
                    'implementation': f'OpenMP ({threads}T)',
                    'size': size,
                    'threads_procs': threads,
                    'time': time_val,
                    'success': success
                })
    
    def test_mpi(self, size, algorithm='mergesort'):
        """Test MPI implementations"""
        if algorithm == 'mergesort':
            executable = './mpi_mergesort'
            algo_name = 'Merge Sort'
        else:
            executable = './mpi_quicksort'
            algo_name = 'Quick Sort'
        
        for procs in [2, 4, 8]:
            print(f"\n  === MPI {algo_name} - {procs} processes ({size:,} elements) ===")
            time_val, success = self.run_test(
                'mpirun', 
                ['-np', str(procs), executable, str(size)],
                timeout=900
            )
            if time_val:
                self.results.append({
                    'algorithm': algo_name,
                    'implementation': f'MPI ({procs}P)',
                    'size': size,
                    'threads_procs': procs,
                    'time': time_val,
                    'success': success
                })
    
    def test_loadbalance(self, size):
        """Test load balanced MPI version"""
        for procs in [4, 8]:
            print(f"\n  === MPI Load Balanced - {procs} processes ({size:,} elements) ===")
            time_val, success = self.run_test(
                'mpirun',
                ['-np', str(procs), './mpi_mergesort_loadbalance', str(size)],
                timeout=900
            )
            if time_val:
                self.results.append({
                    'algorithm': 'Merge Sort',
                    'implementation': f'MPI-LB ({procs}P)',
                    'size': size,
                    'threads_procs': procs,
                    'time': time_val,
                    'success': success
                })
    
    def run_comprehensive_test(self):
        """Run all tests across all dataset sizes"""
        print("=" * 80)
        print("LARGE DATASET TESTING - PARALLEL SORTING ALGORITHMS")
        print("=" * 80)
        print(f"\nTest Date: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        print(f"Dataset Sizes: {[f'{s:,}' for s in self.dataset_sizes]}")
        print("\nNote: Large tests may take 10-30 minutes total")
        print("=" * 80)
        
        for size in self.dataset_sizes:
            print(f"\n{'='*80}")
            print(f"TESTING WITH {size:,} ELEMENTS")
            print(f"{'='*80}")
            
            # Sequential baseline
            seq_time = self.test_sequential(size)
            
            # OpenMP implementations
            print(f"\n--- OpenMP Tests ---")
            self.test_openmp(size, 'mergesort')
            self.test_openmp(size, 'quicksort')
            
            # MPI implementations
            print(f"\n--- MPI Tests ---")
            self.test_mpi(size, 'mergesort')
            self.test_mpi(size, 'quicksort')
            
            # Load balanced version
            print(f"\n--- Advanced Tests ---")
            self.test_loadbalance(size)
            
            print(f"\n{'='*80}")
            print(f"Completed tests for {size:,} elements")
            print(f"{'='*80}\n")
            
            # Small delay between size changes
            time.sleep(2)
    
    def generate_report(self):
        """Generate comprehensive report"""
        if not self.results:
            print("No results to report!")
            return
        
        report = []
        report.append("\n" + "=" * 100)
        report.append("LARGE DATASET PERFORMANCE ANALYSIS REPORT")
        report.append("=" * 100)
        report.append(f"\nGenerated: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        report.append(f"Total Tests: {len(self.results)}")
        
        # Group by dataset size
        for size in self.dataset_sizes:
            size_results = [r for r in self.results if r['size'] == size]
            if not size_results:
                continue
            
            report.append(f"\n{'='*100}")
            report.append(f"DATASET SIZE: {size:,} ELEMENTS")
            report.append(f"{'='*100}")
            
            # Find sequential baseline for this size
            seq_result = next((r for r in size_results if r['implementation'] == 'Sequential'), None)
            baseline = seq_result['time'] if seq_result else None
            
            # Table header
            report.append(f"\n{'Algorithm':<15} {'Implementation':<20} {'Time (sec)':<12} {'Speedup':<10} {'Success':<8}")
            report.append("-" * 100)
            
            # Sort results by time
            size_results.sort(key=lambda x: x['time'] if x['time'] else float('inf'))
            
            for result in size_results:
                algo = result['algorithm']
                impl = result['implementation']
                time_val = result['time']
                success = '✓' if result['success'] else '✗'
                speedup = baseline / time_val if baseline and time_val else 0
                
                report.append(
                    f"{algo:<15} {impl:<20} {time_val:<12.6f} {speedup:<10.2f}x {success:<8}"
                )
            
            # Best performers
            if size_results:
                best = min(size_results, key=lambda x: x['time'])
                report.append(f"\n✓ Best Performance: {best['algorithm']} - {best['implementation']}")
                report.append(f"  Time: {best['time']:.6f} sec")
                if baseline:
                    report.append(f"  Speedup: {baseline/best['time']:.2f}x over sequential")
        
        # Algorithm comparison
        report.append(f"\n{'='*100}")
        report.append("ALGORITHM COMPARISON (Merge Sort vs Quick Sort)")
        report.append(f"{'='*100}")
        
        for size in self.dataset_sizes:
            merge_results = [r for r in self.results if r['size'] == size and 'Merge' in r['algorithm']]
            quick_results = [r for r in self.results if r['size'] == size and 'Quick' in r['algorithm']]
            
            if merge_results and quick_results:
                avg_merge = sum(r['time'] for r in merge_results) / len(merge_results)
                avg_quick = sum(r['time'] for r in quick_results) / len(quick_results)
                
                report.append(f"\nSize {size:,}:")
                report.append(f"  Merge Sort Average: {avg_merge:.6f} sec")
                report.append(f"  Quick Sort Average: {avg_quick:.6f} sec")
                
                if avg_merge < avg_quick:
                    report.append(f"  Winner: Merge Sort ({avg_quick/avg_merge:.2f}x faster)")
                else:
                    report.append(f"  Winner: Quick Sort ({avg_merge/avg_quick:.2f}x faster)")
        
        # Scalability analysis
        report.append(f"\n{'='*100}")
        report.append("SCALABILITY ANALYSIS")
        report.append(f"{'='*100}")
        
        # Check how performance scales with data size
        seq_results = [r for r in self.results if r['implementation'] == 'Sequential']
        if len(seq_results) >= 2:
            report.append("\nSequential Scaling:")
            for i in range(1, len(seq_results)):
                prev = seq_results[i-1]
                curr = seq_results[i]
                size_ratio = curr['size'] / prev['size']
                time_ratio = curr['time'] / prev['time']
                report.append(f"  {prev['size']:,} → {curr['size']:,}: "
                            f"{size_ratio:.2f}x data = {time_ratio:.2f}x time")
        
        # Save report
        report_text = '\n'.join(report)
        filename = f"large_dataset_report_{datetime.now().strftime('%Y%m%d_%H%M%S')}.txt"
        with open(filename, 'w') as f:
            f.write(report_text)
        
        print(report_text)
        print(f"\n✓ Report saved to {filename}")
        
        # Also save CSV
        self.generate_csv()
    
    def generate_csv(self):
        """Generate CSV file"""
        filename = f"large_dataset_results_{datetime.now().strftime('%Y%m%d_%H%M%S')}.csv"
        with open(filename, 'w') as f:
            f.write("Algorithm,Implementation,Size,Threads_Procs,Time_sec,Success\n")
            for r in self.results:
                f.write(f"{r['algorithm']},{r['implementation']},{r['size']},"
                       f"{r['threads_procs']},{r['time']:.6f},{r['success']}\n")
        print(f"✓ CSV saved to {filename}")

def main():
    print("=" * 80)
    print("LARGE DATASET TESTING SUITE")
    print("BONUS TASK 2: Testing with 5M+ elements")
    print("=" * 80)
    
    # Check executables
    required = ['sequential_mergesort', 'openmp_mergesort', 'openmp_quicksort',
                'mpi_mergesort', 'mpi_quicksort', 'mpi_mergesort_loadbalance']
    
    missing = []
    for exe in required:
        if not os.path.exists(exe) and not os.path.exists(f"{exe}.exe"):
            missing.append(exe)
    
    if missing:
        print(f"\n⚠️  Warning: Missing executables: {', '.join(missing)}")
        print("Compile with: make bonus")
        response = input("\nContinue anyway? (y/n): ")
        if response.lower() != 'y':
            sys.exit(0)
    
    print("\n⚠️  WARNING: This test will:")
    print("  - Use significant memory (up to 400MB for 10M elements)")
    print("  - Take 10-30 minutes to complete")
    print("  - Generate large temporary arrays")
    
    response = input("\nProceed with large dataset tests? (y/n): ")
    if response.lower() != 'y':
        print("Test cancelled.")
        sys.exit(0)
    
    tester = LargeDatasetTest()
    tester.run_comprehensive_test()
    tester.generate_report()
    
    print("\n✓ All large dataset tests completed!")

if __name__ == '__main__':
    main()
