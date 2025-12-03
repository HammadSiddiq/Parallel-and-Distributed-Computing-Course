#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <mpi.h>

int main(int argc, char* argv[]) {
    int rank, size;
    int my_number;
    int *all_numbers;
    int max_value;
    float average_value;
    double start_time, end_time;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    // Seed random generator with different seed per process
    srand(time(NULL) + rank);
    my_number = rand() % 100 + 1;

    // Allocate memory for all_numbers
    all_numbers = (int*)malloc(sizeof(int) * size);

    // ----------------- Allgather Phase -----------------
    start_time = MPI_Wtime();
    MPI_Allgather(&my_number, 1, MPI_INT, all_numbers, 1, MPI_INT, MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Allgathered Numbers: ");
        for (int i = 0; i < size; i++)
            printf("%d ", all_numbers[i]);
        printf("\n");
        printf("MPI_Allgather took %.6f seconds for %d operations.\n", end_time - start_time, size);
    }

    // ----------------- Reduce (Max) Phase -----------------
    start_time = MPI_Wtime();
    MPI_Reduce(&my_number, &max_value, 1, MPI_INT, MPI_MAX, 0, MPI_COMM_WORLD);
    end_time = MPI_Wtime();

    if (rank == 0) {
        printf("Maximum value (MPI_Reduce): %d\n", max_value);
        printf("MPI_Reduce (max) took %.6f seconds for %d operations.\n", end_time - start_time, size);
    }

    // ----------------- Allreduce (Average) Phase -----------------
    int sum;
    MPI_Allreduce(&my_number, &sum, 1, MPI_INT, MPI_SUM, MPI_COMM_WORLD);
    average_value = (float)sum / size;
    printf("Process %d: Average value (MPI_Allreduce): %.2f\n", rank, average_value);

    free(all_numbers);
    MPI_Finalize();
    return 0;
}
