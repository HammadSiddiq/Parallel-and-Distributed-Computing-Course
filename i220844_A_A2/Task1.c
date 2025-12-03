#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 16

int main(int argc, char *argv[]) {
    int rank, size;
    int data[ARRAY_SIZE];
    int segment_size;
    int *segment;
    int *result;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size > ARRAY_SIZE) {
        if (rank == 0)
            printf("Number of processes should be <= %d\n", ARRAY_SIZE);
        MPI_Finalize();
        return 0;
    }

    segment_size = ARRAY_SIZE / size;

    if (rank == 0) {
        // Master Process
        printf("Master Process (Rank 0) initializing array:\n");
        for (int i = 0; i < ARRAY_SIZE; i++) {
            data[i] = i + 1;
            printf("%d ", data[i]);
        }
        printf("\n");

        // Distribute segments to each process
        for (int i = 1; i < size; i++) {
            MPI_Send(&data[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD);
        }

        // Master also computes its own segment
        segment = &data[0];
        for (int i = 0; i < segment_size; i++) {
            segment[i] *= segment[i];
        }

        // Collect results
        result = (int *)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < segment_size; i++) {
            result[i] = segment[i];
        }

        for (int i = 1; i < size; i++) {
            MPI_Recv(&result[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
        }

        // Display final array
        printf("Final Squared Array:\n");
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", result[i]);
        }
        printf("\n");

        free(result);
    } else {
        // Worker Processes
        segment = (int *)malloc(segment_size * sizeof(int));
        MPI_Recv(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        for (int i = 0; i < segment_size; i++) {
            segment[i] *= segment[i];
        }

        MPI_Send(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD);
        free(segment);
    }

    MPI_Finalize();
    return 0;
}
