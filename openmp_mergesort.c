/*
 * OpenMP Parallel Merge Sort Implementation
 * Uses OpenMP tasks for parallel divide-and-conquer
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <omp.h>

// Function prototypes
void merge(int arr[], int left, int mid, int right);
void mergeSortParallel(int arr[], int left, int right, int depth);
void mergeSortSequential(int arr[], int left, int right);
void generateRandomArray(int arr[], int size);
int isSorted(int arr[], int size);
void printArray(int arr[], int size, int maxPrint);

// Maximum recursion depth for parallelization
#define MAX_DEPTH 10

// Merge two sorted subarrays
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    // Create temporary arrays
    int *leftArr = (int *)malloc(n1 * sizeof(int));
    int *rightArr = (int *)malloc(n2 * sizeof(int));

    // Copy data to temporary arrays
    for (i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];

    // Merge the temporary arrays back
    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k] = leftArr[i];
            i++;
        } else {
            arr[k] = rightArr[j];
            j++;
        }
        k++;
    }

    // Copy remaining elements
    while (i < n1) {
        arr[k] = leftArr[i];
        i++;
        k++;
    }
    while (j < n2) {
        arr[k] = rightArr[j];
        j++;
        k++;
    }

    free(leftArr);
    free(rightArr);
}

// Sequential merge sort (used when depth limit reached)
void mergeSortSequential(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSortSequential(arr, left, mid);
        mergeSortSequential(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Parallel merge sort using OpenMP tasks
void mergeSortParallel(int arr[], int left, int right, int depth) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        // Use parallel tasks only up to a certain depth
        if (depth < MAX_DEPTH) {
            #pragma omp task shared(arr) firstprivate(left, mid, depth)
            {
                mergeSortParallel(arr, left, mid, depth + 1);
            }
            
            #pragma omp task shared(arr) firstprivate(mid, right, depth)
            {
                mergeSortParallel(arr, mid + 1, right, depth + 1);
            }
            
            #pragma omp taskwait
        } else {
            // Switch to sequential for small subproblems
            mergeSortSequential(arr, left, mid);
            mergeSortSequential(arr, mid + 1, right);
        }
        
        merge(arr, left, mid, right);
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
    int numThreads = 4; // Default number of threads
    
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

    // Set number of threads
    omp_set_num_threads(numThreads);

    printf("=== OpenMP Parallel Merge Sort ===\n");
    printf("Array Size: %d\n", size);
    printf("Number of Threads: %d\n", numThreads);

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
    
    // Perform parallel merge sort
    #pragma omp parallel
    {
        #pragma omp single
        {
            mergeSortParallel(arr, 0, size - 1, 0);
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

    // Free memory
    free(arr);

    return 0;
}
