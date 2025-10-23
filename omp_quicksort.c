#include <stdio.h>
#include <stdlib.h>
#include <omp.h>
#include <time.h>

// No need for MAX_STACK anymore

// The Range struct is no longer needed for the parallel version
// typedef struct {
//     long long low;
//     long long high;
// } Range;

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

long long partition(int* arr, long long low, long long high) {
    int pivot = arr[high];
    long long i = low - 1;
    for (long long j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void sequential_quicksort(int* arr, long long low, long long high) {
    if (low < high) {
        long long pi = partition(arr, low, high);
        sequential_quicksort(arr, low, pi - 1);
        sequential_quicksort(arr, pi + 1, high);
    }
}

// Forward declaration for the recursive helper
void quicksort_tasks(int* arr, long long low, long long high, int threshold);

// Main parallel quicksort function (wrapper)
void omp_quicksort(int* arr, long long low, long long high, int threshold) {
    #pragma omp parallel
    {
        #pragma omp single nowait
        {
            quicksort_tasks(arr, low, high, threshold);
        }
    }
}

// The recursive helper function that creates tasks
void quicksort_tasks(int* arr, long long low, long long high, int threshold) {
    if (low < high) {
        if ((high - low + 1) < threshold) {
            sequential_quicksort(arr, low, high);
        } else {
            long long pi = partition(arr, low, high);

            #pragma omp task
            {
                quicksort_tasks(arr, low, pi - 1, threshold);
            }

            #pragma omp task
            {
                quicksort_tasks(arr, pi + 1, high, threshold);
            }
        }
    }
}


void generate_array(int* arr, size_t size) {
    for (size_t i = 0; i < size; i++) arr[i] = rand();
}

int main(int argc, char* argv[]) {
    if (argc < 3) {
        fprintf(stderr, "Usage: %s <array_size> <threshold>\n", argv[0]);
        return 1;
    }

    size_t size = strtoull(argv[1], NULL, 10);
    int threshold = atoi(argv[2]);

    int* arr = malloc(size * sizeof(int));
    if (!arr) {
        fprintf(stderr, "Memory allocation failed\n");
        return 1;
    }

    srand(time(NULL)); // Seed the random number generator
    generate_array(arr, size);

    double start = omp_get_wtime();
    omp_quicksort(arr, 0, size - 1, threshold);
    double end = omp_get_wtime();

    printf("%.3f\n", end - start);
    free(arr);
    return 0;
}