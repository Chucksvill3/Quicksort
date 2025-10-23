#!/bin/bash

CSV_FILE="quicksort_results.csv"
echo "Method,ArraySize,Threshold,Trial,TimeSeconds" > "$CSV_FILE"

PTHREAD_EXEC="./pthread_quicksort"
PTHREAD_MEDIAN_EXEC="./median_pthread_quicksort"
PTHREAD_INSERT_EXEC="./pthread_quicksort_insertion"
OPENMP_EXEC="./omp_quicksort"
OPENMP_INSERT_EXEC="./omp_quicksort_insertion"
OPENMP_MEDIAN_EXEC="./omp_quicksort_median"

SIZES=(24 26 28)
THRESHOLDS=(1000 10000 100000)
TRIALS=3

run_test() {
    local method=$1
    local exec=$2
    local size_exp=$3
    local threshold=$4
    local size=$((1 << size_exp))

    for ((trial=1; trial<=TRIALS; trial++)); do
        echo "Running $method | Size=2^$size_exp | Threshold=$threshold | Trial=$trial"
        result=$($exec $size $threshold 2>&1)
        if [[ -n "$result" ]]; then
            echo "$method,$size,$threshold,$trial,$result" >> "$CSV_FILE"
        else
            echo "$method,$size,$threshold,$trial,ERROR" >> "$CSV_FILE"
        fi
        sleep 0.5
    done
}

for size_exp in "${SIZES[@]}"; do
    for threshold in "${THRESHOLDS[@]}"; do
        run_test "PThreads" "$PTHREAD_EXEC" "$size_exp" "$threshold"
        run_test "PThreads+Median" "$PTHREAD_MEDIAN_EXEC" "$size_exp" "$threshold"
        run_test "PThreads+Insertion" "$PTHREAD_INSERT_EXEC" "$size_exp" "$threshold"
        run_test "OpenMP" "$OPENMP_EXEC" "$size_exp" "$threshold"
        run_test "OpenMP+Insertion" "$OPENMP_INSERT_EXEC" "$size_exp" "$threshold"
        run_test "OpenMP+Median" "$OPENMP_MEDIAN_EXEC" "$size_exp" "$threshold"
        sleep 1
    done
    sleep 2
done

echo "Benchmarking complete. Results saved to $CSV_FILE."