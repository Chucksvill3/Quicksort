#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define THRESHOLD 100000

typedef struct{
    int * arr;
    long long low;
    long long high;
}ThreadArgs;

void pthread_quicksort(int * arr, long long low, long long high);


void * pthread_quicksortthreads(void*args){
    ThreadArgs* argumennts = (ThreadArgs*)args;
    pthread_quicksort(argumennts->arr, argumennts->low, argumennts->high);
    free(argumennts);
    return NULL;
}

void sequential_quicksort(int* arr, long long low, long long high) {
    if (low < high) {
        long long pi = partition(arr, low, high);

        sequential_quicksort(arr, low, pi - 1);
        sequential_quicksort(arr, pi + 1, high);
    }
}

long long partition(int* arr, long long low, long long high) {
    int pivot = arr[high];   
    long long i = (low - 1);  

    for (long long j = low; j <= high - 1; j++) {
        
        if (arr[j] <= pivot) {
            i++; 
            swap(&arr[i], &arr[j]);
        }
    }
    swap(&arr[i + 1], &arr[high]);
    return (i + 1);
}

void pthread_quicksort(int* arr, long long low, long long high){
    if(low >= high){
        return;
    }

    if((high - low+1) < THRESHOLD){
        sequential_quicksort(arr, low, high);
        return;
    }

    long long pivot = partition(arr, low, high);

    ThreadArgs* argumennts= (ThreadArgs*)malloc(sizeof(ThreadArgs));
    argumennts->arr = arr;
    argumennts->low = pivot + 1;
    argumennts->high = high;

    pthread_t thread;
    pthread_create(&thread, NULL, pthread_quicksortthreads, argumennts);
    pthread_quicksort(arr, low, pivot - 1);
    pthread_join(thread, NULL);
}



