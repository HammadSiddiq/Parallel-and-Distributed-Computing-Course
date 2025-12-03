#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define ARRAY_SIZE 16

void blocking_task(int rank, int size);
void non_blocking_task(int rank, int size);

int main(int argc, char *argv[]) {
    int rank, size;
    double start_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (size > ARRAY_SIZE) {
        if (rank == 0)
            printf("Number of processes should be <= %d\n", ARRAY_SIZE);
        MPI_Finalize();
        return 0;
    }

    if (rank == 0) printf("\n===== Blocking Communication =====\n");

    // Sync all processes before timing blocking task
    MPI_Barrier(MPI_COMM_WORLD);
    start_time = MPI_Wtime();
    blocking_task(rank, size);
    MPI_Barrier(MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Time taken (blocking): %f seconds\n", end_time - start_time);
    }

    if (rank == 0) printf("\n===== Non-Blocking Communication =====\n");

    // Sync all processes before timing non-blocking task
    MPI_Barrier(MPI_COMM_WORLD);
    start_time = MPI_Wtime();
    non_blocking_task(rank, size);
    MPI_Barrier(MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Time taken (non-blocking): %f seconds\n", end_time - start_time);
    }

    MPI_Finalize();
    return 0;
}

// ---------------- BLOCKING COMM -------------------
void blocking_task(int rank, int size) {
    int data[ARRAY_SIZE];
    int segment_size = ARRAY_SIZE / size;
    int *segment;
    int *result;

    if (rank == 0) {
        for (int i = 0; i < ARRAY_SIZE; i++)
            data[i] = i + 1;

        for (int i = 1; i < size; i++)
            MPI_Send(&data[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD);

        segment = &data[0];
        for (int i = 0; i < segment_size; i++)
            segment[i] *= segment[i];

        result = (int *)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < segment_size; i++)
            result[i] = segment[i];

        for (int i = 1; i < size; i++)
            MPI_Recv(&result[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        free(result);
    } else {
        segment = (int *)malloc(segment_size * sizeof(int));
        MPI_Recv(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

        for (int i = 0; i < segment_size; i++)
            segment[i] *= segment[i];

        MPI_Send(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD);
        free(segment);
    }
}

// --------------- NON-BLOCKING COMM ----------------
void non_blocking_task(int rank, int size) {
    int data[ARRAY_SIZE];
    int segment_size = ARRAY_SIZE / size;
    int *segment, *result;
    MPI_Request *requests;
    MPI_Status *statuses;

    if (rank == 0) {
        for (int i = 0; i < ARRAY_SIZE; i++)
            data[i] = i + 1;

        requests = (MPI_Request *)malloc((size - 1) * sizeof(MPI_Request));
        for (int i = 1; i < size; i++)
            MPI_Isend(&data[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD, &requests[i - 1]);

        segment = &data[0];
        for (int i = 0; i < segment_size; i++)
            segment[i] *= segment[i];

        MPI_Waitall(size - 1, requests, MPI_STATUSES_IGNORE);

        result = (int *)malloc(ARRAY_SIZE * sizeof(int));
        for (int i = 0; i < segment_size; i++)
            result[i] = segment[i];

        requests = (MPI_Request *)realloc(requests, (size - 1) * sizeof(MPI_Request));
        statuses = (MPI_Status *)malloc((size - 1) * sizeof(MPI_Status));

        for (int i = 1; i < size; i++)
            MPI_Irecv(&result[i * segment_size], segment_size, MPI_INT, i, 0, MPI_COMM_WORLD, &requests[i - 1]);

        MPI_Waitall(size - 1, requests, statuses);

        free(result);
        free(requests);
        free(statuses);
    } else {
        segment = (int *)malloc(segment_size * sizeof(int));
        MPI_Request reqs[2];

        MPI_Irecv(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD, &reqs[0]);
        MPI_Wait(&reqs[0], MPI_STATUS_IGNORE);

        for (int i = 0; i < segment_size; i++)
            segment[i] *= segment[i];

        MPI_Isend(segment, segment_size, MPI_INT, 0, 0, MPI_COMM_WORLD, &reqs[1]);
        MPI_Wait(&reqs[1], MPI_STATUS_IGNORE);

        free(segment);
    }
}
