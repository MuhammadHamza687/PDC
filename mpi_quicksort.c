/*
 * MPI Parallel QuickSort Implementation
 * BONUS TASK 3: Alternative algorithm for comparison (distributed version)
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <mpi.h>

// Function prototypes
int partition(int arr[], int low, int high);
void quickSort(int arr[], int low, int high);
void generateRandomArray(int arr[], int size);
int isSorted(int arr[], int size);
int *mergeSortedArrays(int *arr1, int size1, int *arr2, int size2);

// Partition function
int partition(int arr[], int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            int temp = arr[i];
            arr[i] = arr[j];
            arr[j] = temp;
        }
    }
    
    int temp = arr[i + 1];
    arr[i + 1] = arr[high];
    arr[high] = temp;
    
    return i + 1;
}

// Sequential QuickSort
void quickSort(int arr[], int low, int high) {
    if (low < high) {
        int pi = partition(arr, low, high);
        quickSort(arr, low, pi - 1);
        quickSort(arr, pi + 1, high);
    }
}

// Merge two sorted arrays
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
    int globalSize = 100000;
    double startTime, endTime;

    MPI_Init_thread(&argc, &argv, MPI_THREAD_SINGLE, &provided);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    char processorName[MPI_MAX_PROCESSOR_NAME];
    int nameLen;
    MPI_Get_processor_name(processorName, &nameLen);

    if (argc > 1) {
        globalSize = atoi(argv[1]);
        if (globalSize <= 0) {
            if (rank == 0) {
                printf("Invalid array size. Using default: 100000\n");
            }
            globalSize = 100000;
        }
    }

    int localSize = globalSize / size;
    int remainder = globalSize % size;
    int mySize = localSize;
    if (rank == 0) {
        mySize += remainder;
    }

    if (rank == 0) {
        printf("=== MPI Parallel QuickSort ===\n");
        printf("Total Array Size: %d\n", globalSize);
        printf("Number of Processes: %d\n", size);
        printf("Algorithm: QuickSort\n\n");
    }

    for (int i = 0; i < size; i++) {
        if (rank == i) {
            printf("Process %d on %s: Processing %d elements\n", 
                   rank, processorName, mySize);
            fflush(stdout);
        }
        MPI_Barrier(MPI_COMM_WORLD);
    }

    int *globalArray = NULL;
    int *localArray = (int *)malloc(mySize * sizeof(int));

    if (rank == 0) {
        globalArray = (int *)malloc(globalSize * sizeof(int));
        srand(time(NULL));
        printf("\nGenerating random array...\n");
        generateRandomArray(globalArray, globalSize);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    startTime = MPI_Wtime();

    // Scatter data
    if (rank == 0) {
        memcpy(localArray, globalArray, mySize * sizeof(int));
        int offset = mySize;
        for (int i = 1; i < size; i++) {
            MPI_Send(globalArray + offset, localSize, MPI_INT, i, 0, MPI_COMM_WORLD);
            offset += localSize;
        }
    } else {
        MPI_Recv(localArray, mySize, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    // Each process sorts using QuickSort
    quickSort(localArray, 0, mySize - 1);

    // Gather sorted subarrays
    if (rank == 0) {
        int *sortedArray = (int *)malloc(globalSize * sizeof(int));
        memcpy(sortedArray, localArray, mySize * sizeof(int));
        int currentSize = mySize;
        
        for (int i = 1; i < size; i++) {
            int *recvBuffer = (int *)malloc(localSize * sizeof(int));
            MPI_Recv(recvBuffer, localSize, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            
            int *merged = mergeSortedArrays(sortedArray, currentSize, recvBuffer, localSize);
            free(sortedArray);
            sortedArray = merged;
            currentSize += localSize;
            free(recvBuffer);
        }
        
        memcpy(globalArray, sortedArray, globalSize * sizeof(int));
        free(sortedArray);
        
    } else {
        MPI_Send(localArray, mySize, MPI_INT, 0, 0, MPI_COMM_WORLD);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    endTime = MPI_Wtime();

    if (rank == 0) {
        double timeTaken = endTime - startTime;
        
        printf("\n--- Sorting Complete ---\n");
        
        if (isSorted(globalArray, globalSize)) {
            printf("✓ Array is correctly sorted!\n");
        } else {
            printf("✗ Error: Array is NOT sorted correctly!\n");
        }

        printf("\n--- Performance Results ---\n");
        printf("Total Execution Time: %.6f seconds\n", timeTaken);
        printf("Elements per second: %.2f\n", globalSize / timeTaken);
        
        free(globalArray);
    }

    free(localArray);
    MPI_Finalize();

    return 0;
}
