#!/bin/bash
# Clean previous results
echo "N,Type,Cores,Time" > results.csv

# Grid sizes to test
for N in 100 500 1000 2000
do
    # Test MPI with 1, 2, and 4 cores
    for cores in 1 2 4
    do
        echo "Running MPI: N=$N, Cores=$cores"
        # We use a trick to pass N to the code or just edit the source
        # For now, this assumes you manually set N or have it as an argument
        TIME=$(mpirun -np $cores ./build/laplace_mpi | awk '{print $NF}' | sed 's/s//')
        echo "$N,MPI,$cores,$TIME" >> results.csv
    done

    # Test OpenMP with 1, 2, and 4 threads
    for threads in 1 2 4
    do
        echo "Running OpenMP: N=$N, Threads=$threads"
        export OMP_NUM_THREADS=$threads
        TIME=$(./build/laplace_omp | awk '{print $NF}' | sed 's/s//')
        echo "$N,OpenMP,$threads,$TIME" >> results.csv
    done
done
echo "Testing complete. Data saved to results.csv"
