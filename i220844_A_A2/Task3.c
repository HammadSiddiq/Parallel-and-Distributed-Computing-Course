#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define SIZE 5

int main(int argc, char *argv[]) {
    int rank, size;
    int array1[SIZE] = {1, 2, 3, 4, 5};
    int array2[SIZE] = {6, 7, 8, 9, 10};
    int result1[SIZE], result2[SIZE], final_result[SIZE];
    MPI_Status status;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size < 4) {
        if (rank == 0)
            printf("Please run with at least 4 processes.\n");
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) {
        // Process 0 sends arrays to Process 1 and 2 with different tags
        MPI_Send(array1, SIZE, MPI_INT, 1, 100, MPI_COMM_WORLD);
        MPI_Send(array2, SIZE, MPI_INT, 2, 200, MPI_COMM_WORLD);
    } else if (rank == 1) {
        // Process 1 receives array1 and processes it
        int recv_array[SIZE];
        MPI_Recv(recv_array, SIZE, MPI_INT, 0, 100, MPI_COMM_WORLD, &status);
        for (int i = 0; i < SIZE; i++)
            result1[i] = recv_array[i] * 2; // Process: double the values
        MPI_Send(result1, SIZE, MPI_INT, 3, 300, MPI_COMM_WORLD);
    } else if (rank == 2) {
        // Process 2 receives array2 and processes it
        int recv_array[SIZE];
        MPI_Recv(recv_array, SIZE, MPI_INT, 0, 200, MPI_COMM_WORLD, &status);
        for (int i = 0; i < SIZE; i++)
            result2[i] = recv_array[i] + 5; // Process: add 5 to each element
        MPI_Send(result2, SIZE, MPI_INT, 3, 400, MPI_COMM_WORLD);
    } else if (rank == 3) {
        // Process 3 receives both processed arrays using MPI_Status
        int buffer[SIZE];
        for (int i = 0; i < 2; i++) {
            MPI_Recv(buffer, SIZE, MPI_INT, MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
            printf("Received message from Process %d with Tag %d\n", status.MPI_SOURCE, status.MPI_TAG);
            if (status.MPI_TAG == 300) {
                for (int j = 0; j < SIZE; j++)
                    final_result[j] = buffer[j];
            } else if (status.MPI_TAG == 400) {
                for (int j = 0; j < SIZE; j++)
                    final_result[j] += buffer[j];
            }
        }

        // Display final aggregated result
        printf("Final Aggregated Result:\n");
        for (int i = 0; i < SIZE; i++)
            printf("%d ", final_result[i]);
        printf("\n");
    }

    MPI_Finalize();
    return 0;
}
