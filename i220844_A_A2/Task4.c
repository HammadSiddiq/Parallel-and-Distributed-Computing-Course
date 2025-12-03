#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define M_CYCLES 3 // Number of complete cycles

int main(int argc, char *argv[]) {
    int rank, size;
    int counter = 0;
    int flag = 1; // 1 = continue, 0 = terminate
    int message[2]; // [0] = counter, [1] = flag

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 4) {
        if (rank == 0)
            printf("Please run with at least 4 processes.\n");
        MPI_Finalize();
        return 0;
    }

    int next = (rank + 1) % size;
    int prev = (rank - 1 + size) % size;

    if (rank == 0) {
        counter = 0;
        for (int cycle = 0; cycle < M_CYCLES; cycle++) {
            message[0] = counter;
            message[1] = 1; // continue
            MPI_Send(message, 2, MPI_INT, next, 0, MPI_COMM_WORLD);
            MPI_Recv(message, 2, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            counter = message[0] + 1;
            printf("Cycle %d completed, Counter = %d\n", cycle + 1, counter);
        }
        // Termination message
        message[0] = counter;
        message[1] = 0;
        MPI_Send(message, 2, MPI_INT, next, 0, MPI_COMM_WORLD);
    } else {
        while (1) {
            MPI_Recv(message, 2, MPI_INT, prev, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            if (message[1] == 0) {
                // Forward termination message
                MPI_Send(message, 2, MPI_INT, next, 0, MPI_COMM_WORLD);
                break;
            }
            message[0] += 1;
            MPI_Send(message, 2, MPI_INT, next, 0, MPI_COMM_WORLD);
        }
    }

    MPI_Finalize();
    return 0;
}
