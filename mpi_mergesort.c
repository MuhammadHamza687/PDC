/*
 * MPI Parallel Merge Sort Implementation
 * Distributes array chunks across processes for parallel sorting
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <mpi.h>

// Function prototypes
void merge(int arr[], int left, int mid, int right);
void mergeSort(int arr[], int left, int right);
void generateRandomArray(int arr[], int size);
int isSorted(int arr[], int size);
int *mergeSortedArrays(int *arr1, int size1, int *arr2, int size2);

// Merge two sorted subarrays
void merge(int arr[], int left, int mid, int right) {
    int i, j, k;
    int n1 = mid - left + 1;
    int n2 = right - mid;

    int *leftArr = (int *)malloc(n1 * sizeof(int));
    int *rightArr = (int *)malloc(n2 * sizeof(int));

    for (i = 0; i < n1; i++)
        leftArr[i] = arr[left + i];
    for (j = 0; j < n2; j++)
        rightArr[j] = arr[mid + 1 + j];

    i = 0;
    j = 0;
    k = left;
    while (i < n1 && j < n2) {
        if (leftArr[i] <= rightArr[j]) {
            arr[k++] = leftArr[i++];
        } else {
            arr[k++] = rightArr[j++];
        }
    }

    while (i < n1) arr[k++] = leftArr[i++];
    while (j < n2) arr[k++] = rightArr[j++];

    free(leftArr);
    free(rightArr);
}

// Sequential merge sort
void mergeSort(int arr[], int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid);
        mergeSort(arr, mid + 1, right);
        merge(arr, left, mid, right);
    }
}

// Merge two sorted arrays into a new array
int *mergeSortedArrays(int *arr1, int size1, int *arr2, int size2) {
    int *result = (int *)malloc((size1 + size2) * sizeof(int));
    int i = 0, j = 0, k = 0;

    while (i < size1 && j < size2) {
        if (arr1[i] <= arr2[j]) {
            result[k++] = arr1[i++];
        } else {
            result[k++] = arr2[j++];
        }
    }

    while (i < size1) result[k++] = arr1[i++];
    while (j < size2) result[k++] = arr2[j++];

    return result;
}

// Generate random array
void generateRandomArray(int arr[], int size) {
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

int main(int argc, char *argv[]) {
    int rank, size, provided;
    int globalSize = 100000; // Default array size
    double startTime, endTime;

    // Initialize MPI
    MPI_Init_thread(&argc, &argv, MPI_THREAD_SINGLE, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Get processor name
    char processorName[MPI_MAX_PROCESSOR_NAME];
    int nameLen;
    MPI_Get_processor_name(processorName, &nameLen);

    // Parse command line arguments
    if (argc > 1) {
        globalSize = atoi(argv[1]);
        if (globalSize <= 0) {
            if (rank == 0) {
                printf("Invalid array size. Using default: 100000\n");
            }
            globalSize = 100000;
        }
    }

    // Calculate local size for each process
    int localSize = globalSize / size;
    int remainder = globalSize % size;

    // Root process gets extra elements if not evenly divisible
    int mySize = localSize;
    if (rank == 0) {
        mySize += remainder;
    }

    // Print initial information
    if (rank == 0) {
        printf("=== MPI Parallel Merge Sort ===\n");
        printf("Total Array Size: %d\n", globalSize);
        printf("Number of Processes: %d\n", size);
        printf("Processor: %s\n", processorName);
        printf("\n");
    }

    // Each process prints its info
    for (int i = 0; i < size; i++) {
        if (rank == i) {
            printf("Process %d on %s: Processing %d elements\n", 
                   rank, processorName, mySize);
            fflush(stdout);
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }

    // Allocate arrays
    int *globalArray = NULL;
    int *localArray = (int *)malloc(mySize * sizeof(int));

    // Root process generates the array
    if (rank == 0) {
        globalArray = (int *)malloc(globalSize * sizeof(int));
        srand(time(NULL));
        printf("\nGenerating random array...\n");
        generateRandomArray(globalArray, globalSize);
    }

    // Start timing
    MPI_Barrier(MPI_COMM_WORLD);
    startTime = MPI_Wtime();

    // Scatter data to all processes
    if (rank == 0) {
        // Copy root's portion
        memcpy(localArray, globalArray, mySize * sizeof(int));
        
        // Send to other processes
        int offset = mySize;
        for (int i = 1; i < size; i++) {
            MPI_Send(globalArray + offset, localSize, MPI_INT, i, 0, MPI_COMM_WORLD);
            offset += localSize;
        }
    } else {
        // Receive data
        MPI_Recv(localArray, mySize, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    // Each process sorts its local array
    mergeSort(localArray, 0, mySize - 1);

    // Gather sorted subarrays back to root
    if (rank == 0) {
        // Root already has its sorted portion in localArray
        int *sortedArray = (int *)malloc(globalSize * sizeof(int));
        memcpy(sortedArray, localArray, mySize * sizeof(int));
        
        int currentSize = mySize;
        
        // Receive and merge from other processes
        for (int i = 1; i < size; i++) {
            int *recvBuffer = (int *)malloc(localSize * sizeof(int));
            MPI_Recv(recvBuffer, localSize, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            
            // Merge received array with current sorted array
            int *merged = mergeSortedArrays(sortedArray, currentSize, recvBuffer, localSize);
            free(sortedArray);
            sortedArray = merged;
            currentSize += localSize;
            free(recvBuffer);
        }
        
        // Copy final result to globalArray
        memcpy(globalArray, sortedArray, globalSize * sizeof(int));
        free(sortedArray);
        
    } else {
        // Send sorted local array to root
        MPI_Send(localArray, mySize, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    // End timing
    MPI_Barrier(MPI_COMM_WORLD);
    endTime = MPI_Wtime();

    // Root process verifies and prints results
    if (rank == 0) {
        double timeTaken = endTime - startTime;
        
        printf("\n--- Sorting Complete ---\n");
        
        // Verify correctness
        if (isSorted(globalArray, globalSize)) {
            printf("✓ Array is correctly sorted!\n");
        } else {
            printf("✗ Error: Array is NOT sorted correctly!\n");
        }

        // Print performance results
        printf("\n--- Performance Results ---\n");
        printf("Total Execution Time: %.6f seconds\n", timeTaken);
        printf("Elements per second: %.2f\n", globalSize / timeTaken);
        printf("Speedup comparison requires sequential baseline\n");
        
        free(globalArray);
    }

    // Clean up
    free(localArray);
    MPI_Finalize();

    return 0;
}
