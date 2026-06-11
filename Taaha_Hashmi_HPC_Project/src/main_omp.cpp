#include <omp.h>
#include <iostream>
#include <vector>
#include <cstdlib>

int main(int argc, char** argv) {
    int N = (argc > 1) ? std::atoi(argv[1]) : 100;
    int epochs = 1000;
    std::vector< std::vector<double> > grid(N, std::vector<double>(N, 0.0));
    std::vector< std::vector<double> > next(N, std::vector<double>(N, 0.0));

    // Native OpenMP Timer
    double start = omp_get_wtime();
    for (int iter = 0; iter < epochs; ++iter) {
        #pragma omp parallel for collapse(2)
        for (int i = 1; i < N - 1; ++i) {
            for (int j = 1; j < N - 1; ++j) {
                next[i][j] = 0.25 * (grid[i-1][j] + grid[i+1][j] + grid[i][j-1] + grid[i][j+1]);
            }
        }
        grid = next;
    }
    double end = omp_get_wtime();
    
    std::cout << (end - start) << std::endl;
    return 0;
}
