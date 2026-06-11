cmake_minimum_required(VERSION 3.12)
project(HPC_Project)

set(CMAKE_CXX_STANDARD 17)

find_package(MPI REQUIRED)
find_package(OpenMP REQUIRED)

add_executable(laplace_mpi src/main_mpi.cpp)
target_link_libraries(laplace_mpi MPI::MPI_CXX)

add_executable(laplace_omp src/main_omp.cpp)
target_link_libraries(laplace_omp OpenMP::OpenMP_CXX)
