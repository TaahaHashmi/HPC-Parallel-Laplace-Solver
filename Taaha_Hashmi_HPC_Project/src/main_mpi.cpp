#include <mpi.h>
#include <iostream>
#include <vector>
#include <cstdlib>

int main(int argc, char** argv) {
    MPI_Init(&argc, &argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = (argc > 1) ? std::atoi(argv[1]) : 100;
    int epochs = 1000;
    int rows_per_proc = N / size;

    std::vector< std::vector<double> > grid(rows_per_proc + 2, std::vector<double>(N, 0.0));
    std::vector< std::vector<double> > next(rows_per_proc + 2, std::vector<double>(N, 0.0));

    double start = MPI_Wtime();
    for (int iter = 0; iter < epochs; ++iter) {
        int up = (rank == 0) ? MPI_PROC_NULL : rank - 1;
        int down = (rank == size - 1) ? MPI_PROC_NULL : rank + 1;

        MPI_Sendrecv(&grid[rows_per_proc][0], N, MPI_DOUBLE, down, 0,
                     &grid[0][0], N, MPI_DOUBLE, up, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        MPI_Sendrecv(&grid[1][0], N, MPI_DOUBLE, up, 1,
                     &grid[rows_per_proc + 1][0], N, MPI_DOUBLE, down, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        for (int i = 1; i <= rows_per_proc; ++i) {
            for (int j = 1; j < N - 1; ++j) {
                next[i][j] = 0.25 * (grid[i-1][j] + grid[i+1][j] + grid[i][j-1] + grid[i][j+1]);
            }
        }
        grid = next;
    }
    double end = MPI_Wtime();

    if (rank == 0) {
        std::cout << (end - start) << std::endl;
    }

    MPI_Finalize();
    return 0;
}
