#!/usr/bin/env python3
"""
Automated Performance Testing Script for Parallel Merge Sort
Runs all implementations and generates comparison tables
"""

import subprocess
import time
import re
import os
import sys
from datetime import datetime

class PerformanceTest:
    def __init__(self, array_size=1000000):
        self.array_size = array_size
        self.results = []
        
    def run_sequential(self):
        """Run sequential merge sort"""
        print("\n=== Testing Sequential Merge Sort ===")
        try:
            result = subprocess.run(
                ['./sequential_mergesort', str(self.array_size)],
                capture_output=True,
                text=True,
                timeout=300
            )
            time_taken = self.extract_time(result.stdout)
            if time_taken:
                self.results.append({
                    'version': 'Sequential',
                    'threads_processes': 1,
                    'time': time_taken
                })
                print(f"✓ Completed in {time_taken:.6f} seconds")
            return time_taken
        except Exception as e:
            print(f"✗ Error: {e}")
            return None
    
    def run_openmp(self, threads):
        """Run OpenMP merge sort with specified threads"""
        print(f"\n=== Testing OpenMP with {threads} threads ===")
        try:
            result = subprocess.run(
                ['./openmp_mergesort', str(self.array_size), str(threads)],
                capture_output=True,
                text=True,
                timeout=300
            )
            time_taken = self.extract_time(result.stdout)
            if time_taken:
                self.results.append({
                    'version': 'OpenMP',
                    'threads_processes': threads,
                    'time': time_taken
                })
                print(f"✓ Completed in {time_taken:.6f} seconds")
            return time_taken
        except Exception as e:
            print(f"✗ Error: {e}")
            return None
    
    def run_mpi(self, processes):
        """Run MPI merge sort with specified processes"""
        print(f"\n=== Testing MPI with {processes} processes ===")
        try:
            result = subprocess.run(
                ['mpirun', '-np', str(processes), './mpi_mergesort', str(self.array_size)],
                capture_output=True,
                text=True,
                timeout=300
            )
            time_taken = self.extract_time(result.stdout)
            if time_taken:
                self.results.append({
                    'version': 'MPI',
                    'threads_processes': processes,
                    'time': time_taken
                })
                print(f"✓ Completed in {time_taken:.6f} seconds")
            return time_taken
        except Exception as e:
            print(f"✗ Error: {e}")
            return None
    
    def extract_time(self, output):
        """Extract execution time from program output"""
        match = re.search(r'Execution Time:\s+([\d.]+)\s+seconds', output)
        if match:
            return float(match.group(1))
        return None
    
    def calculate_metrics(self):
        """Calculate speedup and efficiency"""
        if not self.results:
            return
        
        # Find sequential baseline
        seq_time = None
        for result in self.results:
            if result['version'] == 'Sequential':
                seq_time = result['time']
                break
        
        if not seq_time:
            print("Warning: No sequential baseline found")
            return
        
        # Calculate speedup and efficiency
        for result in self.results:
            result['speedup'] = seq_time / result['time']
            result['efficiency'] = (result['speedup'] / result['threads_processes']) * 100
    
    def generate_report(self, filename='performance_report.txt'):
        """Generate comprehensive performance report"""
        self.calculate_metrics()
        
        report = []
        report.append("=" * 80)
        report.append("PARALLEL MERGE SORT - PERFORMANCE ANALYSIS REPORT")
        report.append("=" * 80)
        report.append(f"\nGenerated: {datetime.now().strftime('%Y-%m-%d %H:%M:%S')}")
        report.append(f"Array Size: {self.array_size:,} elements")
        report.append(f"Number of Tests: {len(self.results)}")
        
        # System Information
        report.append("\n" + "-" * 80)
        report.append("SYSTEM INFORMATION")
        report.append("-" * 80)
        try:
            cpu_info = subprocess.run(['wmic', 'cpu', 'get', 'name'], 
                                     capture_output=True, text=True)
            report.append(f"CPU: {cpu_info.stdout.split('Name')[1].strip()}")
        except:
            report.append("CPU: [Could not detect]")
        
        report.append(f"OS: {os.name}")
        
        # Performance Table
        report.append("\n" + "-" * 80)
        report.append("PERFORMANCE RESULTS")
        report.append("-" * 80)
        report.append(f"{'Version':<15} {'Threads/Proc':<13} {'Time (sec)':<12} {'Speedup':<10} {'Efficiency':<12}")
        report.append("-" * 80)
        
        for result in self.results:
            version = result['version']
            tp = result['threads_processes']
            time_val = result['time']
            speedup = result.get('speedup', 0)
            efficiency = result.get('efficiency', 0)
            
            report.append(f"{version:<15} {tp:<13} {time_val:<12.6f} {speedup:<10.2f}x {efficiency:<12.2f}%")
        
        # Analysis
        report.append("\n" + "-" * 80)
        report.append("ANALYSIS")
        report.append("-" * 80)
        
        # Find best performance
        best = min(self.results, key=lambda x: x['time'])
        report.append(f"\n✓ Best Performance: {best['version']} with {best['threads_processes']} threads/processes")
        report.append(f"  Time: {best['time']:.6f} seconds")
        report.append(f"  Speedup: {best.get('speedup', 0):.2f}x")
        
        # Find best efficiency
        if 'efficiency' in self.results[0]:
            best_eff = max([r for r in self.results if r['threads_processes'] > 1], 
                          key=lambda x: x.get('efficiency', 0))
            report.append(f"\n✓ Best Efficiency: {best_eff['version']} with {best_eff['threads_processes']} threads/processes")
            report.append(f"  Efficiency: {best_eff.get('efficiency', 0):.2f}%")
        
        # Save to file
        report_text = '\n'.join(report)
        with open(filename, 'w') as f:
            f.write(report_text)
        
        print("\n" + report_text)
        print(f"\n✓ Report saved to {filename}")
        
        return report_text
    
    def generate_csv(self, filename='performance_results.csv'):
        """Generate CSV file for spreadsheet analysis"""
        with open(filename, 'w') as f:
            f.write("Version,Threads_Processes,Time_sec,Speedup,Efficiency_percent\n")
            for result in self.results:
                f.write(f"{result['version']},{result['threads_processes']},{result['time']:.6f},")
                f.write(f"{result.get('speedup', 0):.4f},{result.get('efficiency', 0):.2f}\n")
        print(f"✓ CSV file saved to {filename}")

def main():
    print("=" * 80)
    print("AUTOMATED PERFORMANCE TESTING - PARALLEL MERGE SORT")
    print("=" * 80)
    
    # Check if executables exist
    required_files = ['sequential_mergesort', 'openmp_mergesort', 'mpi_mergesort']
    for file in required_files:
        if not os.path.exists(file) and not os.path.exists(f"{file}.exe"):
            print(f"Error: {file} not found. Please compile first using 'make all'")
            sys.exit(1)
    
    # Parse arguments
    array_size = 1000000
    if len(sys.argv) > 1:
        try:
            array_size = int(sys.argv[1])
        except:
            print("Invalid array size. Using default: 1,000,000")
    
    print(f"\nArray Size: {array_size:,} elements")
    print("Starting comprehensive tests...\n")
    
    tester = PerformanceTest(array_size)
    
    # Run all tests
    print("\n" + "=" * 80)
    print("PHASE 1: Sequential Baseline")
    print("=" * 80)
    tester.run_sequential()
    
    print("\n" + "=" * 80)
    print("PHASE 2: OpenMP Tests")
    print("=" * 80)
    for threads in [2, 4, 8]:
        tester.run_openmp(threads)
        time.sleep(1)  # Brief pause between tests
    
    print("\n" + "=" * 80)
    print("PHASE 3: MPI Tests")
    print("=" * 80)
    for processes in [2, 4, 8]:
        tester.run_mpi(processes)
        time.sleep(1)
    
    # Generate reports
    print("\n" + "=" * 80)
    print("GENERATING REPORTS")
    print("=" * 80)
    tester.generate_report()
    tester.generate_csv()
    
    print("\n✓ All tests completed successfully!")
    print("\nFiles generated:")
    print("  - performance_report.txt (Detailed report)")
    print("  - performance_results.csv (For Excel/spreadsheet)")

if __name__ == '__main__':
    main()
