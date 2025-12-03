#include <stdio.h>
#include <mpi.h>

int main(int argc, char* argv[]) {
    int rank, size;
    int data;

    MPI_Init(&argc, &argv);                // Initialize MPI environment
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);  // Get process rank
    MPI_Comm_size(MPI_COMM_WORLD, &size);  // Get total number of processes

    if (rank == 0) {
        data = 42;  // Root process initializes the variable
        printf("Process %d initialized data = %d\n", rank, data);
    }

    // Uncomment below line to test what happens if non-root changes the value
    // if (rank != 0) data = 99;

    // Broadcast from root (rank 0) to all processes
    MPI_Bcast(&data, 1, MPI_INT, 0, MPI_COMM_WORLD);

    // Each process prints the received value
    printf("Process %d received data = %d\n", rank, data);

    MPI_Finalize();  // Clean up MPI environment
    return 0;
}
