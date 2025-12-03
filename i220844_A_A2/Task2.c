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
    MPI_Request *requests;
    MPI_Status *statuses;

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

        // Send segments using non-blocking send
        requests = (MPI_Request *)malloc((size - 1) * sizeof(MPI_Request));
        for (int i = 1; i < size; i++) {
            MPI_Isend(&data[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD, &requests[i - 1]);
        }

        // Master computes its own segment
        segment = &data[0];
        for (int i = 0; i < segment_size; i++) {
            segment[i] *= segment[i];
        }

        // Wait for all sends to complete
        MPI_Waitall(size - 1, requests, MPI_STATUSES_IGNORE);

        // Prepare to receive results
        result = (int *)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < segment_size; i++) {
            result[i] = segment[i];
        }

        // Receive results using non-blocking receive
        requests = (MPI_Request *)realloc(requests, (size - 1) * sizeof(MPI_Request));
        statuses = (MPI_Status *)malloc((size - 1) * sizeof(MPI_Status));
        for (int i = 1; i < size; i++) {
            MPI_Irecv(&result[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD, &requests[i - 1]);
        }

        // Wait for all receives to complete
        MPI_Waitall(size - 1, requests, statuses);

        // Display final result
        printf("Final Squared Array:\n");
        for (int i = 0; i < ARRAY_SIZE; i++) {
            printf("%d ", result[i]);
        }
        printf("\n");

        free(result);
        free(requests);
        free(statuses);
    } else {
        // Worker Processes
        segment = (int *)malloc(segment_size * sizeof(int));
        MPI_Request reqs[2];
        MPI_Irecv(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD, &reqs[0]);

        // Wait for data to arrive
        MPI_Wait(&reqs[0], MPI_STATUS_IGNORE);

        for (int i = 0; i < segment_size; i++) {
            segment[i] *= segment[i];
        }

        MPI_Isend(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD, &reqs[1]);
        MPI_Wait(&reqs[1], MPI_STATUS_IGNORE);
        free(segment);
    }

    MPI_Finalize();
    return 0;
}
