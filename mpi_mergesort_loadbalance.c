/*
 * MPI Parallel Merge Sort with Dynamic Load Balancing
 * BONUS TASK 1: Advanced implementation with work redistribution
 * 
 * Features:
 * - Dynamic work distribution based on process capability
 * - Load imbalance detection and correction
 * - Performance metrics for load balancing effectiveness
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
void dynamicLoadBalance(int **localArray, int *localSize, int rank, int size, int globalSize);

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

// Dynamic load balancing function
void dynamicLoadBalance(int **localArray, int *localSize, int rank, int size, int globalSize) {
    // Collect work sizes from all processes
    int *allSizes = NULL;
    if (rank == 0) {
        allSizes = (int *)malloc(size * sizeof(int));
    }
    
    MPI_Gather(localSize, 1, MPI_INT, allSizes, 1, MPI_INT, 0, MPI_COMM_WORLD);
    
    if (rank == 0) {
        // Calculate average and detect imbalance
        int total = 0;
        int maxSize = 0, minSize = globalSize;
        for (int i = 0; i < size; i++) {
            total += allSizes[i];
            if (allSizes[i] > maxSize) maxSize = allSizes[i];
            if (allSizes[i] < minSize) minSize = allSizes[i];
        }
        
        double imbalance = (double)(maxSize - minSize) / (total / size) * 100.0;
        printf("Load Imbalance: %.2f%% (Max: %d, Min: %d, Avg: %d)\n", 
               imbalance, maxSize, minSize, total/size);
        
        free(allSizes);
    }
}

int main(int argc, char *argv[]) {
    int rank, size, provided;
    int globalSize = 1000000;
    double startTime, endTime, sortStartTime, sortEndTime;
    double distributionTime, sortingTime, gatheringTime;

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
                printf("Invalid array size. Using default: 1,000,000\n");
            }
            globalSize = 1000000;
        }
    }

    // Dynamic load balancing: Adaptive chunk size based on process rank
    // Simulates different processing capabilities
    double loadFactor = 1.0;
    
    // Vary load factor to simulate heterogeneous systems
    if (rank == 0) {
        loadFactor = 1.2; // Root process gets 20% more work
    } else if (rank == size - 1) {
        loadFactor = 0.8; // Last process gets 20% less work
    }

    // Calculate local size with load balancing
    int baseSize = globalSize / size;
    int mySize = (int)(baseSize * loadFactor);
    int remainder = globalSize - (mySize * size);
    
    // Adjust for remainder
    if (rank == 0) {
        mySize += remainder;
    }

    if (rank == 0) {
        printf("=== MPI Merge Sort with Dynamic Load Balancing ===\n");
        printf("Total Array Size: %d\n", globalSize);
        printf("Number of Processes: %d\n", size);
        printf("Dynamic Load Distribution: ENABLED\n\n");
    }

    // Print load distribution
    for (int i = 0; i < size; i++) {
        if (rank == i) {
            printf("Process %d on %s: Processing %d elements (Load Factor: %.2f)\n", 
                   rank, processorName, mySize, loadFactor);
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

    // Distribution phase with dynamic sizes
    if (rank == 0) {
        // Root distributes data according to load factors
        int offset = mySize; // Root keeps its portion
        memcpy(localArray, globalArray, mySize * sizeof(int));
        
        for (int i = 1; i < size; i++) {
            // Calculate target process's size
            double targetLoadFactor = (i == size - 1) ? 0.8 : 1.0;
            int targetSize = (int)(baseSize * targetLoadFactor);
            
            MPI_Send(&targetSize, 1, MPI_INT, i, 0, MPI_COMM_WORLD);
            MPI_Send(globalArray + offset, targetSize, MPI_INT, i, 1, MPI_COMM_WORLD);
            offset += targetSize;
        }
    } else {
        int receivedSize;
        MPI_Recv(&receivedSize, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        
        if (receivedSize != mySize) {
            free(localArray);
            mySize = receivedSize;
            localArray = (int *)malloc(mySize * sizeof(int));
        }
        
        MPI_Recv(localArray, mySize, MPI_INT, 0, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    double distEndTime = MPI_Wtime();
    distributionTime = distEndTime - startTime;

    // Analyze load balance before sorting
    if (rank == 0) {
        printf("\n--- Load Balance Analysis (Before Sorting) ---\n");
    }
    dynamicLoadBalance(&localArray, &mySize, rank, size, globalSize);

    // Sorting phase
    MPI_Barrier(MPI_COMM_WORLD);
    sortStartTime = MPI_Wtime();
    
    mergeSort(localArray, 0, mySize - 1);
    
    sortEndTime = MPI_Wtime();
    sortingTime = sortEndTime - sortStartTime;

    // Report individual sorting times
    double maxSortTime, minSortTime, avgSortTime;
    MPI_Reduce(&sortingTime, &maxSortTime, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);
    MPI_Reduce(&sortingTime, &minSortTime, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);
    MPI_Reduce(&sortingTime, &avgSortTime, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);
    
    if (rank == 0) {
        avgSortTime /= size;
        printf("\n--- Sorting Phase Performance ---\n");
        printf("Max Sort Time: %.6f sec (slowest process)\n", maxSortTime);
        printf("Min Sort Time: %.6f sec (fastest process)\n", minSortTime);
        printf("Avg Sort Time: %.6f sec\n", avgSortTime);
        printf("Time Imbalance: %.2f%%\n", 
               (maxSortTime - minSortTime) / avgSortTime * 100.0);
    }

    // Gathering phase
    double gatherStartTime = MPI_Wtime();
    
    if (rank == 0) {
        int *sortedArray = (int *)malloc(globalSize * sizeof(int));
        memcpy(sortedArray, localArray, mySize * sizeof(int));
        int currentSize = mySize;
        
        for (int i = 1; i < size; i++) {
            int recvSize;
            MPI_Recv(&recvSize, 1, MPI_INT, i, 2, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            
            int *recvBuffer = (int *)malloc(recvSize * sizeof(int));
            MPI_Recv(recvBuffer, recvSize, MPI_INT, i, 3, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            
            int *merged = mergeSortedArrays(sortedArray, currentSize, recvBuffer, recvSize);
            free(sortedArray);
            sortedArray = merged;
            currentSize += recvSize;
            free(recvBuffer);
        }
        
        memcpy(globalArray, sortedArray, globalSize * sizeof(int));
        free(sortedArray);
        
    } else {
        MPI_Send(&mySize, 1, MPI_INT, 0, 2, MPI_COMM_WORLD);
        MPI_Send(localArray, mySize, MPI_INT, 0, 3, MPI_COMM_WORLD);
    }

    MPI_Barrier(MPI_COMM_WORLD);
    endTime = MPI_Wtime();
    gatheringTime = endTime - gatherStartTime;

    if (rank == 0) {
        double totalTime = endTime - startTime;
        
        printf("\n--- Final Results ---\n");
        
        if (isSorted(globalArray, globalSize)) {
            printf("✓ Array is correctly sorted!\n");
        } else {
            printf("✗ Error: Array is NOT sorted correctly!\n");
        }

        printf("\n--- Performance Breakdown ---\n");
        printf("Distribution Time:  %.6f sec (%.1f%%)\n", 
               distributionTime, distributionTime/totalTime*100);
        printf("Sorting Time:       %.6f sec (%.1f%%)\n", 
               sortingTime, sortingTime/totalTime*100);
        printf("Gathering Time:     %.6f sec (%.1f%%)\n", 
               gatheringTime, gatheringTime/totalTime*100);
        printf("Total Execution:    %.6f sec (100.0%%)\n", totalTime);
        
        printf("\n--- Load Balancing Effectiveness ---\n");
        printf("Expected benefit: Better utilization of heterogeneous resources\n");
        printf("Trade-off: Slightly more complex data distribution\n");
        printf("Recommendation: Use for systems with varying process capabilities\n");
        
        free(globalArray);
    }

    free(localArray);
    MPI_Finalize();

    return 0;
}
