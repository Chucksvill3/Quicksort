#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define INSERTION_THRESHOLD 50

typedef struct {
    int* arr;
    long long low;
    long long high;
    int threshold;
} ThreadArgs;

void insertion_sort(int* arr, long long low, long long high);
void swap(int* a, int* b);
int median_of_three(int* arr, long long low, long long high);
long long partition(int* arr, long long low, long long high);
void sequential_quicksort(int* arr, long long low, long long high);
void* pthread_quicksort_thread(void* args);
void pthread_quicksort(int* arr, long long low, long long high, int threshold);

void swap(int* a, int* b) {
    int t = *a;
    *a = *b;
    *b = t;
}

int median_of_three(int* arr, long long low, long long high) {
    long long mid = low + (high - low) / 2;
    if (arr[mid] < arr[low]) swap(&arr[mid], &arr[low]);
    if (arr[high] < arr[low]) swap(&arr[high], &arr[low]);
    if (arr[mid] < arr[high]) swap(&arr[mid], &arr[high]);
    return arr[high];
}

long long partition(int* arr, long long low, long long high) {
    int pivot = median_of_three(arr, low, high);
    long long i = low - 1;
    long long j;
    for (j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return i + 1;
}

void insertion_sort(int* arr, long long low, long long high) {
    long long i, j;
    for (i = low + 1; i <= high; i++) {
        int key = arr[i];
        j = i - 1;
        while (j >= low && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void sequential_quicksort(int* arr, long long low, long long high) {
    if (high - low + 1 <= INSERTION_THRESHOLD) {
        insertion_sort(arr, low, high);
        return;
    }
    if (low < high) {
        long long pi = partition(arr, low, high);
        sequential_quicksort(arr, low, pi - 1);
        sequential_quicksort(arr, pi + 1, high);
    }
}

void* pthread_quicksort_thread(void* args) {
    ThreadArgs* a = (ThreadArgs*)args;
    pthread_quicksort(a->arr, a->low, a->high, a->threshold);
    free(a);
    return NULL;
}

void pthread_quicksort(int* arr, long long low, long long high, int threshold) {
    if (low >= high) return;
    if ((high - low + 1) < threshold) {
        sequential_quicksort(arr, low, high);
        return;
    }

    long long pi = partition(arr, low, high);

    pthread_t thread;
    ThreadArgs* args = malloc(sizeof(ThreadArgs));
    args->arr = arr;
    args->low = pi + 1;
    args->high = high;
    args->threshold = threshold;

    pthread_create(&thread, NULL, pthread_quicksort_thread, args);
    pthread_quicksort(arr, low, pi - 1, threshold);
    pthread_join(thread, NULL);
}

void generate_array(int* arr, size_t size) {
    size_t i;
    for (i = 0; i < size; i++) arr[i] = rand();
}

int main(int argc, char* argv[]) {
    size_t size = strtoull(argv[1], NULL, 10);
    int threshold = atoi(argv[2]);

    int* arr = malloc(size * sizeof(int));
    generate_array(arr, size);

    clock_t start = clock();
    pthread_quicksort(arr, 0, size - 1, threshold);
    clock_t end = clock();

    double time_spent = (double)(end - start) / CLOCKS_PER_SEC;
    printf("%.3f\n", time_spent);

    free(arr);
    return 0;
}