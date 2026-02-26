/*
 * Sequential Merge Sort Implementation
 * This serves as the baseline for performance comparison
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

// Function prototypes
void merge(int arr[], int left, int mid, int right);
void mergeSort(int arr[], int left, int right);
void generateRandomArray(int arr[], int size);
int isSorted(int arr[], int size);
void printArray(int arr[], int size, int maxPrint);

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

// Recursive merge sort function
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        // Sort first and second halves
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        
        // Merge the sorted halves
        merge(arr, left, mid, right);
    }
}

// Generate random array
void generateRandomArray(int arr[], int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        arr[i] = rand() % 1000000; // Random numbers between 0 and 999999
    }
}

// Verify if array is sorted
int isSorted(int arr[], int size) {
    for (int i = 0; i < size - 1; i++) {
        if (arr[i] > arr[i + 1]) {
            return 0; // Not sorted
        }
    }
    return 1; // Sorted
}

// Print array (limit printing for large arrays)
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
    int size = 100000; // Default size
    
    // Allow custom array size from command line
    if (argc > 1) {
        size = atoi(argv[1]);
        if (size <= 0) {
            printf("Invalid array size. Using default: 100000\n");
            size = 100000;
        }
    }

    printf("=== Sequential Merge Sort ===\n");
    printf("Array Size: %d\n", size);

    // Allocate memory for array
    int *arr = (int *)malloc(size * sizeof(int));
    if (arr == NULL) {
        printf("Memory allocation failed!\n");
        return 1;
    }

    // Generate random array
    printf("Generating random array...\n");
    generateRandomArray(arr, size);
    
    // Print first few elements before sorting (optional)
    if (size <= 20) {
        printf("Before sorting: ");
        printArray(arr, size, 20);
    }

    // Start timing
    clock_t start = clock();
    
    // Perform merge sort
    mergeSort(arr, 0, size - 1);
    
    // End timing
    clock_t end = clock();
    double timeTaken = ((double)(end - start)) / CLOCKS_PER_SEC;

    // Verify correctness
    if (isSorted(arr, size)) {
        printf("✓ Array is correctly sorted!\n");
    } else {
        printf("✗ Error: Array is NOT sorted correctly!\n");
    }

    // Print first few elements after sorting (optional)
    if (size <= 20) {
        printf("After sorting: ");
        printArray(arr, size, 20);
    }

    // Print execution time
    printf("\n--- Performance Results ---\n");
    printf("Execution Time: %.6f seconds\n", timeTaken);
    printf("Elements per second: %.2f\n", size / timeTaken);

    // Free memory
    free(arr);

    return 0;
}
