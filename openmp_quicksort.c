/*
 * Parallel QuickSort Implementation using OpenMP
 * BONUS TASK 3: Alternative sorting algorithm for comparison with Merge Sort
 * 
 * Algorithm: QuickSort with parallel partitioning
 * Parallelization: OpenMP tasks for recursive calls
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <omp.h>

// Function prototypes
int partition(int arr[], int low, int high);
void quickSortParallel(int arr[], int low, int high, int depth);
void quickSortSequential(int arr[], int low, int high);
void generateRandomArray(int arr[], int size);
int isSorted(int arr[], int size);
void printArray(int arr[], int size, int maxPrint);

#define MAX_DEPTH 10  // Maximum recursion depth for parallelization

// Partition function for QuickSort
int partition(int arr[], int low, int high) {
    int pivot = arr[high];  // Choose last element as pivot
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            // Swap arr[i] and arr[j]
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    // Swap arr[i+1] and arr[high] (pivot)
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

// Sequential QuickSort (used when depth limit reached)
void quickSortSequential(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSortSequential(arr, low, pi - 1);
        quickSortSequential(arr, pi + 1, high);
    }
}

// Parallel QuickSort using OpenMP tasks
void quickSortParallel(int arr[], int low, int high, int depth) {
    if (low < high) {
        int pi = partition(arr, low, high);
        
        // Use parallel tasks only up to certain depth
        if (depth < MAX_DEPTH && (high - low) > 1000) {
            #pragma omp task shared(arr) firstprivate(low, pi, depth)
            {
                quickSortParallel(arr, low, pi - 1, depth + 1);
            }
            
            #pragma omp task shared(arr) firstprivate(pi, high, depth)
            {
                quickSortParallel(arr, pi + 1, high, depth + 1);
            }
            
            #pragma omp taskwait
        } else {
            // Switch to sequential for small subproblems
            quickSortSequential(arr, low, pi - 1);
            quickSortSequential(arr, pi + 1, high);
        }
    }
}

// Generate random array
void generateRandomArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000000;
    }
}

// Verify if array is sorted
int isSorted(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0;
        }
    }
    return 1;
}

// Print array
void printArray(int arr[], int size, int maxPrint) {
    int printSize = (size < maxPrint) ? size : maxPrint;
    printf("Array: ");
    for (int i = 0; i < printSize; i++) {
        printf("%d ", arr[i]);
    }
    if (size > maxPrint) {
        printf("... (%d more elements)", size - maxPrint);
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    int size = 100000;
    int numThreads = 4;
    
    // Parse command line arguments
    if (argc > 1) {
        size = atoi(argv[1]);
        if (size <= 0) {
            printf("Invalid array size. Using default: 100000\n");
            size = 100000;
        }
    }
    if (argc > 2) {
        numThreads = atoi(argv[2]);
        if (numThreads <= 0) {
            printf("Invalid thread count. Using default: 4\n");
            numThreads = 4;
        }
    }

    omp_set_num_threads(numThreads);

    printf("=== OpenMP Parallel QuickSort ===\n");
    printf("Array Size: %d\n", size);
    printf("Number of Threads: %d\n", numThreads);
    printf("Algorithm: QuickSort (Divide-and-Conquer)\n");

    // Allocate memory
    int *arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Generate random array
    printf("Generating random array...\n");
    generateRandomArray(arr, size);
    
    if (size <= 20) {
        printf("Before sorting: ");
        printArray(arr, size, 20);
    }

    // Start timing
    double startTime = omp_get_wtime();
    
    // Perform parallel QuickSort
    #pragma omp parallel
    {
        #pragma omp single
        {
            quickSortParallel(arr, 0, size - 1, 0);
        }
    }
    
    // End timing
    double endTime = omp_get_wtime();
    double timeTaken = endTime - startTime;

    // Verify correctness
    if (isSorted(arr, size)) {
        printf("✓ Array is correctly sorted!\n");
    } else {
        printf("✗ Error: Array is NOT sorted correctly!\n");
    }

    if (size <= 20) {
        printf("After sorting: ");
        printArray(arr, size, 20);
    }

    // Print performance results
    printf("\n--- Performance Results ---\n");
    printf("Execution Time: %.6f seconds\n", timeTaken);
    printf("Elements per second: %.2f\n", size / timeTaken);
    printf("\nAlgorithm Characteristics:\n");
    printf("  - Average Complexity: O(n log n)\n");
    printf("  - Worst Case: O(n²) (rare with good pivot selection)\n");
    printf("  - In-place sorting: Yes (space efficient)\n");
    printf("  - Cache performance: Generally better than Merge Sort\n");

    free(arr);

    return 0;
}
